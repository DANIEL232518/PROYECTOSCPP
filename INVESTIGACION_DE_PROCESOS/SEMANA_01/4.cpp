#include <iostream>
using namespace std;
int main() {
    int n;
    cout <<"por favor ingrese la cantidad que terminos al cuadrado desea sumar: " <<endl;
    cin>>n;
    if (n<=0){
        cout<<" por favor ingrese otro valor mayor a cero, intentalo de nuevo " << endl;
        return 0;
    }
    int cuadrado=0;
    for(int i=1;i<=n;i++){
        cuadrado += i*i;
        cout<<i*i;
        if(i<n){
            cout<<"+";
        }
    }
    cout<<"="<<cuadrado;
}