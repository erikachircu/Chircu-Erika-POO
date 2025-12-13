#include <iostream>
#include <string>

using namespace std;

// Forward declarations for friend functions and other classes used in friendships
class Echipaj;
class Cursa;

// Class 1: Avion (A)
class Avion {
private:
		const int id;
		string* model; // allocated on heap
		int capacity;
		const double maxSpeed;
		static int totalAvioane;

public:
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

		// Copy constructor (deep copy)
		Avion(const Avion& other)
			: id(other.id), model(new string(*other.model)), capacity(other.capacity), maxSpeed(other.maxSpeed)
		{
				++totalAvioane;
		}

		// Destructor
		~Avion() {
				delete model;
				--totalAvioane;
		}

		// Getters
		int getId() const { return id; }
		const string& getModel() const { return *model; }
		int getCapacity() const { return capacity; }
		double getMaxSpeed() const { return maxSpeed; }

		// Setters (for non-const attributes)
		void setModel(const string& m) { *model = m; }
		void setCapacity(int cap) { capacity = cap; }

		// Static accessor
		static int getTotalAvioane() { return totalAvioane; }

		// static processing function
		static void printTotal() {
				cout << "Total avioane: " << totalAvioane << '\n';
		}

		// friend global function that will access private members
		friend void printAvionEchipajInfo(const Avion& a, const Echipaj& e);
};

int Avion::totalAvioane = 0;

// Class 2: Echipaj (E)
class Echipaj {
private:
		const int cid;
		string* lider; // allocated on heap
		int membri;
		const bool international;
		static int totalEchipaje;

public:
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

		// Copy constructor (deep copy)
		Echipaj(const Echipaj& other)
			: cid(other.cid), lider(new string(*other.lider)), membri(other.membri), international(other.international)
		{
				++totalEchipaje;
		}

		// Destructor
		~Echipaj() {
				delete lider;
				--totalEchipaje;
		}

		// Getters
		int getCid() const { return cid; }
		const string& getLider() const { return *lider; }
		int getMembri() const { return membri; }
		bool isInternational() const { return international; }

		// Setters (only for non-const members)
		void setLider(const string& nume) { *lider = nume; }
		void setMembri(int m) { membri = m; }

		// Static accessor
		static int getTotalEchipaje() { return totalEchipaje; }

		static void printTotal() {
				cout << "Total echipaje: " << totalEchipaje << '\n';
		}

		// friend function to access private members
		friend void printAvionEchipajInfo(const Avion& a, const Echipaj& e);
};

int Echipaj::totalEchipaje = 0;

// Class 3: Cursa (C)
class Cursa {
private:
		const int fid;
		string* ruta; // allocated on heap (origin->dest)
		double durata;
		const bool comercial;
		static int totalCurse;

public:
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

		// Copy constructor (deep copy)
		Cursa(const Cursa& other)
			: fid(other.fid), ruta(new string(*other.ruta)), durata(other.durata), comercial(other.comercial)
		{
				++totalCurse;
		}

		// Destructor
		~Cursa() {
				delete ruta;
				--totalCurse;
		}

		// Getters
		int getFid() const { return fid; }
		const string& getRuta() const { return *ruta; }
		double getDurata() const { return durata; }
		bool isComercial() const { return comercial; }

		// Setters
		void setRuta(const string& r) { *ruta = r; }
		void setDurata(double d) { durata = d; }

		// Static accessor
		static int getTotalCurse() { return totalCurse; }

		static void printTotal() {
				cout << "Total curse: " << totalCurse << '\n';
		}

		// friend function to manipulate private members
		friend void mergeCurse(Cursa& dest, const Cursa& src);
};

int Cursa::totalCurse = 0;

// Global friend functions (declared as friends inside classes)
void printAvionEchipajInfo(const Avion& a, const Echipaj& e) {
	cout << "[Friend] Avion id=" << a.id << ", model=" << *a.model
		 << " | Echipaj cid=" << e.cid << ", lider=" << *e.lider
		 << ", membri=" << e.membri << '\n';
}

void mergeCurse(Cursa& dest, const Cursa& src) {
	// merge route descriptions and add durations
	*dest.ruta = *dest.ruta + " + " + *src.ruta;
	dest.durata += src.durata;
}

int main() {
	cout << "--- Faza 2: privatizare a atributelor, destructors, copy ctors, getters/setters --" << endl << endl;

	// Avion: call all three constructors and test copy ctor
	Avion a1; // default
	Avion a2(2, "Airbus A320");
	Avion a3(3, "Boeing 777", 350, 920.5);
	Avion a3copy = a3; // copy constructor

	cout << "Avioane created:\n";
	cout << "a1: id=" << a1.getId() << ", model=" << a1.getModel() << ", capacity=" << a1.getCapacity() << ", maxSpeed=" << a1.getMaxSpeed() << '\n';
	cout << "a2: id=" << a2.getId() << ", model=" << a2.getModel() << ", capacity=" << a2.getCapacity() << ", maxSpeed=" << a2.getMaxSpeed() << '\n';
	cout << "a3: id=" << a3.getId() << ", model=" << a3.getModel() << ", capacity=" << a3.getCapacity() << ", maxSpeed=" << a3.getMaxSpeed() << '\n';
	cout << "a3copy (copied): id=" << a3copy.getId() << ", model=" << a3copy.getModel() << '\n';
	Avion::printTotal();
	cout << '\n';

	// Echipaj: call all three constructors and test copy ctor
	Echipaj e1;
	Echipaj e2(2, "Ionescu");
	Echipaj e3(3, "Marin", 8, true);
	Echipaj e3copy = e3;

	cout << "Echipaje created:\n";
	cout << "e1: cid=" << e1.getCid() << ", lider=" << e1.getLider() << ", membri=" << e1.getMembri() << ", international=" << (e1.isInternational()?"yes":"no") << '\n';
	cout << "e2: cid=" << e2.getCid() << ", lider=" << e2.getLider() << ", membri=" << e2.getMembri() << ", international=" << (e2.isInternational()?"yes":"no") << '\n';
	cout << "e3: cid=" << e3.getCid() << ", lider=" << e3.getLider() << ", membri=" << e3.getMembri() << ", international=" << (e3.isInternational()?"yes":"no") << '\n';
	cout << "e3copy: cid=" << e3copy.getCid() << ", lider=" << e3copy.getLider() << '\n';
	Echipaj::printTotal();
	cout << '\n';

	// Cursa: call all three constructors and test copy ctor
	Cursa c1;
	Cursa c2(2, "Timisoara - Iasi");
	Cursa c3(3, "Oradea - Bucuresti", 1.25, false);
	Cursa c3copy = c3;

	cout << "Curse created:\n";
	cout << "c1: fid=" << c1.getFid() << ", ruta=" << c1.getRuta() << ", durata=" << c1.getDurata() << ", comercial=" << (c1.isComercial()?"yes":"no") << '\n';
	cout << "c2: fid=" << c2.getFid() << ", ruta=" << c2.getRuta() << ", durata=" << c2.getDurata() << ", comercial=" << (c2.isComercial()?"yes":"no") << '\n';
	cout << "c3: fid=" << c3.getFid() << ", ruta=" << c3.getRuta() << ", durata=" << c3.getDurata() << ", comercial=" << (c3.isComercial()?"yes":"no") << '\n';
	cout << "c3copy: fid=" << c3copy.getFid() << ", ruta=" << c3copy.getRuta() << '\n';
	Cursa::printTotal();
	cout << '\n';

	// Use friend function to print combined info
	printAvionEchipajInfo(a2, e2);

	// Use friend function to merge two curse
	cout << "Merging c2 and c3 into c2..." << endl;
	mergeCurse(c2, c3);
	cout << "c2 after merge: ruta=" << c2.getRuta() << ", durata=" << c2.getDurata() << '\n';

	cout << "Faza 2 completed." << endl;
	return 0;
}

