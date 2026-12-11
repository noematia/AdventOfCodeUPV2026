#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

struct Nodo {
    int key;
    int contador;
    bool ocupado;
};

class TablaHash {
    private:
    Nodo* tabla;
    int m;

    int hash(int k){
        return k%m;
    }
    public:
    TablaHash(int tamanyo){
        m=tamanyo;
        tabla=new Nodo[m];
        
        for(int i=0;i<m;i++){
            tabla[i].key=0;
            tabla[i].contador=0;
            tabla[i].ocupado=false;
        }
    }
    ~TablaHash() {
        delete[] tabla;
    }
    void Insertar(int key_){
        int idx_ini=hash(key_);
        int i=0;

        while(i<m){
            int idx=(idx_ini+i)%m;
            if(!tabla[idx].ocupado){
                tabla[idx].key=key_;
                tabla[idx].contador=1;
                tabla[idx].ocupado=true;
                return;
            }else if(tabla[idx].key==key_){
                tabla[idx].contador++;
                return;
            }
            i++;
        }
    }

    int contarOcupados(){
        int total=0;
        for(int i=0;i<m;i++){
            if(tabla[i].ocupado){
                total++;
            }
        }
        return total;
    }

    void copiaElementos(Nodo*destino){
        int pos=0;
        for(int i=0;i<m;i++){
            if(tabla[i].ocupado){
                destino[pos]=tabla[i];
                pos++;
            }
        }
    }
};

bool compararContador(const Nodo& a, const Nodo& b) {
    return a.contador<b.contador;
}
int main(){
    ifstream archivo("input.txt");
    if(!archivo.is_open()){
        cerr<<"No se puede abrir"<<endl;
        return 1;
    }


TablaHash TablaID(5003);
int id;

while(archivo>>id){
    TablaID.Insertar(id);
}
archivo.close();
int total=TablaID.contarOcupados();
if(total>=3){
    Nodo*lista=new Nodo[total];
    TablaID.copiaElementos(lista);
    sort(lista,lista+total,compararContador);
    int id1=lista[0].key;
    int id2=lista[1].key;
    int id3=lista[2].key;
    int resultado=id1*id2*id3;
    cout<<"ID mas frecuentes:"<<endl;
    cout<<"ID 1="<<id1<<"->"<<lista[0].contador<<endl;
    cout<<"ID 2="<<id2<<"->"<<lista[1].contador<<endl;
    cout<<"ID 3="<<id3<<"->"<<lista[2].contador<<endl;
    cout << "Resultado = " << resultado << endl;
    delete[] lista;
}
return 0;
}