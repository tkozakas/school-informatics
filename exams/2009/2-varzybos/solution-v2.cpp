#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;
const char FV[] = "U2.txt";
const char FD[] = "U2rez.txt";
struct Varzybos {
	int k, laimetoju;
	string vardas[50];
	int min[50], sek[50];
} v[8];
void rezultatas(int n)
{
	ofstream fout(FD);
	for(int i = 0; i < n; i++)
	{
		for(int j = 0; j < v[i].laimetoju; j++)
		{
			v[i].min[j] += v[i].sek[j]/60;
			v[i].sek[j] = v[i].sek[j]%60;	
			cout << v[i].vardas[j] << v[i].min[j] << " " << v[i].sek[j] << endl;
		}
	}
	fout.close();
}
int main(int argc, char** argv) {
	int n;
	char eil[20];
	ifstream fin(FV);
	fin >> n;
	fin.ignore();
	for(int i = 0; i < n; i++)
	{
		fin >> v[i].k;
		v[i].laimetoju = v[i].k/2;
		fin.ignore();
		for(int j = 0; j < v[i].k; j++)
		{
			fin.get(eil, sizeof eil);
			v[i].vardas[j] = eil;
			fin >> v[i].min[j] >> v[i].sek[j];
			v[i].sek[j] += v[i].min[j]*60;
			v[i].min[j] = 0;
			fin.ignore();
		}
		for(int j = 0; j < v[i].k; j++)
		{
			for(int y = j+1; y < v[i].k; y++)
			{
				if(v[i].sek[j] > v[i].sek[y])
				{
					swap(v[i].sek[j], v[i].sek[y]);
					swap(v[i].vardas[j], v[i].vardas[y]);
				}
			}	
		}
	}
	rezultatas(n);
	fin.close();
	return 0;
}
