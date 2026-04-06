#include <iostream>
using namespace std;
int main() {
    int n;
    cout << "ingrese el numero de varibales de la ecuacion lineal: ";
    cin >> n;
    if (n<=0){
        cout << "el numero de varibles debe ser mayor a 0 por favor hazlo de nuevo" <<endl;
        return 0;
    }
    cout << "la ecuacion lineal es: "<<endl;
    for (int i=1;i<=n;i++){
        cout<< "a" << i << "x" << i;
        if (i<n){
            cout << "+";
        } 
    }
    cout << "=b" <<endl;
    return 0;
}