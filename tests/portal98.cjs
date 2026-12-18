// Run the actual form checks without connecting a phone.
const fs=require('node:fs'),assert=require('node:assert/strict');
const source=fs.readFileSync('AltirOS/src/Portal092.h','utf8').split('<script>')[1].split('</script>')[0];
new Function(source);
const check=new Function('installed',source.slice(source.indexOf('function preview98'),source.indexOf('async function run'))+';return preview98');
for(const path of process.argv.slice(2)){
 const b=Uint8Array.from(fs.readFileSync(path));
 const id=String.fromCharCode(...b.slice(16,32)).split('\0')[0];
 const installed=new Map(),preview=check(installed);
 assert.equal(preview(b,id),'',path);
 installed.set(id,b.slice(11,14).join('.'));
 assert.match(preview(b,id),/superior/);
 installed.set(id,'0.0.0');
 assert.equal(preview(b,id),'');
 if(b[5]!==3){b[b.length-1]^=1;assert.match(preview(b,id),/dañado/)}
}
console.log('OK · panel de plugins');
