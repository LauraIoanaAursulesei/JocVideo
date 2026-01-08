#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
using namespace std;

class Personaj {
private:
	string nume;
	int nrAbilitati;
	string* numeAbilitati;
	float* costAbilitati;
	const int cod;
public:
	Personaj(string _nume, int _nrAbilitati, string* _numeAbilitati, float* _costAbilitati, int _cod) :cod(_cod) {
		nume = _nume;
		nrAbilitati = _nrAbilitati;
		if (_numeAbilitati != nullptr) {
			numeAbilitati = new string[nrAbilitati];
			for (int i = 0; i < nrAbilitati; i++) {
				numeAbilitati[i] = _numeAbilitati[i];
			}
		}
		if (_costAbilitati != nullptr) {
			costAbilitati = new float[nrAbilitati];
			for (int i = 0; i < nrAbilitati; i++) {
				costAbilitati[i] = _costAbilitati[i];
			}
		}
	}

	~Personaj() {
		if (numeAbilitati != nullptr) {
			delete[] numeAbilitati;
		}
		if (costAbilitati != nullptr) {
			delete[] costAbilitati;
		}
	}

	Personaj operator+ (float valoare) {
		float* costuriNoi = new float[nrAbilitati];
		for (int i = 0; i < nrAbilitati; i++) {
			costuriNoi[i] = costuriNoi[i] + valoare;
		}
		if (costAbilitati != nullptr) {
			delete[] costAbilitati;
		}
		costAbilitati = costuriNoi;
		//delete[]costuriNoi;
		Personaj personaj(nume, nrAbilitati, numeAbilitati, costuriNoi, cod);
		return personaj;
	}

	friend ostream& operator<<(ostream& out, const Personaj& p) {
		out << p.nume << endl;
		out << p.nrAbilitati << endl;
		if (p.numeAbilitati != nullptr) {
			for (int i = 0; i < p.nrAbilitati; i++) {
				out << p.numeAbilitati[i] << " ";
			}
			out << endl;
		}
		if (p.costAbilitati != nullptr) {
			for (int i = 0; i < p.nrAbilitati; i++) {
				out << p.costAbilitati[i] << " ";
			}
			out << endl;
		}
		out << p.cod << endl;
		return out;
	}
};

class Master :Personaj{
private:
	string titlu;
public:
	Master(string _titlu, string _nume, int _nrAbilitati, string* _numeAbilitati, float* _costAbilitati, int _cod) :Personaj(_nume, _nrAbilitati, _numeAbilitati, _costAbilitati, _cod) {
		titlu = _titlu;
	}

	friend ostream& operator<<(ostream& out, const Master& m) {
		out << (Personaj&)m;
		out << m.titlu << endl;
		return out;
	}


};

int main() {
	string numeAbilitati[] = { "invizibil", "ataca", "leviteaza" };
	float costAbilitati[] = { 500, 900, 1200 };
	Personaj p1("Zelda", 3, numeAbilitati, costAbilitati, 5);

	cout << p1 << endl;

	Personaj p2 = p1 + 100;
	cout << p2 << endl;
}