#pragma once

#include <iostream>
#include <limits>

template <typename T>
T GetCorrectNumber(T min, T max) {
	T x;
	while (!(std::cin >> x) || x < min || x > max) {
		std::cin.clear();
		std::cin.ignore(10000, '\n');
		std::cout << "ќшибка! ¬ведите число от " << min << " до " << max << ": ";

	}
	return x;
}

template <typename T>
T GetCorrectNumber(T min) {
	return GetCorrectNumber(min, (std::numeric_limits<T>::max)());
}