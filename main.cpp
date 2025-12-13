#include <iostream>
#include <string>

using namespace std;

// Class 1: Avion (A)
class Avion {
public:
		const int id;
		string* model; // allocated on heap
		int capacity;
		const double maxSpeed;
		static int totalAvioane;

		// Constructor 1: default
		Avion()
			: id(1), model(new string("Boeing 737")), capacity(180), maxSpeed(800.0)
		{
				++totalAvioane;
		}

		// Constructor 2: id and model
		Avion(int _id, const string& m)
			: id(_id), model(new string(m)), capacity(150), maxSpeed(750.0)
		{
				++totalAvioane;
		}

		// Constructor 3: full
		Avion(int _id, const string& m, int cap, double speed)
			: id(_id), model(new string(m)), capacity(cap), maxSpeed(speed)
		{
				++totalAvioane;
		}

		// static processing function
		static void printTotal() {
				cout << "Total avioane: " << totalAvioane << '\n';
		}
};

int Avion::totalAvioane = 0;

// Class 2: Echipaj (E)
class Echipaj {
public:
		const int cid;
		string* lider; // allocated on heap
		int membri;
		const bool international;
		static int totalEchipaje;

		Echipaj()
			: cid(1), lider(new string("Popescu")), membri(5), international(false)
		{
				++totalEchipaje;
		}

		Echipaj(int _cid, const string& numeLider)
			: cid(_cid), lider(new string(numeLider)), membri(6), international(false)
		{
				++totalEchipaje;
		}

		Echipaj(int _cid, const string& numeLider, int _membri, bool intl)
			: cid(_cid), lider(new string(numeLider)), membri(_membri), international(intl)
		{
				++totalEchipaje;
		}

		static void printTotal() {
				cout << "Total echipaje: " << totalEchipaje << '\n';
		}
};

int Echipaj::totalEchipaje = 0;

// Class 3: Cursa (C)
class Cursa {
public:
		const int fid;
		string* ruta; // allocated on heap (origin->dest)
		double durata;
		const bool comercial;
		static int totalCurse;

		Cursa()
			: fid(1), ruta(new string("Bucuresti - Cluj")), durata(1.5), comercial(true)
		{
				++totalCurse;
		}

		Cursa(int _fid, const string& _ruta)
			: fid(_fid), ruta(new string(_ruta)), durata(2.0), comercial(true)
		{
				++totalCurse;
		}

		Cursa(int _fid, const string& _ruta, double _durata, bool _com)
			: fid(_fid), ruta(new string(_ruta)), durata(_durata), comercial(_com)
		{
				++totalCurse;
		}

		static void printTotal() {
				cout << "Total curse: " << totalCurse << '\n';
		}
};

int Cursa::totalCurse = 0;

int main() {
		cout << "--- Faza 1: C E A (Avion, Echipaj, Cursa) --" << endl << endl;

		// Avion: call all three constructors
		Avion a1; // default
		Avion a2(2, "Airbus A320");
		Avion a3(3, "Boeing 777", 350, 920.5);

		cout << "Avioane created:\n";
		cout << "a1: id=" << a1.id << ", model=" << *a1.model << ", capacity=" << a1.capacity << ", maxSpeed=" << a1.maxSpeed << '\n';
		cout << "a2: id=" << a2.id << ", model=" << *a2.model << ", capacity=" << a2.capacity << ", maxSpeed=" << a2.maxSpeed << '\n';
		cout << "a3: id=" << a3.id << ", model=" << *a3.model << ", capacity=" << a3.capacity << ", maxSpeed=" << a3.maxSpeed << '\n';
		Avion::printTotal();
		cout << '\n';

		// Echipaj: call all three constructors
		Echipaj e1;
		Echipaj e2(2, "Ionescu");
		Echipaj e3(3, "Marin", 8, true);

		cout << "Echipaje created:\n";
		cout << "e1: cid=" << e1.cid << ", lider=" << *e1.lider << ", membri=" << e1.membri << ", international=" << (e1.international?"yes":"no") << '\n';
		cout << "e2: cid=" << e2.cid << ", lider=" << *e2.lider << ", membri=" << e2.membri << ", international=" << (e2.international?"yes":"no") << '\n';
		cout << "e3: cid=" << e3.cid << ", lider=" << *e3.lider << ", membri=" << e3.membri << ", international=" << (e3.international?"yes":"no") << '\n';
		Echipaj::printTotal();
		cout << '\n';

		// Cursa: call all three constructors
		Cursa c1;
		Cursa c2(2, "Timisoara - Iasi");
		Cursa c3(3, "Oradea - Bucuresti", 1.25, false);

		cout << "Curse created:\n";
		cout << "c1: fid=" << c1.fid << ", ruta=" << *c1.ruta << ", durata=" << c1.durata << ", comercial=" << (c1.comercial?"yes":"no") << '\n';
		cout << "c2: fid=" << c2.fid << ", ruta=" << *c2.ruta << ", durata=" << c2.durata << ", comercial=" << (c2.comercial?"yes":"no") << '\n';
		cout << "c3: fid=" << c3.fid << ", ruta=" << *c3.ruta << ", durata=" << c3.durata << ", comercial=" << (c3.comercial?"yes":"no") << '\n';
		Cursa::printTotal();
		cout << '\n';

		// Clean up heap allocations (Phase 1 didn't mandate destructors, so free here)
		delete a1.model; delete a2.model; delete a3.model;
		delete e1.lider; delete e2.lider; delete e3.lider;
		delete c1.ruta; delete c2.ruta; delete c3.ruta;

		cout << "Faza 1 completed." << endl;
		return 0;
}

