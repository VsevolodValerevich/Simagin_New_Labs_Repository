#pragma once

#include <iostream>
#include <limits>

template <typename T>
T GetCorrectNumber(T min, T max) {
	T x;
	while (!(std::cin >> x) || x < min || x > max) {
		std::cin.clear();
		std::cin.ignore(10000, '\n');
		std::cout << "Ошибка! Введите число от " << min << " до " << max << ": ";

	}
	return x;
}

template <typename T>
T GetCorrectNumber(T min) {
	return GetCorrectNumber(min, (std::numeric_limits<T>::max)());
}

inline double GetCorrectDiameter() {
	std::cout << "Выберите диаметр трубы:\n";
	std::cout << "1 - 500 мм\n2 - 700 мм\n3 - 1000 мм\n4 - 1400 мм\n";
	int choice = GetCorrectNumber(1, 4);

	if (choice == 1) return 500.0;
	if (choice == 2) return 700.0;
	if (choice == 3) return 1000.0;
	return 1400.0;
}