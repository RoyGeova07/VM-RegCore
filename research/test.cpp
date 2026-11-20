#include<iostream>
#include<expected>
#include<variant>
#include<optional>
#include<string>
#include<span>
#include<vector>
#include<array>

//1. expected, 2. variant, 3. optional, 4. visit 

using namespace std;

optional<double>dividir(double a,double b)
{

    if(b==0.0)
    {

        return nullopt;//sin valor

    }
    return a/b;

}

//esta funcion acepta cualquier contenedor contiguo de enteros 
//se pasa por valor porque un span solo ocupa 2 punteros/tamanios, es baratisimo
void imprimir_elementos(span<const int>datos)
{

    cout<<"Cantidad: "<<datos.size()<<" -> [ ";
    for(int n:datos)    
    {

        cout<<n<<" ";

    }
    cout<<"]\n";

}

int main()
{


    auto res1=dividir(10.0,2.0);
    auto res2=dividir(10.0,0.0);
    cout<<"\nEjemplo de uso de expected\n";
    expected<int,int>resultado=10;
    cout<<resultado.value()<<"\n";
    
    cout<<"\nEjemplo de uso de variant\n";
    variant<int,double,string>dato;

    dato=42;
    cout<<"Entero: "<<get<int>(dato)<<"\n";
    dato=3.14;
    if(holds_alternative<double>(dato))
    {

        cout<<"Double: "<<get<double>(dato)<<"\n";

    }

    cout<<"\nEjemplo de uso de optional\n";
    if(res1)
    {

        cout<<"Resultado: "<<*res1<<"\n";

    }
    cout<<"Con respaldo: "<<res2.value_or(-1.0)<<"\n";

    cout<<"\nEjemplo de uso de visit\n";
    variant<int,double,string>dato2;
    dato2=34;

    visit([](const auto& valor)
    {

        cout<<"El valor es: "<<valor<<"\n";

    },dato2);

    dato2="Hola c++23";
    visit([](const auto& valor)
    {

        cout<<"Ahora el valor es: "<<valor<<"\n";

    },dato2);

    cout<<"\nEjemplo de uso de span\n";
    vector<int>vec={10,20,30,40,50};

    array<int,3>arr_std={1,2,3};
    imprimir_elementos(arr_std);

    int arrC[]={100,200,300,400};
    imprimir_elementos(arrC);

    span<int>vista_completa(vec);
    auto sub_vista=vista_completa.subspan(1,3); 

    cout<<"\nSubspan del vector:\n";
    imprimir_elementos(sub_vista);



    return 0;
}
