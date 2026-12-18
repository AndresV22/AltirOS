"""Run compatibility and localization tests from a source checkout."""
from pathlib import Path
import json,sys,tempfile,subprocess
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'SDK'))
import altiro
def run(*args):
    subprocess.run(args,cwd=root,check=True)
run(sys.executable,'simulator/build.py','--check')
run(sys.executable,'tests/beta98.py')
run('node','tests/locale99.cjs')
with tempfile.TemporaryDirectory() as folder:
    exe=Path(folder)/'locale'
    run('c++','-std=c++17','-Itests/host99','-IAltirOS/src','tests/locale99.cpp','-o',exe)
    run(exe)
    review=Path(folder)/'review'
    run('c++','-std=c++17','-IAltirOS/src','tests/review99.cpp','-o',review)
    run(review)
    for name in ('ritmo','abcdefghijk-app'):
        project=Path(folder)/(name+'.json')
        run(sys.executable,'SDK/altiro.py','crear',project)
        spec=json.loads(project.read_text())
        assert name==spec['id']==spec['componentes'][0]['id']
        assert spec['componentes'][1]['id']!=name
        altiro.validate(altiro.build(spec),Path(folder))
    manifest=json.loads((root/'SDK/brisa.json').read_text())
    assert altiro.build(manifest)==(root/'SDK/brisa.altiro').read_bytes()
    layer=next(v for v in manifest['componentes'][0]['capas'] if v['tipo']=='texto')
    for code, text in [('en','STEPS'),('es','PASOS')]:
        layer['valor']={code:text}
        single=altiro.build(manifest)
        layer['valor']=text
        assert single==altiro.build(manifest)
        altiro.validate(single,Path(folder))
    for case in [{'xx':'STEPS'},{'en':'','es':'PASOS'},{'en':'A','es':'B'*33},{'en':'A','es':'B\0C'}]:
        layer['valor']=case
        try:
            altiro.build(manifest)
        except ValueError:
            continue
        raise AssertionError(case)
print('OK · language preferences, fallback and SDK')
