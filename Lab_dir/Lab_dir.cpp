// Lab_dir.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
#include <unordered_map>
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
    cout << "8. Поиск труб\n";
    cout << "9. Поиск КС\n";
    cout << "10. Пакетное редактирование труб\n";
    cout << "11. Пакетное редактирование КС\n";
    cout << "12. Соединение КС трубой\n";
    cout << "13. Топологическая сортировка\n";
    cout << "0. Выход\n";
    cout << "Выбор: ";
}

void logAction(const string& action) {
    ofstream log("log.txt", ios::app);
    if (log.is_open()) {
        log << action << endl;
        log.close();
    }
}

Pipe& SelectPipe(unordered_map<int, Pipe>& pipes) {
    cout << "Введите ИН трубы: ";
    int id = GetCorrectNumber(1);

    auto it = pipes.find(id);
    if (it != pipes.end()) {
        return it->second;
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

CS& SelectCs(unordered_map<int, CS>& stations) {
    cout << "Введите ИН КС: ";
    int id = GetCorrectNumber(1);

    auto it = stations.find(id);
    if (it != stations.end()) {
        return it->second;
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

vector<int> FindPipes(const unordered_map<int, Pipe>& pipes) {
    vector<int> foundIds;
    cout << "\n1. Поиск по названию\n2. Поиск по статусу ремонта\nВыбор: ";
    int type = GetCorrectNumber(1, 2);

    if (type == 1) {
        string name;
        cout << "Введите название: ";
        cin.ignore(10000, '\n'); 
        getline(cin, name);
        for (auto& [id, p] : pipes) {
            if (p.getName() == name) foundIds.push_back(id);
        }
    }
    else {
        cout << "1 - в ремонте, 0 - работает: ";
        int status = GetCorrectNumber(0, 1);
        for (auto& [id, p] : pipes) {
            if (p.getRepstat() == (status == 1)) foundIds.push_back(id);
        }
    }
    return foundIds;
}

vector<int> FindCS(const unordered_map<int, CS>& stations) {
    vector<int> foundIds;
    cout << "\n1. Поиск по названию\n2. Поиск по проценту незадействованных цехов\nВыбор: ";
    int type = GetCorrectNumber(1, 2);

    if (type == 1) {
        string name;
        cout << "Введите название: ";
        cin.ignore(10000, '\n');
        getline(cin, name);
        for (auto& [id, s] : stations) {
            if (s.getName() == name) foundIds.push_back(id);
        }
    }
    else {
        cout << "Введите минимальный процент незадействованных цехов: ";
        double minPercent = GetCorrectNumber(0.0, 100.0); 
        for (auto& [id, s] : stations) {
            if (s.getIdlePercentage() >= minPercent) foundIds.push_back(id);
        }
    }
    return foundIds;
}

void BatchEditPipes(unordered_map<int, Pipe>& pipes) {
    vector<int> found = FindPipes(pipes);

    if (found.empty()) {
        cout << "Ничего не найдено.\n";
        return;
    }

    cout << "\nНайдено труб: " << found.size() << "\n";
    cout << "ID найденных труб: ";
    for (int id : found) cout << id << " ";
    cout << "\n";

    cout << "\nПрименить действие:\n";
    cout << "1 - ко ВСЕМ найденным\n";
    cout << "2 - выбрать конкретные ID из найденных\n";
    int scope = GetCorrectNumber(1, 2);

    vector<int> targetIds;

    if (scope == 1) {
        targetIds = found;
    }
    else {
        cout << "Введите ID из списка выше (0 - закончить ввод):\n";
        while (true) {
            int id = GetCorrectNumber(0);
            if (id == 0) break;

            bool inFound = false;
            for (int f : found) {
                if (f == id) { inFound = true; break; }
            }

            if (!inFound) {
                cout << "ID " << id << " не входит в список найденных! Попробуйте снова: ";
            }
            else if (pipes.count(id) == 0) {
                cout << "Трубы с ID " << id << " не существует!\n";
            }
            else {
                targetIds.push_back(id);
                cout << "ID " << id << " добавлен. Введите следующий (0 - конец): ";
            }
        }
    }

    if (targetIds.empty()) {
        cout << "Ничего не выбрано для редактирования.\n";
        return;
    }

    cout << "\nЧто сделать с выбранными (" << targetIds.size() << " шт.)?\n";
    cout << "1. Отправить в ремонт\n";
    cout << "2. Вывести из ремонта\n";
    cout << "3. Удалить\n";
    int action = GetCorrectNumber(1, 3);

    if (action == 1 || action == 2) {
        bool repStatus = (action == 1);
        for (int id : targetIds) {
            pipes.at(id).changeRep(repStatus);
        }
        cout << "Статус изменен у " << targetIds.size() << " труб.\n";
        logAction("Пакетное изменение статуса труб. Кол-во: " + to_string(targetIds.size()));
    }
    else if (action == 3) {
        for (int id : targetIds) {
            pipes.erase(id);
        }
        cout << "Удалено труб: " << targetIds.size() << "\n";
        logAction("Пакетное удаление труб. Кол-во: " + to_string(targetIds.size()));
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    unordered_map<int, Pipe> pipes;
    unordered_map<int, CS> stations;

    int nextPipeId = 1;
    int nextCsId = 1;

    int choice;
    logAction("--- Запуск программы ---");
    while (true) {

        printMenu();
        choice = GetCorrectNumber(0, 13);

        switch (choice) {
        case 1: {
            Pipe newPipe;
            newPipe.setId(nextPipeId);
            newPipe.readConsole();
            pipes[nextPipeId] = newPipe;
            cout << "\nДобавлена труба, ID: " << nextPipeId << "\n";
            logAction("Добавлена труба, ID: " + to_string(nextPipeId));
            nextPipeId++;
            break;
        }
        case 2: {
            CS newCS;
            newCS.setId(nextCsId);
            newCS.readConsole();
            stations[nextCsId] = newCS;
            cout << "\nДобавлена КС, ID: " << nextCsId << "\n";
            logAction("Добавлена КС, ID: " + to_string(nextCsId));
            nextCsId++;
            break;
        }
        case 3: {
            if (pipes.empty() && stations.empty()) {
                cout << "\nНет созданных объектов.\n";
                break;
            }

            cout << "\n--- ТРУБЫ ---\n";
            if (pipes.empty()) cout << "Труб нет.\n";
            for (auto& [id, p] : pipes) {
                p.printConsole(); 
            }

            cout << "\n--- КС ---\n";
            if (stations.empty()) cout << "КС нет.\n";
            for (auto& [id, s] : stations) {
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

            for (auto& [id, p] : pipes) p.save(out);
            for (auto& [id, s] : stations) s.save(out);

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
                pipes[p.getId()] = p;

                if (p.getId() >= nextPipeId) {
                    nextPipeId = p.getId() + 1;
                }
            }

            for (int i = 0; i < stationsCount; ++i) {
                CS s;
                s.load(in);
                stations[s.getId()] = s;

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
                    pipes.at(id).printConsole();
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
                    stations.at(id).printConsole();
                }
            }
            break;
        }

        case 10: {
            if (pipes.empty()) { cout << "Нет труб!\n"; break; }
            BatchEditPipes(pipes);
            break;
        }
        case 11: {
            if (stations.empty()) {
                cout << "Нет созданных КС!\n";
                break;
            }

            vector<int> found = FindCS(stations);
            if (found.empty()) {
                cout << "Ничего не найдено.\n";
                break;
            }

            cout << "\nНайдено КС: " << found.size() << "\n";
            cout << "ID найденных КС: ";
            for (int id : found) {
                cout << id << " ";
            }
            cout << "\n";

            cout << "\nПрименить действие:\n";
            cout << "1 - ко ВСЕМ найденным\n";
            cout << "2 - выбрать конкретные ID из найденных\n";
            int scope = GetCorrectNumber(1, 2);

            vector<int> targetIds;

            if (scope == 1) {
                targetIds = found;
            }
            else {
                cout << "Введите ID из списка выше (0 - закончить ввод):\n";
                while (true) {
                    int id = GetCorrectNumber(0);
                    if (id == 0) {
                        break;
                    }

                    bool inFound = false;
                    for (int f : found) {
                        if (f == id) {
                            inFound = true;
                            break;
                        }
                    }

                    if (!inFound) {
                        cout << "ID " << id << " не входит в список найденных! Повторите: ";
                    }
                    else if (stations.count(id) == 0) {
                        cout << "КС с ID " << id << " не существует!\n";
                    }
                    else {
                        targetIds.push_back(id);
                        cout << "ID " << id << " добавлен. Следующий (0 - конец): ";
                    }
                }
            }

            if (targetIds.empty()) {
                cout << "Ничего не выбрано.\n";
                break;
            }

            cout << "\nЧто сделать с выбранными КС (" << targetIds.size() << " шт.)?\n";
            cout << "1 - запустить цех\n";
            cout << "2 - остановить цех\n";
            cout << "3 - удалить\n";
            int action = GetCorrectNumber(1, 3);

            if (action == 1) {
                int successCount = 0;
                for (int id : targetIds) {
                    if (stations.at(id).startWS()) {
                        ++successCount;
                    }
                }
                cout << "Цех запущен у " << successCount << " из " << targetIds.size() << " КС.\n";
                logAction("Пакетный запуск цехов КС. Выбрано: " + to_string(targetIds.size()));
            }
            else if (action == 2) {
                int successCount = 0;
                for (int id : targetIds) {
                    if (stations.at(id).stopWS()) {
                        ++successCount;
                    }
                }
                cout << "Цех остановлен у " << successCount << " из " << targetIds.size() << " КС.\n";
                logAction("Пакетная остановка цехов КС. Выбрано: " + to_string(targetIds.size()));
            }
            else if (action == 3) {
                for (int id : targetIds) {
                    stations.erase(id);
                }
                cout << "Удалено КС: " << targetIds.size() << "\n";
                logAction("Пакетное удаление КС. Кол-во: " + to_string(targetIds.size()));
            }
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
