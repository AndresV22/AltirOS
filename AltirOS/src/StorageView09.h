#pragma once
void filesView09(){
 using namespace fs09;
 title("Archivos");
 const char* names[]={"Sin consultar","Sin inicializar","Disponible","Verificado","Recuperado","Protegido","Poco espacio","Error de E/S","Otra partición"};
 mid(names[report.status],36);
 if(report.total){
  mid("Usado / total SPIFFS",65,1);
  mid(String(int((report.used+1023)/1024))+" / "+String(int(report.total/1024))+" KiB",81);
  mid(String("Margen prudente: ")+String(int(report.budget/1024))+" KiB",113,1);
 }else if(report.status==Blank){
  mid("Partición vacía de 896 KiB",72,1);
  mid("OK crea SPIFFS y prueba",94,1);
  mid("la escritura y lectura.",110,1);
 }else{
  mid("Módulos internos activos",82,1);
  mid("Sin borrado automático",107,1);
 }
 mid(report.status==Blank?"OK preparar":report.status==Ready?"OK probar":"OK revisar",148);
 mid("6/6   ^ v páginas   Atrás",182,1);
}
