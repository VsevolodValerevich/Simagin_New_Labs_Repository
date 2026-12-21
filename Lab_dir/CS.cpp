#include "CS.h"

#include <iostream>
#include <string>
#include "utils.h"

using namespace std;

CS::CS() : id(0), name("Unknown"), totalWS(0), workingWS(0), stationClass("Unknown") {}

void CS::readConsole() {

	cin.ignore(10000, '\n');

	cout << "Введите название Компрессорной станции: ";
	getline(cin, name);

	cout << "Введите число цехов: ";
	totalWS = GetCorrectNumber(1);

	cout << "Введите число работающих цехов: ";
	workingWS = GetCorrectNumber(0, totalWS);

	cin.ignore(10000, '\n');
	cout << "Введите класс станции: ";
	getline(cin, stationClass);
}

void CS::printConsole() const {
	cout << "Информация о Компрессорной станции\n";
	cout << "Название: " << name << " ID: " << id << "\n";
	cout << "Общее количество цехов: " << totalWS << "\n";
	cout << "Число работающих цехов: " << workingWS << "\n";
	cout << "Класс станции: " << stationClass << "\n";
}

bool CS::startWS() {
	if (workingWS < totalWS) {
		workingWS++;
		return true;
	}
	else {
		return false;
	}
	
}

bool CS::stopWS() {
	if (workingWS > 0) {
		workingWS--;
		return true;
	}
	else {
		return false;
	}
}

void CS::save(ostream& out) const {
	out << id << "\n";
	out << name << "\n";
	out << totalWS << " " << workingWS << "\n";
	out << stationClass << "\n";
}

void CS::load(istream& in) {
	in >> id;
	in.ignore(10000, '\n');

	std::getline(in, name);

	in >> totalWS >> workingWS;
	in.ignore(10000, '\n'); 

	std::getline(in, stationClass);
}

string CS::getName() const {
	return name;

}

int CS::getTotalWS() const {
	return totalWS;
}

int CS::getWorkingWS() const {
	return workingWS;
}

string CS::getStationClass() const {
	return stationClass;
}

double CS::getIdlePercentage() const {
	if (totalWS == 0) return 0.0; 
	return (static_cast<double>(totalWS) - workingWS) * 100.0 / totalWS;
}

int CS::getId() const {
	return id;
}

void CS::setId(int newId) {
	id = newId;
}