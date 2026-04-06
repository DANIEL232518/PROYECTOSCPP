#include <iostream>
using namespace std;
int main() {
    int n;
    cout << "ingrese la cantidad de sumas: "<<endl;
    cin>>n;
    if (n<=0){
        cout << "por favor el numero que ingreso debe ser mayor a cero, hazlo de nuevo" <<endl;
        return 0;
    }
    int suma=0;
    for (int i=1;i<=n;i++){

        suma+=1;
        cout << 1  ;
        if (i<n){
            cout << "+";
        }
    }
    cout << "  la suma de los numero de 1 en 1 "<< n << "veces es: " << suma <<endl;
    return 0;
}