#include <iostream>
#include <windows.h>

//Librería para definir el ancho del campo (setw())
#include <iomanip>

//Librerías para capturar la letra antes de imprimirlo
#include <conio.h>
#include <cctype>
using namespace std;

//Colores para la animación
const string ROJO="\033[31m";
const string VERDE="\033[32m";
const string AMARILLO="\033[33m";
const string CYAN="\033[36m";
const string RESET="\033[0m";

//Valores para generar la matriz de asiento del cine
const int FILAS=8;
const int COLUMNAS=10;

//Código de la animación extraída de la IA
void animacion(const string &mensaje){
    cout<<CYAN<<mensaje<<RESET;
    for(int i=0;i<3;i++){
        Sleep(300);
        cout<<".";
    }
    cout<<endl;
}

int main(){
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    //La butaca es FALSO está libre y VERDADERO está reservado
    bool butaca[FILAS][COLUMNAS]={false};
    int opcion;

    do{
        //Imprime el menú del programa
        cout<<endl<<AMARILLO<<" ====== CINE ====="<<RESET<<endl;
        cout<<"1. Ver asientos"<<endl;
        cout<<"2. Reservar asiento"<<endl;
        cout<<"3. Cancelar reserva"<<endl;
        cout<<"4. Ver estadísticas"<<endl;
        cout<<"5. Salir"<<endl;
        cout<<"==================="<<endl;
        cout<<"Elija una opción: ";
        cin>>opcion;

        //Método que evalúa si se ingresaron letras
        while(cin.fail()){
            cin.clear();
            cin.ignore(1000,'\n');
            cout<<ROJO<<"Entrada no válida, escoja una opción correcta: "<<RESET;
            cin>>opcion;
        }

        switch(opcion){
            case 1:{
                animacion("Cargando butacas");
                cout<<"     ============================="<<endl;
                cout<<"     =          PANTALLA         ="<<endl;
                cout<<"     ============================="<<endl;
                cout<<endl<<"   ";

                //Genero la numeración de las columnas (1-10)
                for(int j=1;j<=COLUMNAS;j++){
                    cout<<setw(3)<<j;
                }
                cout<<endl;

                for(int i=0;i<FILAS;i++){

                    //Genera de forma consecutiva desde la A con valor 65 hasta la H
                    char letra='A'+i;
                    cout<<" "<<letra<<"  ";

                    //Genero las filas con disponibilidad "O"
                    for(int j=0;j<COLUMNAS;j++){
                        if(butaca[i][j]==false){
                            cout<<"["<<VERDE<<"O"<<RESET<<"]";
                        }else{
                            cout<<"["<<ROJO<<"X"<<RESET<<"]";
                        }
                        Sleep(20);
                    }
                    cout<<endl;
                }
                break;
            }
            case 2:{
                char Fila=' ';
                int Numero=0;
                int fil, col;
                fil=col=0;

                cout<<"Ingrese butaca (Ejm. A1, B9, etc.): ";

                //Capturar la letra antes de imprimirla
                Fila=_getch();

                //Convierte a mayúscula
                Fila=toupper(Fila);

                //Muestra letra en mayúsculas
                cout<<Fila;

                cin>>Numero;

                //Dependiendo del valor ingresado verificará en que fila se encuentra
                fil=Fila-'A';
                col=Numero-1;

                //Evalúa que la butaca ingresada sea la correcta
                if(fil<0 || fil>=FILAS || col<0 || col>=COLUMNAS){
                    cout<<ROJO<<"Asiento inválido"<<RESET<<endl;
                } else{

                    //Si es VERDADERO (esta disponible)
                    if(butaca[fil][col]==false){
                        butaca[fil][col]=true;
                        animacion("Reservando asiento");
                        cout<<VERDE<<"Asiento reservado correctamente"<<RESET<<endl;
                    }else{
                        cout<<ROJO<<"Asiento no disponible"<<RESET<<endl;
                    }
                }
                break;
            }
            case 3:{
                char Fila=' ';
                int Numero=0;
                int fil, col;
                fil=col=0;

                cout<<"Ingrese butaca (Ejm. A1, B9, etc.): ";
                
                //Capturar la letra antes de imprimirla
                Fila=_getch();

                //Convierte a mayúscula
                Fila=toupper(Fila);

                //Muestra letra en mayúsculas
                cout<<Fila;

                cin>>Numero;

                //Dependiendo del valor ingresado verificará en que fila se encuentra
                fil=Fila-'A';
                col=Numero-1;

                //Evalúa que la butaca ingresada sea la correcta
                if(fil<0 || fil>=FILAS || col<0 || col>=COLUMNAS){
                    cout<<ROJO<<"Asiento inválido"<<RESET<<endl;
                }else{

                    //Si es falso (esta ocupado o reservado)
                    if(butaca[fil][col]==true){
                        butaca[fil][col]=false;
                        animacion("Cancelando reserva");
                        cout<<AMARILLO<<"Reserva cancelada"<<RESET<<endl;
                    }else{
                        cout<<ROJO<<"Ese asiento no estaba reservado"<<RESET<<endl;
                    }
                }
                break;
            }
            case 4:{
                animacion("Calculando estadísticas");
                int total=0;
                int disponibles=0;
                int reservados=0;
                float porcentaje=0.0f;

                total=FILAS*COLUMNAS;

                for(int i=0;i<FILAS;i++){
                    for(int j=0;j<COLUMNAS;j++){
                        if(butaca[i][j]==true){
                            reservados++;
                        }
                    }
                }

                disponibles=total-reservados;
                porcentaje=(reservados*100.0)/total;

                cout<<CYAN<<endl<<"===== ESTADÍSTICAS ====="<<RESET<<endl;
                cout<<"Total de asientos: "<<total<<" asientos"<<endl;
                cout<<"Asientos reservados: "<<reservados<<" asientos"<<endl;
                cout<<"Asientos disponibles: "<<disponibles<<" asientos"<<endl;
                cout<<"Porcentaje de ocupación: "<<porcentaje<<" %"<<" de los asientos reservados"<<endl;
                cout<<CYAN<<"========================="<<RESET<<endl;
                break;
            }
            case 5:{
                animacion("Saliendo del sistema");
                cout<<AMARILLO<<"Regrese pronto"<<RESET<<endl;
                break;
            }
            default:{
                cout<<ROJO<<"Opción inválida"<<RESET<<endl;
                break;
            }
        }
    
        //Hacer hasta que sea ingresado la opcion 5
    } while(opcion!=5);

    return 0;
}