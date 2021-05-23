#include <iostream>
#include <fstream>
using namespace std;
const int N = 100;

struct Korteles {
    string spalva;
    char sp;
    int num, parengta = 0, teisingai = 0, kiek;
} kort[N];

struct Mokyniai {
    string vardas;
    char sp[11];
    int num[11], teisingai = 0;
} mok[N];

void skaityti(int &n, int &m, int &p) {
    char eil[15];
    ifstream fin("Pradiniai duomenys.txt");
    fin >> n;
    for(int i = 0; i < n; i++) {
        fin.ignore();
        fin.get(eil, sizeof eil);
        kort[i].spalva = eil;
        fin >> kort[i].sp >> kort[i].num >> kort[i].kiek;
    }
    fin >> m >> p;
    for(int i = 0; i < m; i++) {
        fin.ignore();
        fin.get(eil, sizeof eil);
        mok[i].vardas = eil;
        for(int j = 0; j < p; j++) {
            fin >> mok[i].sp[j] >> mok[i].num[j];
        }
    }
    fin.close();
}
void informacija(int n, int m, int p) {
    for(int i = 0; i < m; i++) {
        for(int j = 0; j < p; j++) {
            for(int x = 0; x < n; x++) {
                if(kort[x].sp == mok[i].sp[j]) {
                    kort[x].kiek--;
                    kort[x].parengta++;
                    if(kort[x].num == mok[i].num[j]) {
                        mok[i].teisingai++;
                        kort[x].teisingai++;
                    }
                }
            }
        }
    }
}
void rezultatas(int m, int n) {
    ofstream fout("Rezultatai.txt");
    for(int i = 0; i < m; i++) {
        fout << mok[i].vardas << " " << mok[i].teisingai << endl;
    }
    for(int i = 0; i < n; i++) {
        fout << kort[i].spalva << kort[i].parengta << " " << kort[i].teisingai << " "<< kort[i].kiek << endl;
    }
    fout.close();
}
int main()
{
    int n, m, p, teisingai;
    skaityti(n, m, p);
    informacija(n, m, p);
    rezultatas(m, n);
    return 0;
}
