#include <iostream>
#include "collection.h"
#include "database.h"
#include <variant>
#include "operation.h"

using namespace std;

void insideLoop(Database *db)
{
    while(1)
    {
        cout << "Введите команду, ";
        cout << "поддерживаемые команды: find, find_one, find_many, insert, update, update_one, update_many, delete, delete_one, delete_many\n";
        string command;
        cin >> command;
        if(command == "find")
        {
            cout << "Введите условие: ";
            string condition;
            cin.ignore(256, '\n');
            getline(cin, condition);
            cout << "Введите проекцию: ";
            string projection;
            getline(cin, projection);
            cout << "Введите количество поиска: ";
            int count;
            cin >> count;
            try
            {
                if(!db->find(condition, projection, count))
                {
                    cout << "Не найдено\n";
                }
            } catch(const std::runtime_error &e)
            {
                cout << "Ошибка: " + string(e.what()) + "\n";
            }
        }
        else if(command == "find_one")
        {
            cout << "Введите условие: ";
            string condition;
            cin.ignore(256, '\n');
            getline(cin, condition);
            cout << "Введите проекцию: ";
            string projection;
            getline(cin, projection);
            try
            {
                if(!db->find_one(condition, projection))
                {
                    cout << "Не найдено\n";
                }
            } catch(const std::runtime_error &e)
            {
                cout << "Ошибка: " + string(e.what()) + "\n";
            }
        }
        else if(command == "find_many")
        {
            cout << "Введите условие: ";
            string condition;
            cin.ignore(256, '\n');
            getline(cin, condition);
            cout << "Введите проекцию: ";
            string projection;
            getline(cin, projection);
            try
            {
                if(!db->find_many(condition, projection))
                {
                    cout << "Не найдено\n";
                }
            } catch(const std::runtime_error &e)
            {
                cout << "Ошибка: " + string(e.what()) + "\n";
            }
        }
        else if(command == "update")
        {
            cout << "Введите условие: ";
            string condition;
            cin.ignore(256, '\n');
            getline(cin, condition);
            cout << "Введите запрос: ";
            string request;
            getline(cin, request);
            cout << "Введите количество обновлений: ";
            int count;
            cin >> count;
            try
            {
                if(db->update(condition, request, count))
                {
                    cout << "Успешно\n";
                }
                else
                {
                    cout << "Не успешно\n";
                }
            } catch(const std::runtime_error &e)
            {
                cout << "Ошибка: " + string(e.what()) + "\n";
            }
        }
        else if(command == "update_one")
        {
            cout << "Введите условие: ";
            string condition;
            cin.ignore(256, '\n');
            getline(cin, condition);
            cout << "Введите запрос: ";
            string request;
            getline(cin, request);
            try
            {
                if(db->update_one(condition, request))
                {
                    cout << "Успешно\n";
                }
                else
                {
                    cout << "Не успешно\n";
                }
            } catch(const std::runtime_error &e)
            {
                cout << "Ошибка: " + string(e.what()) + "\n";
            }
        }
        else if(command == "update_many")
        {
            cout << "Введите условие: ";
            string condition;
            cin.ignore(256, '\n');
            getline(cin, condition);
            cout << "Введите запрос: ";
            string request;
            getline(cin, request);
            try
            {
                if(db->update_many(condition, request))
                {
                    cout << "Успешно\n";
                }
                else
                {
                    cout << "Не успешно\n";
                }
            } catch(const std::runtime_error &e)
            {
                cout << "Ошибка: " + string(e.what()) + "\n";
            }
        }
        else if(command == "insert")
        {
            cout << "Введите коллекцию (коллекции): ";
            string collections;
            cin.ignore(256, '\n');
            getline(cin, collections);
            try
            {
                if(db->insert(collections))
                {
                    cout << "Успешно\n";
                }
                else
                {
                    cout << "Не успешно\n";
                }
            } catch(const std::runtime_error &e)
            {
                cout << "Ошибка: " + string(e.what()) + "\n";
            }
        }
        else if(command == "delete")
        {
            cout << "Введите условие: ";
            string condition;
            cin.ignore(256, '\n');
            getline(cin, condition);
            cout << "Введите количество удалений: ";
            int count;
            cin >> count;
            try
            {
                if(db->remove(condition, count))
                {
                    cout << "Успешно\n";
                }
                else
                {
                    cout << "Не успешно\n";
                }
            } catch(const std::runtime_error &e)
            {
                cout << "Ошибка: " + string(e.what()) + "\n";
            }
        }
        else if(command == "delete_one")
        {
            cout << "Введите условие: ";
            string condition;
            cin.ignore(256, '\n');
            getline(cin, condition);
            try
            {
                if(db->remove_one(condition))
                {
                    cout << "Успешно\n";
                }
                else
                {
                    cout << "Не успешно\n";
                }
            } catch(const std::runtime_error &e)
            {
                cout << "Ошибка: " + string(e.what()) + "\n";
            }
        }
        else if(command == "delete_many")
        {
            cout << "Введите условие: ";
            string condition;
            cin.ignore(256, '\n');
            getline(cin, condition);
            try
            {
                db->remove_many(condition);
            } catch(const std::runtime_error &e)
            {
                cout << "Ошибка: " + string(e.what()) + "\n";
            }
        }
        else if(command == "exit")
        {
            break;
        }
        else
        {
            cout << "неизвестная команда\n";
        }
    }
}

int main()
{
    while(1)
    {
        cout << "Введите команду\n";
        cout << "1 - загрузить из файла или директории\n";
        cout << "2 - создать новую\n";
        cout << "3 - выход\n";
        int command;
        cin >> command;
        switch (command)
        {
        case 1:
        {
            cout << "Введите файл или директорию: ";
            string file;
            cin.ignore(256, '\n');
            getline(cin, file);
            Database *db;
            try
            {
                db = new Database(file);
            } catch(const std::runtime_error &e)
            {
                cout << "Не удалось открыть: " + string(e.what());
                break;
            }

            insideLoop(db);
            delete db;
            break;
        }
        case 2:
        {
            cout << "Введите название: ";
            string name;
            cin >> name;
            cout << "Введите размер коллекции в файле: ";
            size_t tuples_limit;
            cin >> tuples_limit;
            cout << "Введите директорию базы данных: ";
            std::string path;
            cin.ignore(256, '\n');
            getline(cin, path);
            Database *db = new Database(name, tuples_limit, path);

            insideLoop(db);
            delete db;
            break;
        }
        case 3:
        {
            return 0;
            break;
        }
        default:
            cout << "неизвестная команда\n"; 
            break;
        }
    }

    return 0;
}