// Lab_dir.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
#include <vector>
#include "Pipe.h"
#include "CS.h"

using namespace std;

void logAction(const string& action) {
    ofstream log("log.txt", ios::app);
    if (log.is_open()) {
        log << action << "/n";
        log.close();
    }
}



int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    vector<Pipe> pipes;
    vector<CS> stations;

    int nextPipeId = 1;
    int nextCsId = 1;

    int choice;
    logAction("--- Запуск программы ---");
    while (true) {
        cout << "\nЛабораторная работа № 1 Симагин В.В. АА-25-07\n";
        cout << "1. Добавить Трубу\n";
        cout << "2. Добавить КС\n";
        cout << "3. Просмотр всех объектов\n";
        cout << "4. Редактировать трубу\n";
        cout << "5. Редактировать КС\n";
        cout << "6. Сохранить\n";
        cout << "7. Загрузить\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";

        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nОшибка! Введите число: ";
        }

        switch (choice) {
        case 1: {
            Pipe newPipe;
            newPipe.setId(nextPipeId);
            nextPipeId++;
            newPipe.readConsole();
            pipes.push_back(newPipe);
            cout << "\nДобавлена труба, ID: " << newPipe.getId() << "\n";
            logAction("Добавлена труба, ID: " + to_string(newPipe.getId()));
            break;
        }
        case 2: {
            CS newCS;
            newCS.setId(nextCsId);
            nextCsId++;
            newCS.readConsole();
            stations.push_back(newCS);
            cout << "\nДобавлена КС, ID: " << newCS.getId() << "\n";
            logAction("Добавлена КС, ID: " + to_string(newCS.getId()));
            break;
        }
        case 3: {
            if (pipes.empty() && stations.empty()) {
                cout << "\nНет созданных объектов.\n";
                break;
            }

            cout << "\n--- ТРУБЫ ---\n";
            if (pipes.empty()) cout << "Труб нет.\n";
            for (auto& p : pipes) {
                p.printConsole(); 
            }

            cout << "\n--- КС ---\n";
            if (stations.empty()) cout << "КС нет.\n";
            for (auto& s : stations) {
                s.printConsole(); 
            }
            break;
        }
        case 4: {
            if (pipes.empty()) {
                cout << "Нет созданных труб, создайте!\n";
                break;
            }

            int searchId;
            cout << "Введите ИН трубы для редактирования: ";
            cin >> searchId;

            bool found = false;

            for (auto& p : pipes) {
                if (p.getId() == searchId) {
                    found = true;
                    int locChoice;
                    cout << "\nТруба найдена, что с ней делать?\n 1 - отправить в ремонт, 0 - вывести из ремонта: ";

                    while (!(cin >> locChoice) || (locChoice != 0 && locChoice != 1)) {
                        cin.clear();
                        cin.ignore(1000, "\n");
                        cout << "Неправильные входные данные, введите правильные";
                    }
                    p.changeRep(locChoice == 1);
                    cout << "Статус трубы (ИН: " << p.getId() << ") изменен\n";
                    logAction("Изменен статус трубы ID: " + to_string(p.getId()));
                    break;
                }
            }
            if (!found) {
                cout << "Ошибка: Труба с ID " << searchId << " не найдена!\n";
            }
            break;

        }

        case 5: {
            if (stations.empty()) {
                cout << "Нет созданных КС, создайте!\n";
                break;
            }

            int searchId;
            cout << "Введите ИН КС для редактирования: ";
            cin >> searchId;

            bool found = false;

            for (auto& s : stations) {
                if (s.getId() == searchId) {
                    found == true;
                    int locChoice;
                    cout << "\nКС найдена, что с ней делать?\n 1 - запустить цех, 2 - остановить цех: ";

                    while (!(cin >> locChoice) || (locChoice != 1 && locChoice != 2)) {
                        cin.clear();
                        cin.ignore(10000; "\n");
                        cout << "Неправильные входные данные, введите правильные";
                    }
                    switch (locChoice) {
                    case 1: {
                        if (s.startWS()) {
                            cout << "Цех запущен\n";
                        }break;
                        else {
                            cout << "Ошибка: Все цеха уже работают\n";
                        }break;
                    }
                    case 2: {
                        if (s.stopWS()) {
                            cout << "Цех остановлен\n";
                        }break;
                        else {
                            cout << "Ошибка: Все цеха уже остановлены\n";
                        }break;
                    }
                    }
                    cout << "Статус КС (ИН: " << s.getId() << ") изменен\n";
                    logAction("Изменено количество работающих цехов КС ID: " + to_string(s.getId()));
                    break;
                }
            }
            if (!found) {
                cout << "Ошибка: КС с ID " << searchId << " не найдена!\n";
            }
            break;
        }
        case 6: {
            string filename;
            cout << "Введите имя файла для сохранения (например, data.txt): ";
            cin >> filename;

            ofstream out(filename); 

            if (!out.is_open()) {
                cout << "Ошибка! Не удалось создать файл.\n";
                break;
            }

            out << pipes.size() << " " << stations.size() << "\n";

            for (auto& p : pipes) {
                p.save(out);
            }

            for (auto& s : stations) {
                s.save(out);
            }

            out.close();
            cout << "Данные успешно сохранены! Труб: " << pipes.size() << ", КС: " << stations.size() << "\n";
            logAction("Сохранение данных в файл: " + filename);
            break;
        }

        case 7: {
            string filename;
            cout << "Введите имя файла для загрузки: ";
            cin >> filename;

            ifstream in(filename);

            if (!in.is_open()) {
                cout << "Ошибка! Файл не найден.\n";
                break;
            }

            pipes.clear();
            stations.clear();

            int pipesCount, stationsCount;
            in >> pipesCount >> stationsCount;

            for (int i = 0; i < pipesCount; ++i) {
                Pipe p;
                p.load(in);
                pipes.push_back(p);

                if (p.getId() >= nextPipeId) {
                    nextPipeId = p.getId() + 1;
                }
            }

            for (int i = 0; i < stationsCount; ++i) {
                CS s;
                s.load(in);
                stations.push_back(s);

                if (s.getId() >= nextCsId) {
                    nextCsId = s.getId() + 1;
                }
            }

            in.close();
            cout << "Данные успешно загружены! Загружено труб: " << pipesCount << ", КС: " << stationsCount << "\n";
            logAction("Загрузка данных из файла: " + filename);
            break;
        }
        case 0: {
            cout << "Выход из программы";
            logAction("--- Выход из программы ---");
            return 0;
        }











        }


    }
}
// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
