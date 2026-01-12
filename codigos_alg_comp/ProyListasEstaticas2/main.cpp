#include <iostream>
//#include <cstdlib>
#include <time.h>
#include <stdio.h>
#include <sys/time.h>
using namespace std;

const int MAX = 100000000;
class ListaEstatica
{
    private:
        int V[MAX];
        int n;
    public:
        ListaEstatica()
        {
            n = 0;
        }
        void adicionar(int x)
        {
            if(n<MAX)
            {
                V[n] = x;
                n++;
            }
        }
        void mostrar()
        {
            for(int i = 0; i<n;i++)
            {
                cout<<V[i]<<", ";
            }
        }
        void mostrar(int nultimos)
        {
            for(int i = n-nultimos; i<n;i++)
            {
                cout<<V[i]<<", ";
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
                adicionar(x);
            }
        }
        void ordenarBurbuja()
        {
            cout<<endl;
            mostrarHora();
            bool ordenado = false;
            int j = 0;
            while(j<n-1 && ordenado ==false)
            {
                ordenado = true;
                for(int i=0;i<n-1-j;i++)
                {
                    if(V[i]>V[i+1])
                    {
                        int aux = V[i];
                        V[i] = V[i+1];
                        V[i+1] = aux;
                        ordenado = false;
                    }
                }
                j++;
            }
            cout<<endl;
            mostrarHora();
        }
        void separarPorPivote(int izq,int der,int pivote,int &i,int &j)
        {
            i = izq;
            j = der;
            do
            {
                while(V[i]<pivote && i<der)
                    i++;
                while(V[j]>pivote && j>izq)
                    j--;
                if(i<=j)
                {
                    int aux = V[i];
                    V[i] = V[j];
                    V[j] = aux;
                    i++;
                    j--;
                }
            }while(i<=j);
        }
        void quickSort(int izq,int der)
        {
            if(izq>=der)
            {
                return;
            }
            else
            {
                int pivote = V[(izq+der)/2];
                int i,j;//parametros por referec.
                separarPorPivote(izq,der,pivote,i,j);
                quickSort(izq,j);
                quickSort(i,der);
            }
        }
        void quickSort()
        {
            mostrarHora();
            quickSort(0,n-1);
            mostrarHora();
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
        //si no existe retornara -1
        //si existe retorna la posicion
        int busquedaBinaria(int x)
        {
            int izq = 0;
            int der = n-1;
            while(izq<=der)
            {
                int medio = (izq+der)/2;
                if(V[medio] == x)
                    return medio;
                if(x>V[medio])
                    izq = medio+1;
                else
                    der = der-1;
            }
            return -1;
        }
        int busquedaLineal(int x)
        {
            for(int i = 0;i<n;i++)
            {
                if(V[i] == x)
                    return i;
            }
            return -1;
        }
};
//---- variable global---------------------
ListaEstatica * miLista;
//------METODOS PRINCIPALES DEL MAIN-------
void procesar1()
{
    system("cls");
    int x;
    cout<<"ingrese un numero:";
    cin>>x;
    miLista->adicionar(x);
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
    cout<<"Ingrese la cantidad de datos a cargar:";
    cin>>n;
    miLista->cargarAleatorio(n);
    cout<<"cargado correctamente"<<endl;
    cout<<endl;
    system("pause");
}
void procesar4()
{
    system("cls");
    cout<<"INICIO DEL ORDENAMIENTO:"<<endl;
    miLista->ordenarBurbuja();
    cout<<"FIN ORDENAMIENTO!!!"<<endl;
    system("pause");
}
void procesar5()
{
    system("cls");
    cout<<"INICIO DEL ORDENAMIENTO:"<<endl;
    miLista->quickSort();
    cout<<"FIN ORDENAMIENTO!!!"<<endl;
    system("pause");
}
void procesar6()
{
    system("cls");
    int n;
    cout<<"Ingrese la cantidad de numeros a mostrar:";
    cin>>n;
    cout<<endl;
    miLista->mostrar(n);
    cout<<endl;
    system("pause");
}
void procesar7()
{
    system("cls");
    miLista->quickSort();
    int x;
    cout<<"Ingrese el numero a buscar:";
    cin>>x;
    cout<<endl;
    miLista->mostrarHora();
    int pos = miLista->busquedaBinaria(x);
    miLista->mostrarHora();
    if(pos !=-1)
        cout<<"Existe en la posicion:"<<pos<<endl;
    else
        cout<<"No existe!!!:"<<endl;

    system("pause");
}
void procesar8()
{
    system("cls");
    int x;
    cout<<"Ingrese el numero a buscar:";
    cin>>x;
    cout<<endl;
    miLista->mostrarHora();
    int pos = miLista->busquedaLineal(x);
    miLista->mostrarHora();
    if(pos !=-1)
        cout<<"Existe en la posicion:"<<pos<<endl;
    else
        cout<<"No existe!!!:"<<endl;

    system("pause");
}
int main()
{
    miLista = new ListaEstatica();
    int opcion = 0;
    do
    {
        system("cls");
        cout<<endl;
        cout << "1.- Adicionar un elemento" << endl;
        cout << "2.- Mostrar todos" << endl;
        cout << "3.- Cargar datos aleatorios" << endl;
        cout << "4.- Ordenar burbuja" << endl;
        cout << "5.- Ordenar quick sort" << endl;
        cout << "6.- Mostrar n ultimos numeros" << endl;
        cout << "7.- Buqueda binaria" << endl;
        cout << "8.- Busqueda lineal" << endl;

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
