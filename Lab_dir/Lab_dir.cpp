// Lab_dir.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
#include <vector>
#include "Pipe.h"
#include "CS.h"
#include "utils.h"

using namespace std;

void printMenu() {
    cout << "\nЛабораторная работа № 1 Симагин В.В. АА-25-07\n";
    cout << "1. Добавить Трубу\n";
    cout << "2. Добавить КС\n";
    cout << "3. Просмотр всех объектов\n";
    cout << "4. Редактировать трубу\n";
    cout << "5. Редактировать КС\n";
    cout << "6. Сохранить\n";
    cout << "7. Загрузить\n";
    cout << "8. Загрузить\n";
    cout << "9. Загрузить\n";
    cout << "10. Загрузить\n";
    cout << "0. Выход\n";
    cout << "Выбор: ";
}

void logAction(const string& action) {
    ofstream log("log.txt", ios::app);
    if (log.is_open()) {
        log << action << "/n";
        log.close();
    }
}

Pipe& SelectPipe(vector<Pipe>& pipes) {
    cout << "Введите ИН трубы: ";
    int id = GetCorrectNumber(1);

    for (auto& p : pipes) {
        if (p.getId() == id) {
            return p;
        }
    }
    throw runtime_error("Труба с таким ИН не найдена");
}

void EditPipe(Pipe& p) {
    cout << "1 - отправить в ремонт, 0 - вывести из ремонта: ";
    int locChoice = GetCorrectNumber(0, 1);
    p.changeRep(locChoice = 1);
    cout << "Статус трубы изменен!\n";
    logAction("Изменен статус трубы ID: " + to_string(p.getId()));
}

CS& SelectCs(vector<CS>& stations) {
    cout << "Введите ИН КС: ";
    int id = GetCorrectNumber(1);

    for (auto& s : stations) {
        if (s.getId() == id) {
            return s;
        }
    }
    throw runtime_error("КС с таким ИН не найдена");
}

void EditCS(CS& s) {
    cout << "\nРедактирование КС (ID: " << s.getId() << ")\n";
    cout << "1 - запустить цех, 2 - остановить цех\n";
    cout << "Выбор: ";

    int action = GetCorrectNumber(1, 2); 

    if (action == 1) {
        if (s.startWS()) {
            cout << "Цех успешно запущен!\n";
        }
        else {
            cout << "Ошибка: все цеха уже работают!\n";
        }
    }
    else if (action == 2) {
        if (s.stopWS()) {
            cout << "Цех успешно остановлен!\n";
        }
        else {
            cout << "Ошибка: все цеха уже остановлены!\n";
        }
    }
    logAction("Изменено количество рабочих цехов КС ID: " + to_string(s.getId()));
}

vector<int> FindPipes(const vector<Pipe>& pipes) {
    vector<int> foundIds;
    cout << "\n1. Поиск по названию\n2. Поиск по статусу ремонта\nВыбор: ";
    int type = GetCorrectNumber(1, 2);

    if (type == 1) {
        string name;
        cout << "Введите название: ";
        cin.ignore(10000, '\n'); 
        getline(cin, name);
        for (auto& p : pipes) {
            if (p.getName() == name) foundIds.push_back(p.getId());
        }
    }
    else {
        cout << "1 - в ремонте, 0 - работает: ";
        int status = GetCorrectNumber(0, 1);
        for (auto& p : pipes) {
            if (p.getRepstat() == (status == 1)) foundIds.push_back(p.getId());
        }
    }
    return foundIds;
}

vector<int> FindCS(const vector<CS>& stations) {
    vector<int> foundIds;
    cout << "\n1. Поиск по названию\n2. Поиск по проценту незадействованных цехов\nВыбор: ";
    int type = GetCorrectNumber(1, 2);

    if (type == 1) {
        string name;
        cout << "Введите название: ";
        cin.ignore(10000, '\n');
        getline(cin, name);
        for (auto& s : stations) {
            if (s.getName() == name) foundIds.push_back(s.getId());
        }
    }
    else {
        cout << "Введите минимальный процент незадействованных цехов: ";
        double minPercent = GetCorrectNumber(0.0, 100.0); 
        for (auto& s : stations) {
            if (s.getIdlePercentage() >= minPercent) foundIds.push_back(s.getId());
        }
    }
    return foundIds;
}

void BatchEditPipes(vector<Pipe>& pipes) {
    vector<int> found = FindPipes(pipes);

    if (found.empty()) {
        cout << "Ничего не найдено.\n";
        return;
    }

    cout << "\nНайдено труб: " << found.size() << "\n";
    cout << "ID найденных труб: ";
    for (int id : found) cout << id << " ";
    cout << "\n";

    cout << "\nЧто сделать с найденными?\n";
    cout << "1. Отправить ВСЕ в ремонт\n";
    cout << "2. Вывести ВСЕ из ремонта\n";
    cout << "3. УДАЛИТЬ ВСЕ найденные\n";
    cout << "Выбор: ";
    int action = GetCorrectNumber(1, 3);

    if (action == 1 || action == 2) {
        bool repStatus = (action == 1);
        for (int id : found) {
            for (auto& p : pipes) {
                if (p.getId() == id) {
                    p.changeRep(repStatus);
                }
            }
        }
        cout << "Статусы изменены!\n";
        logAction("Пакетное изменение статуса труб");
    }
    else if (action == 3) {
        for (auto it = pipes.begin(); it != pipes.end(); ) {
            bool isFound = false;
            for (int id : found) {
                if (it->getId() == id) { isFound = true; break; }
            }

            if (isFound) {
                it = pipes.erase(it);
            }
            else {
                ++it;
            }
        }
        cout << "Найденные трубы удалены!\n";
        logAction("Пакетное удаление труб");
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    vector<Pipe> pipes;
    vector<CS> stations;

    int nextPipeId = 1;
    int nextCsId = 1;

    int choice;
    logAction("--- Запуск программы ---");
    while (true) {

        printMenu();
        choice = GetCorrectNumber(1, 10);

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
            if (pipes.empty()) { cout << "Нет труб!\n"; break; }
            try {
                EditPipe(SelectPipe(pipes));
            }
            catch (const exception& e) {
                cout << "Ошибка: " << e.what() << "\n";
            }
            break;
        }

        case 5: {
            if (stations.empty()) {
                cout << "Нет созданных КС!\n";
                break;
            }
            try {
                EditCS(SelectCs(stations));
            }
            catch (const exception& e) {
                cout << "Ошибка: " << e.what() << "\n";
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
        case 8: {
            if (pipes.empty()) { cout << "Нет труб!\n"; break; }
            vector<int> found = FindPipes(pipes);

            if (found.empty()) {
                cout << "Ничего не найдено.\n";
            }
            else {
                cout << "Найдено труб: " << found.size() << "\n";
                for (int id : found) {
                    for (auto& p : pipes) {
                        if (p.getId() == id) p.printConsole();
                    }
                }
            }
            break;
        }

        case 9: {
            if (stations.empty()) { cout << "Нет КС!\n"; break; }
            vector<int> found = FindCS(stations);

            if (found.empty()) {
                cout << "Ничего не найдено.\n";
            }
            else {
                cout << "Найдено КС: " << found.size() << "\n";
                for (int id : found) {
                    for (auto& s : stations) {
                        if (s.getId() == id) s.printConsole();
                    }
                }
            }
            break;
        }

        case 10: {
            if (pipes.empty()) { cout << "Нет труб!\n"; break; }
            BatchEditPipes(pipes);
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
