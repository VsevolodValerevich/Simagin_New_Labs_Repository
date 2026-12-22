#pragma once

#include <iostream>
#include <string>


class Pipe
{
private:
	int id;
	std::string name;
	double length;
	double diameter;
	bool repairstat;

	bool connected;
	int fromCsId;
	int toCsId;
public:
	Pipe();

	void readConsole();
	void printConsole() const;

	void changeRep(bool status);

	void save(std::ostream& out) const;
	void load(std::istream& in);

	std::string getName() const;
	double getLength() const;
	double getDiameter() const;
	bool getRepstat() const;

	int getId() const;
	void setId(int newId);

	int getFromCsId() const;
	int getToCsId() const;
	
	void connect(int fromId, int toId);
	void disconnect();

	bool getConnected() const;
};


