#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAX = 1000000;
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
        void cargarAleatorio(int cant)
        {
            srand(time(nullptr));
            n = 0;
            int x = 0;
            for(int i = 0; i<cant;i++)
            {
                x = 1+rand()%1000;
                adicionar(x);
            }
        }
        void ordenarBurbuja()
        {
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
        }
    }
    while(opcion!=10);

    return 0;
}
