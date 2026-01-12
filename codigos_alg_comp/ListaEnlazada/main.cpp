#include <iostream>
#include <time.h>
#include <stdio.h>
#include <sys/time.h>
#include <map>
using namespace std;
class Nodo
{
    public:
        int dato;
        Nodo*siguiente;
        Nodo()
        {
            dato = 0;
            siguiente = NULL;
        }
};
class ListaDinamica
{
    private:
       Nodo * primero;
       int n;
    public:
        ListaDinamica()
        {
            primero = NULL;
            n = 0;
        }
        void adicionarOrdenado(int x)
        {
            Nodo* nuevo = new Nodo();
            nuevo->dato = x;
            if(primero == NULL)
            {
                primero = nuevo;
                n++;
                return;
            }
            Nodo *ap = NULL;
            Nodo *p = primero;
            while(p!=NULL && x>p->dato)
            {
                ap = p;
                p = p->siguiente;
            }
            if(ap == NULL)
            {
                nuevo->siguiente = primero;
                primero = nuevo;
                n++;
                return;
            }
            nuevo->siguiente = p;
            ap->siguiente = nuevo;
            n++;
        }
        void adicionarPrimero(int x)
        {
            Nodo*nuevo = new Nodo();
            nuevo->dato = x;
            nuevo->siguiente = primero;
            primero = nuevo;
            n++;
        }
        void mostrar()
        {
            Nodo * p = primero;
            while(p!=NULL)
            {
                cout<<p->dato<<", ";
                p = p->siguiente;
            }
        }
        void mostrarHora()
        {
            struct timeval tiempo;
            struct tm *t;
            time_t tiempo_segundos;
            gettimeofday(&tiempo,NULL);
            tiempo_segundos = tiempo.tv_sec;
            t = localtime(&tiempo_segundos);
            printf("%02d:%02d:%02d %03d\n",
                   t->tm_hour,t->tm_min,
                   t->tm_sec,
                   (int)tiempo.tv_usec/1000);
        }
        void eliminar(int x)
        {
            Nodo * ap = NULL;
            Nodo * p = primero;
            while(p!=NULL && p->dato!=x)
            {
                ap = p;
                p = p->siguiente;
            }
            if(p!=NULL)
            {
                if(ap==NULL)
                {
                    primero = primero->siguiente;
                    delete p;
                    n--;
                    return;
                }
                ap->siguiente = p->siguiente;
                delete p;
                n--;
            }
        }
        void cargarAleatorio(int cant)
        {
            srand(time(nullptr));
            n = 0;
            int x = 0;
            for(int i = 0; i<cant;i++)
            {
                x = 1+rand();
                adicionarOrdenado(x);
            }
        }
        void cargarAleatorioDesordenado(int cant)
        {
            srand(time(nullptr));
            n = 0;
            int x = 0;
            for(int i = 0; i<cant;i++)
            {
                x = 1+rand()%100;
                adicionarPrimero(x);
            }
        }
        void mostrarFrecuencias()
        {
            ListaDinamica*procesados = new ListaDinamica();
            Nodo * p = primero;
            while(p!=NULL)
            {
                int x = p->dato;
                if(!procesados->pertenece(x))
                {
                    int c = contarRepeticiones(x);
                    cout<<x<<" se repite:"<<c<<endl;
                    procesados->adicionarPrimero(x);
                }
                p = p->siguiente;
            }
            cout<<"fin calculo";
        }
        bool pertenece(int x)
        {
            Nodo*p = primero;
            while(p!=NULL)
            {
                if(p->dato == x)
                    return true;
                p=p->siguiente;
            }
            return false;
        }
        int contarRepeticiones(int x)
        {
            Nodo*p = primero;
            int c = 0;
            while(p!=NULL)
            {
                if(p->dato == x)
                {
                    c++;
                }
                p=p->siguiente;
            }
            return c;
        }
        void mostrarFrecuenciasOpt()
        {
            map<int,int>mapaFrecuencias;
            Nodo*p = primero;
            while(p!=NULL)
            {
                mapaFrecuencias[p->dato]++;
                p=p->siguiente;
            }

            for(auto par:mapaFrecuencias)
            {
                cout<<par.first<<"->"<<par.second<<endl;
            }
            cout<<"fin frecuencias"<<endl;
        }
        void mostrarMasRepetido()
        {
            map<int,int>mapaFrecuencias;
            Nodo*p = primero;
            int mrep = 0;
            int crep = 0;
            while(p!=NULL)
            {
                mapaFrecuencias[p->dato]++;
                if(mapaFrecuencias[p->dato]>crep)
                {
                    crep = mapaFrecuencias[p->dato];
                    mrep = p->dato;
                }
                p=p->siguiente;
            }
            cout<<"El mas repetido:"<<mrep;
            cout<<" Se repite:"<<crep<<endl;
        }
};
//---- variable global---------------------
ListaDinamica * miLista;
//------METODOS PRINCIPALES DEL MAIN-------
void procesar1()
{
    system("cls");
    int x;
    cout<<"ingrese un numero:";
    cin>>x;
    miLista->adicionarOrdenado(x);
    cout<<endl;
    system("pause");
}
void procesar2()
{
    system("cls");
    miLista->mostrar();
    cout<<endl;
    system("pause");
}

void procesar3()
{
    system("cls");
    int n;
    cout<<"Cuantos numeros quiere cargar de manera aleatoria:";
    cin>>n;
    miLista->cargarAleatorio(n);
    cout<<endl;
    system("pause");
}

void procesar4()
{
    system("cls");
    int x;
    cout<<"ingrese un numero a eliminar:";
    cin>>x;
    miLista->eliminar(x);
    cout<<endl;
    system("pause");

}

void procesar5()
{
    system("cls");
    int n;
    cout<<"Cuantos numeros quiere cargar de manera aleatoria:";
    cin>>n;
    miLista->cargarAleatorioDesordenado(n);
    cout<<endl;
    system("pause");
}
void procesar6()
{
    system("cls");
    miLista->mostrarHora();
    miLista->mostrarFrecuencias();
    miLista->mostrarHora();
    cout<<"Fin de las frecuencias"<<endl;
    cout<<endl;
    system("pause");
}
void procesar7()
{
    system("cls");
    miLista->mostrarHora();
    miLista->mostrarFrecuenciasOpt();
    miLista->mostrarHora();
    cout<<"Fin de las frecuencias"<<endl;
    cout<<endl;
    system("pause");
}
void procesar8()
{
    system("cls");
    miLista->mostrarHora();
    miLista->mostrarMasRepetido();
    miLista->mostrarHora();
    cout<<endl;
    system("pause");
}
int main()
{
    miLista = new ListaDinamica();
    int opcion = 0;
    do
    {
        system("cls");
        cout<<endl;
        cout << "1.- Adicionar un elemento" << endl;
        cout << "2.- Mostrar todos" << endl;
        cout << "3.- Cargar aleatorio" << endl;
        cout << "4.- Eliminar" << endl;
        cout << "5.- Cargar aleatorio sin orden" << endl;
        cout << "6.- Mostrar frecuencias" << endl;
        cout << "7.- Mostrar frecuencias opt" << endl;
        cout << "8.- Mostrar el mas repetido" << endl;
        cout << "10.- SALIR" << endl;
        cout<<"=========================="<<endl;
        cout<<"Ingrese su opcion:";
        cin>>opcion;
        switch(opcion)
        {
            case 1:procesar1();break;
            case 2:procesar2();break;
            case 3:procesar3();break;
            case 4:procesar4();break;
            case 5:procesar5();break;
            case 6:procesar6();break;
            case 7:procesar7();break;
            case 8:procesar8();break;
        }
    }
    while(opcion!=10);

    return 0;
}
