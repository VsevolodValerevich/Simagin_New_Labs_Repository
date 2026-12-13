#pragma once

#include <iostream>

int GetCorrectNumber(int main, int max) {
	int x;
	while (!(cin >> x) || x < min || x > max) {
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "Ошибка! Введите число от " << min << " ДО " << max << ": ";

	}
	return x;
}