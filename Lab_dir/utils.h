#pragma once

#include <iostream>

int GetCorrectNumber(int min, int max) {
	int x;
	while (!(cin >> x) || x < min || x > max) {
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "Ошибка! Введите число от " << min << " ДО " << max << ": ";

	}
	return x;
}

int GetCorrectNumber(int min) {
	return GetCorrectNumber(min, 999999999);
}