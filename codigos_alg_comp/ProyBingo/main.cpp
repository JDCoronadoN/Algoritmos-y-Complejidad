#include <iostream>
#include <set>
#include <sys/time.h>
#include <stdio.h>
using namespace std;

class Bingo
{
    private:
        set<set<int>>cartones;
    public:
        void generarCartones(int n)
        {
            cartones.clear();
            srand(time(nullptr));
            while(cartones.size()<n)
            {
                set<int> carton;
                while(carton.size()<15)
                {
                    int x = rand()%90+1;
                    carton.insert(x);
                }
                cartones.insert(carton);
            }
        }
        void mostrarCartones()
        {
            int nroCarton = 1;
            for(const auto&carton:cartones)
            {
                cout<<"Carton nro "<<nroCarton<<endl;
                cout<<"[";
                for(const auto&x:carton)
                {
                    cout<<x<<",";
                }
                cout<<"]"<<endl;
                nroCarton++;
            }
        }
        void mostrarCartones100()
        {
            int nroCarton = 1;
            for(const auto&carton:cartones)
            {
                cout<<"Carton nro "<<nroCarton<<endl;
                cout<<"[";
                for(const auto&x:carton)
                {
                    cout<<x<<",";
                }
                cout<<"]"<<endl;
                nroCarton++;
                if(nroCarton>100)
                    break;
            }
        }
        void agregarCartonPrueba()
        {
            set<int> carton1 = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
            set<int> carton2 = {2,4,6,8,10,12,14,16,18,20,22,24,26,28,30};
            cartones.insert(carton1);
            cartones.insert(carton2);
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

};
//--------------------
Bingo * miBingo = new Bingo();
//--------------------
void procesar1()
{
    system("cls");
    int n;
    cout<<"cuantos cartones?:";
    cin>>n;
    miBingo->mostrarHora();
    miBingo->generarCartones(n);
    miBingo->mostrarHora();
    system("pause");
}
void procesar2()
{
    system("cls");
    miBingo->mostrarCartones();
    system("pause");

}
void procesar3()
{
    system("cls");
    miBingo->mostrarCartones100();
    system("pause");

}
void procesar4()
{
    system("cls");
    miBingo->agregarCartonPrueba();
    miBingo->mostrarCartones();
    system("pause");

}

int main()
{
    cout << "GENERAR CARTONES DE BINGO" << endl;
    int opcion = 0;
    do
    {
        system("cls");
        cout<<endl;
        cout << "1.- Generar cartones" << endl;
        cout << "2.- Mostrar cartones" << endl;
        cout << "3.- Mostrar los 100 primeros cartones" << endl;
        cout << "4.- Adicionar carton de prueba" << endl;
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
