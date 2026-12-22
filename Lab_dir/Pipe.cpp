#include "Pipe.h"
#include <iostream>
#include <string>
#include "utils.h"
using namespace std;

Pipe::Pipe() : id(0), name("Unknown"), length(0.0), diameter(0.0), repairstat(false), connected(false), fromCsId(0), toCsId(0) {}

void Pipe::readConsole() {

	cin.ignore(10000, '\n');

	cout << "Введите название трубы (километровую отметку): ";
	getline(cin, name);

	cout << "Введите длину (км): ";
	length = GetCorrectNumber(0.1);

	cout << "Введите диаметр (мм): ";
	diameter = GetCorrectDiameter();

	int repInput;
	cout << "Труба в ремонте? (1 - Да, 0 - Нет): ";
	repInput = GetCorrectNumber(0, 1);
}

void Pipe::printConsole() const {
	cout << "\nИнформация о трубе\n";
	cout << "Название: " << name << "\n";
	cout << "Длина: " << length << " км\n";
	cout << "Диаметр: " << diameter << " мм\n";
	cout << "Состояние: " << (repairstat ? "" : "Не") << "работает\n";
	cout << "Статус соединения: " << (connected ? "Занята\n" : "Свободна\n");
}

void Pipe::changeRep(bool status) {
	repairstat = status;
}

void Pipe::save(ostream& out) const {
	out << id << "\n";
	out << name << "\n";
	out << length << " " << diameter << " " << repairstat << connected << fromCsId << toCsId << "\n";
}

void Pipe::load(istream& in) {
	in >> id;
	in.ignore(10000, '\n');
	std::getline(in, name);
	in >> length >> diameter >> repairstat >> connected >> fromCsId >> toCsId;
	in.ignore(10000, '\n');
}

string Pipe::getName() const {
	return name;
}

double Pipe::getLength() const {
	return length;
}

double Pipe::getDiameter() const {
	return diameter;
}

bool Pipe::getRepstat() const {
	return repairstat;
}

int Pipe::getId() const {
	return id;
}

void Pipe::setId(int newId) {
	id = newId;
}

void Pipe::connect(int from, int to) {
	fromCsId = from;
	toCsId = to;
	connected = true;
}

void Pipe::disconnect() {
	fromCsId = 0;
	toCsId = 0;
	connected = false;
}


int Pipe::getFromCsId() const {
	return fromCsId;
}

int Pipe::getToCsId() const {
	return toCsId;
}

bool Pipe::getConnected() const {
	return connected;
}