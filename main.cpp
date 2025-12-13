#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>
#include <fstream>

using namespace std;

// -------------------------------
// Proiect POO - Faze 1..7 (comentarii în română)
// Acest fișier implementează cerințele temei pe etape.
// Pentru fiecare clasă există:
// - atribute normale, statice și const
// - pointeri alocați pe HEAP acolo unde se cere
// - cel puțin 3 constructori diferiți
// - copy constructor și destructor (gestionare memorie)
// - operatori supraincarcați și funcții friend acolo unde este nevoie
// - metode pentru I/O text și binar (faze ulterioare)
// Comentariile de mai jos explică părțile importante în detaliu.
// -------------------------------

// Forward declarations for friend functions and other classes used in friendships
class Echipaj;
class Cursa;

// Clasa 1: Avion (A)
// Reprezintă un avion cu atribute fundamentale. Aici explicăm rolul membrilor:
// - `id` (const): identificator fix al obiectului
// - `model` (pointer, HEAP): stocat dinamic pentru a respecta cerința
// - `capacity`: număr de locuri sau capacitate (ex: pasageri)
// - `maxSpeed` (const): viteză maximă, fixă după creare
// - `totalAvioane` (static): contor pentru toate obiectele create
// Clasa furnizează și operații de citire/scriere și operatori necesari testelor.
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
		virtual ~Avion() {
				delete model;
				--totalAvioane;
		}

		// Assignment operator (copy non-const members)
		Avion& operator=(const Avion& other) {
			if (this == &other) return *this;
			// id and maxSpeed are const; do not modify
			*model = *other.model;
			capacity = other.capacity;
			return *this;
		}

		// Equality operator
		bool operator==(const Avion& other) const {
			return (*model == *other.model) && (capacity == other.capacity) && (maxSpeed == other.maxSpeed);
		}

		// Less-than by capacity
		bool operator<(const Avion& other) const {
			return capacity < other.capacity;
		}

		// Merge two avioane -> returns new Avion (keeps this->id)
		Avion operator+(const Avion& other) const {
			string merged = *model + "-" + *other.model;
			int cap = capacity + other.capacity;
			double sp = (maxSpeed > other.maxSpeed) ? maxSpeed : other.maxSpeed;
			return Avion(id, merged, cap, sp);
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


		// Text I/O
		void writeText(ofstream& out) const {
			out << id << '\n' << *model << '\n' << capacity << '\n' << maxSpeed << '\n';
		}

		static Avion readText(ifstream& in) {
			int _id; if (!(in >> _id)) return Avion(); in.ignore();
			string m; getline(in, m);
			int cap; double sp; in >> cap >> sp; in.ignore();
			return Avion(_id, m, cap, sp);
		}

		// Binary I/O
		void writeBinary(ofstream& out) const {
			out.write(reinterpret_cast<const char*>(&id), sizeof(id));
			size_t len = model->size(); out.write(reinterpret_cast<const char*>(&len), sizeof(len));
			out.write(model->c_str(), len);
			out.write(reinterpret_cast<const char*>(&capacity), sizeof(capacity));
			out.write(reinterpret_cast<const char*>(&maxSpeed), sizeof(maxSpeed));
		}

		static Avion readBinary(ifstream& in) {
			int _id; if(!in.read(reinterpret_cast<char*>(&_id), sizeof(_id))) return Avion();
			size_t len; in.read(reinterpret_cast<char*>(&len), sizeof(len));
			string m; m.resize(len); in.read(&m[0], len);
			int cap; double sp; in.read(reinterpret_cast<char*>(&cap), sizeof(cap)); in.read(reinterpret_cast<char*>(&sp), sizeof(sp));
			return Avion(_id, m, cap, sp);
		}
};

int Avion::totalAvioane = 0;

// Clasa 2: Echipaj (E)
// Reprezintă un echipaj al unui avion: lider, număr de membri și flag pentru
// caracter internațional. `lider` este stocat pe HEAP conform cerinței.
// Se oferă constructori, copy ctor (deep copy), destructor, operatori și I/O.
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

		// Assignment operator (copy non-const members)
		Echipaj& operator=(const Echipaj& other) {
			if (this == &other) return *this;
			// cid and international are const; keep original
			*lider = *other.lider;
			membri = other.membri;
			return *this;
		}

		// Add members
		Echipaj& operator+=(int more) {
			membri += more;
			return *this;
		}

		// Prefix decrement: remove one member
		Echipaj& operator--() {
			if (membri > 0) --membri;
			return *this;
		}

		// Equality
		bool operator==(const Echipaj& other) const {
			return (*lider == *other.lider) && (membri == other.membri) && (international == other.international);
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

		// Text I/O
		void writeText(ofstream& out) const {
			out << cid << '\n' << *lider << '\n' << membri << '\n' << international << '\n';
		}

		static Echipaj readText(ifstream& in) {
			int _cid; if(!(in >> _cid)) return Echipaj(); in.ignore();
			string ld; getline(in, ld); int memb; bool intl; in >> memb >> intl; in.ignore();
			return Echipaj(_cid, ld, memb, intl);
		}

		// Binary I/O
		void writeBinary(ofstream& out) const {
			out.write(reinterpret_cast<const char*>(&cid), sizeof(cid));
			size_t len = lider->size(); out.write(reinterpret_cast<const char*>(&len), sizeof(len));
			out.write(lider->c_str(), len);
			out.write(reinterpret_cast<const char*>(&membri), sizeof(membri));
			out.write(reinterpret_cast<const char*>(&international), sizeof(international));
		}

		static Echipaj readBinary(ifstream& in) {
			int _cid; if(!in.read(reinterpret_cast<char*>(&_cid), sizeof(_cid))) return Echipaj();
			size_t len; in.read(reinterpret_cast<char*>(&len), sizeof(len)); string ld; ld.resize(len); in.read(&ld[0], len);
			int memb; bool intl; in.read(reinterpret_cast<char*>(&memb), sizeof(memb)); in.read(reinterpret_cast<char*>(&intl), sizeof(intl));
			return Echipaj(_cid, ld, memb, intl);
		}
};

int Echipaj::totalEchipaje = 0;

// Clasa 3: Cursa (C)
// Reprezintă o cursă între două orașe (ruta), cu durată și flag comercial.
// `ruta` este stocată dinamic în HEAP. Clasa are constructori, copy ctor,
// destructor, operatori și metode I/O pentru testele ulterioare.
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
		virtual ~Cursa() {
				delete ruta;
				--totalCurse;
		}

		// Assignment operator (copy non-const members)
		Cursa& operator=(const Cursa& other) {
			if (this == &other) return *this;
			// fid and comercial are const; keep original
			*ruta = *other.ruta;
			durata = other.durata;
			return *this;
		}

		// Concatenate routes and sum durations
		Cursa operator+(const Cursa& other) const {
			string merged = *ruta + " + " + *other.ruta;
			double d = durata + other.durata;
			bool com = comercial && other.comercial;
			return Cursa(fid, merged, d, com);
		}

		// Compare by duration
		bool operator<(const Cursa& other) const {
			return durata < other.durata;
		}

		// Equality
		bool operator==(const Cursa& other) const {
			return (*ruta == *other.ruta) && (durata == other.durata) && (comercial == other.comercial);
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

		// Text I/O
		void writeText(ofstream& out) const {
			out << fid << '\n' << *ruta << '\n' << durata << '\n' << comercial << '\n';
		}

		static Cursa readText(ifstream& in) {
			int _fid; if(!(in >> _fid)) return Cursa(); in.ignore();
			string r; getline(in, r); double d; bool com; in >> d >> com; in.ignore();
			return Cursa(_fid, r, d, com);
		}

		// Binary I/O
		void writeBinary(ofstream& out) const {
			out.write(reinterpret_cast<const char*>(&fid), sizeof(fid));
			size_t len = ruta->size(); out.write(reinterpret_cast<const char*>(&len), sizeof(len));
			out.write(ruta->c_str(), len);
			out.write(reinterpret_cast<const char*>(&durata), sizeof(durata));
			out.write(reinterpret_cast<const char*>(&comercial), sizeof(comercial));
		}

		static Cursa readBinary(ifstream& in) {
			int _fid; if(!in.read(reinterpret_cast<char*>(&_fid), sizeof(_fid))) return Cursa();
			size_t len; in.read(reinterpret_cast<char*>(&len), sizeof(len)); string r; r.resize(len); in.read(&r[0], len);
			double d; bool com; in.read(reinterpret_cast<char*>(&d), sizeof(d)); in.read(reinterpret_cast<char*>(&com), sizeof(com));
			return Cursa(_fid, r, d, com);
		}
};

int Cursa::totalCurse = 0;

// Clasa 4: Rezervare (relație has-a)
// Reprezintă o rezervare făcută de un pasager pentru o anumită cursă.
// Are o relație de tip has-a cu `Cursa` (obiect direct) și cu `Avion` prin
// pointer (opțional). Am implementat copy ctor/deep-copy pentru a păstra
// integritatea obiectelor și destructor pentru a elibera memoria avionului.
class Rezervare {
private:
		int rezId;
		string passenger;
		Cursa cursa;      // has-a (object)
		Avion* avionPtr;  // has-a (pointer to Avion) allocated on heap

public:
		Rezervare()
			: rezId(0), passenger("Anonim"), cursa(), avionPtr(nullptr)
		{}

		Rezervare(int id, const string& name, const Cursa& c)
			: rezId(id), passenger(name), cursa(c), avionPtr(nullptr)
		{}

		Rezervare(int id, const string& name, const Cursa& c, const Avion& av)
			: rezId(id), passenger(name), cursa(c), avionPtr(new Avion(av))
		{}

		// Copy constructor (deep copy)
		Rezervare(const Rezervare& other)
			: rezId(other.rezId), passenger(other.passenger), cursa(other.cursa)
		{
				if (other.avionPtr) avionPtr = new Avion(*other.avionPtr); else avionPtr = nullptr;
		}

		// Destructor
		~Rezervare() { delete avionPtr; }

		// Assignment operator
		Rezervare& operator=(const Rezervare& other) {
				if (this == &other) return *this;
				rezId = other.rezId;
				passenger = other.passenger;
				cursa = other.cursa;
				delete avionPtr;
				avionPtr = other.avionPtr ? new Avion(*other.avionPtr) : nullptr;
				return *this;
		}

		// Equality (compare id, passenger and cursa)
		bool operator==(const Rezervare& other) const {
				bool sameAvion = false;
				if (avionPtr == nullptr && other.avionPtr == nullptr) sameAvion = true;
				else if (avionPtr && other.avionPtr) sameAvion = (*avionPtr == *other.avionPtr);
				return (rezId == other.rezId) && (passenger == other.passenger) && (cursa == other.cursa) && sameAvion;
		}

		// Merge two rezervari: concatenate passenger names and merge curse
		Rezervare operator+(const Rezervare& other) const {
				Rezervare r(*this);
				r.passenger = passenger + ", " + other.passenger;
				r.cursa = cursa + other.cursa;
				// prefer this avion if exists, otherwise copy other's
				if (avionPtr) { delete r.avionPtr; r.avionPtr = new Avion(*avionPtr); }
				else if (other.avionPtr) { delete r.avionPtr; r.avionPtr = new Avion(*other.avionPtr); }
				return r;
		}

		// Getters / setters
		int getRezId() const { return rezId; }
		const string& getPassenger() const { return passenger; }
		const Cursa& getCursa() const { return cursa; }
		const Avion* getAvion() const { return avionPtr; }

		void setRezId(int id) { rezId = id; }
		void setPassenger(const string& name) { passenger = name; }
		void setCursa(const Cursa& c) { cursa = c; }
		void setAvion(const Avion& a) { delete avionPtr; avionPtr = new Avion(a); }
    
		// Text I/O
		void writeText(ofstream& out) const {
			out << rezId << '\n' << passenger << '\n';
			cursa.writeText(out);
			bool hasAv = (avionPtr != nullptr);
			out << hasAv << '\n';
			if (hasAv) avionPtr->writeText(out);
		}

		static Rezervare readText(ifstream& in) {
			int id; if(!(in >> id)) return Rezervare(); in.ignore();
			string name; getline(in, name);
			Cursa c = Cursa::readText(in);
			bool hasAv; in >> hasAv; in.ignore();
			Rezervare r(id, name, c);
			if (hasAv) {
				Avion a = Avion::readText(in);
				r.setAvion(a);
			}
			return r;
		}

		// Binary I/O
		void writeBinary(ofstream& out) const {
			out.write(reinterpret_cast<const char*>(&rezId), sizeof(rezId));
			size_t len = passenger.size(); out.write(reinterpret_cast<const char*>(&len), sizeof(len));
			out.write(passenger.c_str(), len);
			cursa.writeBinary(out);
			bool hasAv = (avionPtr!=nullptr); out.write(reinterpret_cast<const char*>(&hasAv), sizeof(hasAv));
			if (hasAv) avionPtr->writeBinary(out);
		}

		static Rezervare readBinary(ifstream& in) {
			int id; if(!in.read(reinterpret_cast<char*>(&id), sizeof(id))) return Rezervare();
			size_t len; in.read(reinterpret_cast<char*>(&len), sizeof(len)); string name; name.resize(len); in.read(&name[0], len);
			Cursa c = Cursa::readBinary(in);
			bool hasAv; in.read(reinterpret_cast<char*>(&hasAv), sizeof(hasAv));
			Rezervare r(id, name, c);
			if (hasAv) {
				Avion a = Avion::readBinary(in);
				r.setAvion(a);
			}
			return r;
		}
};

// Faza 7: Clase derivate (is-a)
// AvionCargo moștenește `Avion` și adaugă atribute specifice pentru încărcătură.
// CursaCharter moștenește `Cursa` și adaugă atribute specifice pentru charter.
class AvionCargo : public Avion {
private:
		double cargoCapacity; // kg
		bool hasRamp;
public:
		AvionCargo()
			: Avion(), cargoCapacity(1000.0), hasRamp(true)
		{}

		AvionCargo(int _id, const string& model, int cap, double speed, double cargoKg, bool ramp)
			: Avion(_id, model, cap, speed), cargoCapacity(cargoKg), hasRamp(ramp)
		{}

		AvionCargo(const AvionCargo& other)
			: Avion(other), cargoCapacity(other.cargoCapacity), hasRamp(other.hasRamp)
		{}

		~AvionCargo() override = default;

		double getCargoCapacity() const { return cargoCapacity; }
		bool getHasRamp() const { return hasRamp; }
		void setCargoCapacity(double kg) { cargoCapacity = kg; }
		void setHasRamp(bool r) { hasRamp = r; }
};

// CursaCharter inherits Cursa
class CursaCharter : public Cursa {
private:
		string organizer;
		int maxPassengers;
public:
		CursaCharter()
			: Cursa(), organizer("Default"), maxPassengers(100)
		{}

		CursaCharter(int fid, const string& ruta, double durata, bool com, const string& org, int maxP)
			: Cursa(fid, ruta, durata, com), organizer(org), maxPassengers(maxP)
		{}

		CursaCharter(const CursaCharter& other)
			: Cursa(other), organizer(other.organizer), maxPassengers(other.maxPassengers)
		{}

		~CursaCharter() override = default;

		const string& getOrganizer() const { return organizer; }
		int getMaxPassengers() const { return maxPassengers; }
		void setOrganizer(const string& o) { organizer = o; }
		void setMaxPassengers(int m) { maxPassengers = m; }
};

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
	// Faza 2: aici testăm trecerea atributelor în zona private,
	// implementarea destructorilor pentru eliberarea HEAP și a constructorilor de copiere.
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

	// Faza 3: testăm supraincarcarea operatorilor pentru fiecare clasă
	// (operator=, operator==, operator<, operator+ / alții specifici).
	// Se afișează rezultatele pentru a verifica comportamentul.
	cout << "\n--- Faza 3: operator overloads ---" << endl;

	// Avion operators: =, ==, <, +
	a1 = a3; // assignment
	cout << "After a1 = a3 -> a1.model=" << a1.getModel() << ", capacity=" << a1.getCapacity() << '\n';
	cout << "a2 == a3? " << (a2 == a3 ? "yes" : "no") << '\n';
	cout << "a1 < a3? " << (a1 < a3 ? "yes" : "no") << '\n';
	Avion aSum = a2 + a3;
	cout << "a2 + a3 -> id=" << aSum.getId() << ", model=" << aSum.getModel() << ", capacity=" << aSum.getCapacity() << '\n';

	// Echipaj operators: =, +=, --, ==
	e1 = e3;
	cout << "After e1 = e3 -> lider=" << e1.getLider() << ", membri=" << e1.getMembri() << '\n';
	e2 += 3;
	cout << "After e2 += 3 -> membri=" << e2.getMembri() << '\n';
	--e3;
	cout << "After --e3 -> membri=" << e3.getMembri() << '\n';
	cout << "e2 == e3? " << (e2 == e3 ? "yes" : "no") << '\n';

	// Cursa operators: =, +, <, ==
	c1 = c3;
	cout << "After c1 = c3 -> ruta=" << c1.getRuta() << ", durata=" << c1.getDurata() << '\n';
	Cursa cSum = c2 + c3;
	cout << "c2 + c3 -> ruta=" << cSum.getRuta() << ", durata=" << cSum.getDurata() << ", comercial=" << (cSum.isComercial()?"yes":"no") << '\n';
	cout << "c1 < c3? " << (c1 < c3 ? "yes" : "no") << '\n';
	cout << "c2 == c3? " << (c2 == c3 ? "yes" : "no") << '\n';

	cout << "Faza 3 completed." << endl;

	// Faza 5: clasa `Rezervare` (has-a) este testată aici.
	// Verificăm constructorii, copy ctor, operatorii și accesul la membri.
	cout << "\n--- Faza 5: Rezervare (has-a) tests ---" << endl;
	// create rezervari using different constructors
	Rezervare r1; // default
	Rezervare r2(101, "Alice", c2);
	Rezervare r3(102, "Bob", c3, a3);
	Rezervare r3copy = r3; // copy ctor

	cout << "r1: id=" << r1.getRezId() << ", passenger=" << r1.getPassenger() << '\n';
	cout << "r2: id=" << r2.getRezId() << ", passenger=" << r2.getPassenger() << ", cursa.ruta=" << r2.getCursa().getRuta() << '\n';
	if (r3.getAvion()) cout << "r3 has avion model=" << r3.getAvion()->getModel() << '\n';
	cout << "r3copy passenger=" << r3copy.getPassenger() << '\n';

	// operator= and operator== and operator+
	r1 = r2;
	cout << "After r1 = r2 -> r1.passenger=" << r1.getPassenger() << '\n';
	cout << "r1 == r2? " << (r1 == r2 ? "yes" : "no") << '\n';
	Rezervare rSum = r2 + r3;
	cout << "r2 + r3 -> passenger=" << rSum.getPassenger() << ", ruta=" << rSum.getCursa().getRuta() << '\n';

	cout << "Faza 5 completed." << endl;

	// Faza 7: teste pentru moștenire (is-a). Demonstrăm upcasting și
	// ștergerea polimorfică folosind destructoare virtuale.
	cout << "\n--- Faza 7: derived classes and upcasting ---" << endl;

	AvionCargo ac1(10, "CargoMaster", 220, 700.0, 5000.0, true);
	AvionCargo ac2(11, "HeavyLift", 300, 680.0, 8000.0, false);
	cout << "ac1 cargo capacity=" << ac1.getCargoCapacity() << ", hasRamp=" << (ac1.getHasRamp()?"yes":"no") << '\n';
	Avion* upAv = &ac1; // upcasting
	cout << "Upcast Avion* model=" << upAv->getModel() << '\n';
	Avion* dynAv = new AvionCargo(12, "DynCargo", 200, 650.0, 4000.0, true);
	cout << "Dyn upcast model=" << dynAv->getModel() << '\n';
	delete dynAv; // virtual destructor ensures derived destructor runs

	CursaCharter ch1(20, "Local - Remote", 1.0, true, "OrgX", 120);
	cout << "CursaCharter organizer=" << ch1.getOrganizer() << ", maxP=" << ch1.getMaxPassengers() << '\n';
	Cursa* upC = &ch1; // upcasting
	cout << "Upcast Cursa* ruta=" << upC->getRuta() << '\n';
	Cursa* dynC = new CursaCharter(21, "Island - City", 2.5, false, "TravelCo", 80);
	cout << "Dyn Cursa ruta=" << dynC->getRuta() << '\n';
	delete dynC;


	// Faza 4: lucrăm cu colecții (vectori) de obiecte și o matrice de `Cursa`.
	// Citirea este interactivă; dacă rulăm non-interactiv, această secțiune este sărită.
	cout << "\n--- Faza 4: vectors and matrix of objects ---" << endl;

	if (isatty(fileno(stdin))) {
		int n;
		// Avion vector
		cout << "Enter number of Avion objects to read: ";
		cin >> n; cin.ignore();
		vector<Avion> vAvioane;
		for (int i = 0; i < n; ++i) {
			int id, cap; double speed; string model;
			cout << "Avion " << i+1 << " (id model capacity maxSpeed): ";
			cin >> id; cin.ignore();
			getline(cin, model);
			// if model read is empty (because user typed everything on single line), handle
			if (model.empty()) getline(cin, model);
			cout << "capacity: "; cin >> cap;
			cout << "maxSpeed: "; cin >> speed; cin.ignore();
			vAvioane.emplace_back(id, model, cap, speed);
		}

		// Echipaj vector
		cout << "Enter number of Echipaj objects to read: ";
		cin >> n; cin.ignore();
		vector<Echipaj> vEchipaje;
		for (int i = 0; i < n; ++i) {
			int cid, membri; string lider; int intlInt;
			bool intl;
			cout << "Echipaj " << i+1 << " (cid lider membri international(1/0)): ";
			cin >> cid; cin.ignore();
			getline(cin, lider);
			cout << "membri: "; cin >> membri;
			cout << "international (1/0): "; cin >> intlInt; intl = (intlInt!=0); cin.ignore();
			vEchipaje.emplace_back(cid, lider, membri, intl);
		}

		// Cursa vector
		cout << "Enter number of Cursa objects to read: ";
		cin >> n; cin.ignore();
		vector<Cursa> vCurse;
		for (int i = 0; i < n; ++i) {
			int fid; string ruta; double durata; int comInt; bool com;
			cout << "Cursa " << i+1 << " (fid ruta durata comercial(1/0)): ";
			cin >> fid; cin.ignore();
			getline(cin, ruta);
			cout << "durata: "; cin >> durata;
			cout << "comercial (1/0): "; cin >> comInt; com = (comInt!=0); cin.ignore();
			vCurse.emplace_back(fid, ruta, durata, com);
		}

		// Display vectors
		cout << "\nAvioane vector contents:\n";
		for (size_t i=0;i<vAvioane.size();++i) {
			cout << i << ": id=" << vAvioane[i].getId() << ", model=" << vAvioane[i].getModel() << ", capacity=" << vAvioane[i].getCapacity() << '\n';
		}

		cout << "\nEchipaje vector contents:\n";
		for (size_t i=0;i<vEchipaje.size();++i) {
			cout << i << ": cid=" << vEchipaje[i].getCid() << ", lider=" << vEchipaje[i].getLider() << ", membri=" << vEchipaje[i].getMembri() << '\n';
		}

		cout << "\nCurse vector contents:\n";
		for (size_t i=0;i<vCurse.size();++i) {
			cout << i << ": fid=" << vCurse[i].getFid() << ", ruta=" << vCurse[i].getRuta() << ", durata=" << vCurse[i].getDurata() << '\n';
		}

		// Matrix of Cursa
		int rows, cols;
		cout << "\nCreate matrix of Cursa - enter rows and cols: ";
		cin >> rows >> cols; cin.ignore();
		vector<vector<Cursa>> mat(rows, vector<Cursa>(cols));
		for (int r=0;r<rows;++r) {
			for (int c=0;c<cols;++c) {
				int fid; string ruta; double durata; int comInt; bool com;
				cout << "Cursa ["<<r<<","<<c<<"] (fid ruta durata comercial(1/0)): ";
				cin >> fid; cin.ignore();
				getline(cin, ruta);
				cout << "durata: "; cin >> durata;
				cout << "comercial (1/0): "; cin >> comInt; com = (comInt!=0); cin.ignore();
				mat[r][c] = Cursa(fid, ruta, durata, com);
			}
		}

		cout << "\nMatrix contents:\n";
		for (int r=0;r<rows;++r) {
			for (int c=0;c<cols;++c) {
				cout << "["<<r<<","<<c<<"] fid="<<mat[r][c].getFid()<<", ruta="<<mat[r][c].getRuta()<<", durata="<<mat[r][c].getDurata()<<"\n";
			}
		}

	} else {
		cout << "Skipping interactive Phase 4 (stdin is not a TTY)." << endl;
	}

	cout << "Faza 4 completed." << endl;

	// Faza 6: testăm funcțiile de scriere/citire în fișiere text și binare
	// pentru clasele implementate (Avion, Cursa, Rezervare, etc.).
	cout << "\n--- Faza 6: file I/O tests (text & binary) ---" << endl;

	// Avion text
	{
		ofstream out("avion.txt");
		a3.writeText(out);
	}
	Avion aFromText;
	{
		ifstream in("avion.txt");
		aFromText = Avion::readText(in);
	}
	cout << "Read Avion from text: id=" << aFromText.getId() << ", model=" << aFromText.getModel() << "\n";

	// Avion binary
	{
		ofstream out("avion.bin", ios::binary);
		a3.writeBinary(out);
	}
	Avion aFromBin;
	{
		ifstream in("avion.bin", ios::binary);
		aFromBin = Avion::readBinary(in);
	}
	cout << "Read Avion from binary: id=" << aFromBin.getId() << ", model=" << aFromBin.getModel() << "\n";

	// Cursa text & binary
	{
		ofstream out("cursa.txt");
		c3.writeText(out);
	}
	Cursa cFromText;
	{
		ifstream in("cursa.txt");
		cFromText = Cursa::readText(in);
	}
	cout << "Read Cursa from text: fid=" << cFromText.getFid() << ", ruta=" << cFromText.getRuta() << "\n";

	{
		ofstream out("cursa.bin", ios::binary);
		c3.writeBinary(out);
	}
	Cursa cFromBin;
	{
		ifstream in("cursa.bin", ios::binary);
		cFromBin = Cursa::readBinary(in);
	}
	cout << "Read Cursa from binary: fid=" << cFromBin.getFid() << ", ruta=" << cFromBin.getRuta() << "\n";

	// Rezervare text & binary
	{
		Rezervare rfile(200, "Charlie", c3, a3);
		ofstream out("rez.txt"); rfile.writeText(out);
	}
	Rezervare rFromText;
	{
		ifstream in("rez.txt");
		rFromText = Rezervare::readText(in);
	}
	cout << "Read Rezervare from text: id=" << rFromText.getRezId() << ", passenger=" << rFromText.getPassenger() << "\n";

	{
		Rezervare rfile(201, "Delta", c2, a2);
		ofstream out("rez.bin", ios::binary); rfile.writeBinary(out);
	}
	Rezervare rFromBin;
	{
		ifstream in("rez.bin", ios::binary);
		rFromBin = Rezervare::readBinary(in);
	}
	cout << "Read Rezervare from binary: id=" << rFromBin.getRezId() << ", passenger=" << rFromBin.getPassenger() << "\n";

	cout << "All phases completed." << endl;
	return 0;
}

