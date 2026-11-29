// Lab_dir.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <fstream>
#include <string>
#include "Pipe.h"
#include "CS.h"

using namespace std;

int main()
{
    Pipe pipe;
    CS cs;

    bool PipeCreated = false;
    bool CsCreated = false;

    int choice;
    
    while (true) {
        cout << "Лабораторная работа № 1 Симагин В.В. АА-25-07\n";
        cout << "1. Добавить Трубу\n";
        cout << "2. Добавить КС\n";
        cout << "3. Просмотр всех оббектов\n";
        cout << "4. Редактировать трубу\n";
        cout << "5. Редактировать КС\n";
        cout << "6. Сохранить\n";
        cout << "7. Загрузить\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";

        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ошибка! Введите число: ";
        }

        switch (choice) {
            case 1:
                pipe.readConsole();
                PipeCreated = true;
            case 2:
                cs.readConsole();
                CsCreated = true;
            case 3:
                switch(PipeCreated) {
                    case true:
                        pipe.printConsole();
                    case false:
                        cout << "Нет созданной трубы";
                switch (CsCreated) {
                    case true:
                        cs.printConsole();
                    case false:
                        cout << "Нет созданной КС";

                    case 4: { 
                        if (PipeCreated) { 
                            int locChoice; 
                            cout << "1 - отправить в ремонт, 0 - вывести из ремонта: ";

                            while (!(cin >> locChoice) || (locChoice != 0 && locChoice != 1)) {
                                cin.clear();
                                cin.ignore(10000, '\n');
                                cout << "Ошибка! Введите 1 или 0: ";
                            }

                            pipe.changeRep(locChoice == 1);
                            cout << "Статус трубы изменен!\n";

                        }
                        else {
                            cout << "Нет созданной трубы!\n";
                        }
                        break;
                    }

                    case 5: { 
                        if (CsCreated) {
                            int locChoice;
                            cout << "1 - запустить цех, 0 - остановить цех: ";

                            while (!(cin >> locChoice) || (locChoice != 0 && locChoice != 1)) {
                                cin.clear();
                                cin.ignore(10000, '\n');
                                cout << "Ошибка! Введите 1 или 0: ";
                            }

                            if (locChoice == 1) {
                                if (cs.startWS()) {
                                    cout << "Цех успешно запущен!\n";
                                }
                                else {
                                    cout << "Ошибка: все цеха уже работают!\n";
                                }
                            }
                            else {
                                if (cs.stopWS()) {
                                    cout << "Цех успешно остановлен!\n";
                                }
                                else {
                                    cout << "Ошибка: все цеха уже остановлены!\n";
                                }
                            }

                        }
                        else {
                            cout << "Нет созданной КС!\n";
                        }
                        break;

                    case 6: { 
                        string filename;
                        cout << "Введите имя файла для сохранения (например, data.txt): ";
                        cin >> filename;

                        ofstream out(filename); 

                        if (!out.is_open()) {
                            cout << "Ошибка! Не удалось создать файл.\n";
                            break; 
                        }

                       
                        out << PipeCreated << " " << CsCreated << "\n";

                        
                        if (PipeCreated) pipe.save(out);
                        if (CsCreated) cs.save(out);

                        out.close(); 
                        cout << "Данные успешно сохранены!\n";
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

                        
                        in >> PipeCreated >> CsCreated;

                        
                        if (PipeCreated) pipe.load(in);
                        if (CsCreated) cs.load(in);

                        in.close();
                        cout << "Данные успешно загружены!\n";
                        break;
                    }

                    case 0:
                        cout << "Выход из программы. До свидания!\n";
                        return 0; 
                    }


             








                }


                }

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
