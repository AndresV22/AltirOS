"""Build and inspect AltirOS packages using the firmware validator."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile
import zlib

SDK = Path(__file__).resolve().parent
PERMISSIONS = {1: 'reloj', 2: 'batería', 4: 'actividad', 8: 'clima'}
# Opcode, permission, and maximum character count.
WIDGETS = {
    'valor_app': (38, 0, 2), 'meta_app': (39, 0, 2), 'avance_app': (40, 0, 5),
    'texto': (2, 0, 0), 'hora': (3, 1, 5), 'fecha': (4, 1, 9),
    'bateria': (5, 2, 4), 'pasos': (6, 4, 5), 'periodo': (8, 1, 2),
    'meta': (9, 4, 5), 'contador': (12, 0, 4), 'minutos': (13, 1, 4),
    'dia': (14, 1, 4), 'temperatura': (15, 8, 6), 'luna': (16, 1, 4),
}
SCRIPTS = {'minutos': b'return 1440-minute', 'dia': b'return minute*100/1440'}
SHAPES = {'barra_app': (41, 0), 'imagen_meta': (42, 0), 'rectangulo': (1, 0), 'progreso': (10, 4), 'imagen': (7, 0)}
INDICATORS = {'alarma': 19, 'cronometro': 20, 'temporizador': 21, 'senal': 22}
FIXED = {'lcd': (11, 1, 174, 49), 'estado': (17, 15, 144, 38)}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def fields(obj, allowed):
    require(isinstance(obj, dict), 'Se esperaba un objeto JSON')
    extra = obj.keys() - set(allowed.split())
    require(not extra, 'Campos desconocidos ' + ', '.join(sorted(extra)))


def number(value, low=0, high=255):
    require(type(value) is int and low <= value <= high,
            f'Se esperaba un entero entre {low} y {high}, recibido {value!r}')
    return value


def identifier(value):
    require(isinstance(value, str) and re.fullmatch('[a-z][a-z0-9-]{0,14}', value),
            f'Identificador inválido {value!r}')
    return value.encode('ascii')


def header(fmt, kind, permissions, version, a, b, name):
    return struct.pack('<4s12B16s', b'ALTR', fmt, kind, permissions, 15,
                       0, 9, 8, *version, a, b, identifier(name))


def checksum(data):
    return data + struct.pack('<I', zlib.crc32(data))


def bitmap(rows, width, height):
    """Pack rows of dots and hash marks into byte-aligned scanlines."""
    require(isinstance(rows, list) and len(rows) == height, f'Se requieren {height} filas')
    out = bytearray()
    for row in rows:
        require(isinstance(row, str) and len(row) == width and set(row) <= {'.', '#'},
                f'Cada fila debe tener {width} caracteres . o #')
        bits = row.replace('.', '0').replace('#', '1')
        for i in range(0, width, 8):
            out.append(int(bits[i:i+8].ljust(8, '0'), 2))
    return bytes(out)


# Match the index order in the binary manifest.
DATES = ('DD/MM/AAAA', 'MM/DD/AAAA', 'DD/MM', 'MM/DD', 'AAAA-MM-DD',
         'DDD', 'DD', 'MMM', 'AAAA', 'DD MMM', 'DD/MM/AA', 'MM/DD/AA', 'MM')
CLOCKS = ('24h', '12h', '12h AM/PM', 'lcd24', 'lcd12', 'AM/PM')
ICONS = ('bateria', 'actividad', 'arbol', 'corazon', 'calendario', 'gota', 'sol',
         'nube', 'wifi', 'rayo', 'diana', 'ubicacion', 'paraguas', 'flecha')
BARS = ('pasos', 'bateria', 'dia', 'semana', 'mes', 'anio', 'luna', 'hora')


def choice(options, value):
    require(value in options, f"Opción {value!r} fuera de la lista {', '.join(map(str, options))}")
    return options.index(value)


def layer(obj, mask, assets):
    """Encode a layer and compute its maximum display area."""
    kind = obj['tipo']
    # Single-language labels use the original literal operation in every locale.
    if kind == 'texto' and isinstance(obj.get('valor'), dict) and len(obj['valor']) == 1:
        code, literal = next(iter(obj['valor'].items()))
        require(code in ('en', 'es') and isinstance(literal, str), 'Texto monolingüe inválido')
        obj = dict(obj, valor=literal)
    x, y = number(obj['x']), number(obj['y'])
    inverse = obj.get('inverso', False)
    require(type(inverse) is bool, 'inverso debe ser true o false')
    allowed = 'tipo x y inverso'
    payload = b''
    if kind == 'texto_app':
        allowed += ' valor escala'
        text = obj['valor']
        require(isinstance(text, str) and re.fullmatch('[ -~]+', text), 'Texto ASCII requerido')
        payload = re.sub(r'[{](valor|vasos|count)[}]', chr(1), text)
        payload = re.sub(r'[{](meta|meta_diaria|goal)[}]', chr(2), payload).encode('ascii')
        cells = len(payload) + payload.count(1) + payload.count(2)
        require(cells <= 33 and b'{' not in payload and b'}' not in payload, 'Revisa texto y variables')
        op, perm, b = 43, 0, len(payload)
        a = number(obj.get('escala', 2), 1, 12)
        width, height = cells*6*a, 8*a
    elif kind == 'analogico':
        allowed += ' diametro marcas manecillas borde'
        op, perm = 35, 1
        width = height = a = number(obj.get('diametro', 160), 32, 200)
        marks = choice((0, 4, 12, 60), number(obj.get('marcas', 12), 0, 60))
        hands = choice(('finas', 'clasicas', 'contrapeso'), obj.get('manecillas', 'clasicas'))
        require(type(obj.get('borde', True)) is bool, 'borde debe ser true o false')
        b = marks | (hands << 2) | (int(obj.get('borde', True)) << 4)
    elif kind == 'circulo':
        allowed += ' diametro relleno'
        require(type(obj.get('relleno', False)) is bool, 'relleno debe ser true o false')
        op, perm = 23, 0
        width = height = a = number(obj['diametro'], 1, 200)
        b = int(obj.get('relleno', False))
    elif kind == 'fase_lunar':
        allowed += ' escala hemisferio'
        op, perm = 24, 1
        a = number(obj.get('escala', 4), 1, 12)
        b = choice(('sur', 'norte'), obj.get('hemisferio', 'sur'))
        width = height = 16*a
    elif kind == 'icono':
        allowed += ' escala simbolo'
        b = choice(ICONS, obj['simbolo'])
        op, perm = 25, int(b == 0)*2
        a = number(obj.get('escala', 3), 1, 12)
        width = height = 8*a
    elif kind in ('fecha', 'hora') and 'formato' in obj:
        allowed += ' formato'
        op, perm = (26 if kind == 'fecha' else 27), 1
        b = choice(DATES if kind == 'fecha' else CLOCKS, obj['formato'])
        if op == 27 and b in (3, 4):
            width = a = 174
            height = 49
        else:
            allowed += ' escala'
            a = number(obj.get('escala', 2), 1, 12)
            chars = len(DATES[b]) if op == 26 else (5, 5, 8, 0, 0, 2)[b]
            width, height = 6*a*chars, 8*a
    elif kind == 'progreso' and 'fuente' in obj:
        allowed += ' ancho alto fuente'
        source = choice(BARS, obj['fuente'])
        op = 27+source if source else 10
        perm = (4, 2, 1, 1, 1, 1, 1, 1)[source]
        width = a = number(obj['ancho'], 1, 200)
        height = b = number(obj['alto'], 1, 200)
    elif kind in INDICATORS:
        allowed += ' escala'
        op, perm = INDICATORS[kind], 1
        a, b = number(obj.get('escala', 2), 1, 12), 0
        width = height = 8*a
    elif kind in WIDGETS:
        allowed += ' escala'
        op, perm, chars = WIDGETS[kind]
        a = number(obj.get('escala', 2), 1, 12)
        if kind == 'texto' and isinstance(obj.get('valor'),dict):
            allowed += ' valor'
            labels = obj['valor']
            require(set(labels)=={'en','es'} and all(isinstance(v,str) and re.fullmatch('[ -~]{1,33}',v) for v in labels.values()), 'Se necesitan en y es de 1 a 33 caracteres ASCII')
            op, chars = 36, max(map(len,labels.values()))
            payload = (labels['en']+'\0'+labels['es']).encode('ascii')
        elif kind == 'texto':
            allowed += ' valor'
            require(isinstance(obj['valor'], str) and re.fullmatch('[ -~]{1,33}', obj['valor']),
                    'El texto admite entre 1 y 33 caracteres ASCII imprimibles')
            payload = obj['valor'].encode()
            chars = len(payload)
        else:
            payload = SCRIPTS.get(kind, b'')
        b = len(payload)
        width, height = 6*a*chars, 8*a
    elif kind in SHAPES:
        allowed += ' ancho alto'
        op, perm = SHAPES[kind]
        width = a = number(obj['ancho'], 1, 200)
        height = b = number(obj['alto'], 1, 200)
        if kind in ('imagen', 'imagen_meta'):
            allowed += ' filas'
            payload = bitmap(obj['filas'], width, height)
    else:
        require(kind in FIXED, f'Capa desconocida {kind!r}')
        op, perm, width, height = FIXED[kind]
        a, b = (2, 0) if kind == 'estado' else (width, height)
    fields(obj, allowed)
    require(x+width <= 200 and y+height <= 200, f'{kind} ocupa {width} × {height} y sale de la pantalla')
    offset = len(assets) if payload else 0
    assets.extend(payload)
    require(len(assets) <= 8192, 'Recursos por encima de 8 KiB')
    record = struct.pack('<6BH', op, mask | (128 if inverse else 0), x, y, a, b, offset)
    return record, perm, width*height


def component(obj, version):
    """Build a V1 component with permissions derived from its layers."""
    kind = obj['tipo']
    require(kind in ('app', 'esfera'), 'Usa app o esfera')
    app = kind == 'app'
    if app and 'berry' in obj:
        fields(obj, 'id tipo icono berry permisos meta reinicio_diario')
        grants = obj.get('permisos', [])
        bits = {'reloj': 1, 'bateria': 2, 'actividad': 4, 'clima': 8}
        require(isinstance(grants, list) and all(isinstance(g, str) and g in bits for g in grants),
                'Usa permisos reloj, bateria, actividad o clima')
        source = obj['berry']
        require(isinstance(source, bytes) and 0 < len(source) <= 768, 'Script Berry de 1 a 768 bytes')
        data = header(1, 2, sum(bits[g] for g in set(grants)), version, 1, 1, obj['id'])
        goal = number(obj.get('meta', 0), 0, 63)
        reset = obj.get('reinicio_diario', False)
        require(type(reset) is bool and (goal or not reset), 'Se necesita una meta entre 1 y 63')
        return checksum(data[:10]+bytes([10])+data[11:]+bytes([37,1,goal,int(reset),1,0,0,0])+source+bytes(1))
    fields(obj, 'id tipo icono paginas' if app else 'id tipo capas')
    pages = obj['paginas'] if app else [obj['capas']]
    require(isinstance(pages, list) and 1 <= len(pages) <= 4, 'Se requieren de 1 a 4 páginas')
    records, assets = bytearray(), bytearray()
    permissions = work = 0
    has_time = False
    ops = set()
    for page, layers in enumerate(pages):
        require(isinstance(layers, list) and layers, 'Hay una página vacía')
        for index, obj_layer in enumerate(layers):
            try:
                record, perm, area = layer(obj_layer, 1 << page if app else 15, assets)
            except (KeyError, TypeError, ValueError) as error:
                raise ValueError(f"Página {page+1}, capa {index+1} — {error}") from error
            operation = record[0]
            ops.add(operation)
            require(not app or operation < 23 or operation == 36, 'Este widget requiere una esfera')
            if operation in (3, 11, 35) or (operation == 27 and record[5] != 5):
                has_time = True
            work += area
            permissions |= perm
            records.extend(record)
    require(not app or not ops.intersection(INDICATORS.values()), 'Los indicadores requieren una esfera')
    require(not app or 17 not in ops, 'Estado requiere una esfera')
    require(app or has_time, 'La esfera requiere hora, lcd o analogico')
    require(12 not in ops or (app and len(pages) == 1), 'Contador requiere una app de una página')
    require(len(records) <= 96*8 and work <= 240000, 'Máximo de 96 capas y 240000 píxeles dibujados')
    mode = 129 if 12 in ops else len(pages) if app else 0
    data = header(1, 2 if app else 1, permissions, version, len(records)//8, mode, obj['id'])
    if any(op >= 38 for op in ops):
        data = data[:10]+bytes([10])+data[11:]
    elif 36 in ops:
        data = data[:10]+bytes([9])+data[11:]
    result = checksum(data + records + assets)
    require(len(result) <= 8192, 'El componente supera 8 KiB')
    return result


def build(manifest):
    """Order V3 entries and share identical icons."""
    fields(manifest, 'id version componentes contador')
    version = manifest['version']
    require(isinstance(version, list) and len(version) == 3 and any(version), 'Versión inválida')
    version = [number(v) for v in version]
    parts = manifest['componentes']
    require(isinstance(parts, list) and 1 <= len(parts) <= 6, 'Se requieren de 1 a 6 componentes')
    parts = sorted(parts, key=lambda part: part['tipo'] != 'app')
    apps = sum(part['tipo'] == 'app' for part in parts)
    require(max(apps, len(parts)-apps) <= 3, 'Máximo de tres apps y tres esferas')
    names = [identifier(part['id']) for part in parts]
    require(len(set(names)) == len(names), 'Identificador de componente repetido')
    table, resources = bytearray(), bytearray()
    base = 33 + 6*len(parts)
    icons = {}
    permissions = 0
    minimum = 8
    for part in parts:
        data = component(part, version)
        minimum = max(minimum,data[10])
        permissions |= data[6]
        pos = base + len(resources)
        resources.extend(data)
        icon = 0
        if 'icono' in part:
            pixels = bitmap(part['icono'], 32, 32)
            if pixels not in icons:
                icons[pixels] = base + len(resources)
                resources.extend(pixels)
            icon = icons[pixels]
        table.extend(struct.pack('<HHH', pos, len(data), icon))
    data = header(3, 4, permissions, version, apps, len(parts)-apps, manifest['id'])
    data = data[:10]+bytes([minimum])+data[11:]
    return checksum(data + bytes([number(manifest.get('contador', 0), 0, 63)]) + table + resources)


def validate(data, temp):
    """Verify integrity and apply watch rules before publishing."""
    require(44 <= len(data) <= 65535 and data[:4] == b'ALTR', 'Cabecera o tamaño inválidos')
    if data[4] in (2, 3) and data[5] == 3:
        source = (SDK.parent/'AltirOS/src/Hashes94.h').read_text(encoding='utf8')
        rows = re.findall(r'[{]([0-9, ]+)[}]', source)
        require(data[5] == 3 and 1 <= data[14] <= 4 and len(rows) == 8, 'Módulo oficial desconocido')
        expected = bytes(map(int, rows[data[14]-1+(4 if data[4]==3 else 0)].split(',')))
        require(hashlib.sha256(data).digest() == expected, 'Huella oficial desconocida')
        return
    require(checksum(data[:-4]) == data, 'CRC incorrecto')
    binary = temp/'validar'
    subprocess.run(['c++', '-std=c++17', SDK/'validar.cpp', '-o', binary], check=True)
    result = subprocess.run([binary], input=data)
    require(result.returncode == 0, 'El firmware rechaza el paquete. Revisa permisos, componentes y límites')


def describe(data):
    name = data[16:32].rstrip(b'\0').decode()
    version = '.'.join(map(str, data[11:14]))
    print(f'{name} {version} · V{data[4]} · {len(data)} bytes')
    if data[4] in (2, 3) and data[5] == 3:
        print('Módulo oficial reconocido')
        return
    print('Permisos —', ', '.join(label for bit, label in PERMISSIONS.items() if data[6] & bit) or 'ninguno')
    if data[4] == 3:
        for j in range(data[14]+data[15]):
            offset, size, icon = struct.unpack_from('<HHH', data, 33+6*j)
            name = data[offset+16:offset+32].rstrip(b'\0').decode()
            print('App' if j < data[14] else 'Esfera', name, size, 'bytes', '· icono' if icon else '')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(required=True, dest='command')
    for cmd in ('crear', 'compilar', 'validar', 'inspeccionar'):
        action = commands.add_parser(cmd)
        action.add_argument('archivo', type=Path)
        if cmd == 'compilar':
            action.add_argument('-o', '--salida', type=Path)
    args = parser.parse_args()
    path = args.archivo
    if args.command == 'crear':
        identifier(path.stem)
        require(path.suffix == '.json', 'Usa un archivo .json')
        template = (SDK/'brisa.json').read_text(encoding='utf8')
        with path.open('x', encoding='utf8') as output:
            app_id = path.stem[:11] + '-app'
            if app_id == path.stem:
                app_id = path.stem[:11] + '-alt'
            project = json.loads(template)
            project['id'] = project['componentes'][0]['id'] = path.stem
            project['componentes'][1]['id'] = app_id
            json.dump(project, output, ensure_ascii=False, indent=2)
            output.write('\n')
        print(path)
        return
    compiling = args.command == 'compilar'
    if compiling:
        target = args.salida or path.with_suffix('.altiro')
        require(target.suffix == '.altiro' and target.resolve() != path.resolve(), 'Usa una salida .altiro distinta del original')
        manifest = json.loads(path.read_text(encoding='utf8'))
        for part in manifest['componentes']:
            if 'berry' not in part:
                continue
            filename = part['berry']
            require(isinstance(filename, str) and re.fullmatch(r'[a-zA-Z0-9_-]+[.]be', filename),
                    'Usa un archivo .be junto al JSON')
            script = path.parent / filename
            require(not script.is_symlink() and script.is_file() and script.stat().st_size <= 1536,
                    'Archivo Berry inválido')
            part['berry'] = script.read_text(encoding='ascii').encode('ascii')
        data = build(manifest)
    else:
        with path.open('rb') as stream:
            data = stream.read(65536)
    with tempfile.TemporaryDirectory() as directory:
        validate(data, Path(directory))
    if compiling:
        with tempfile.TemporaryDirectory(dir=target.parent) as folder:
            draft = Path(folder)/'paquete'
            draft.write_bytes(data)
            os.replace(draft, target)
        print(target)
    if args.command != 'validar':
        describe(data)
    print('Paquete válido')


if __name__ == '__main__':
    try:
        main()
    except (OSError, ValueError, KeyError, TypeError, subprocess.CalledProcessError) as error:
        sys.exit(f'Error — {error}')
