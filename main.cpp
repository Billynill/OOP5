//
// Created by Рустам on 13.11.2025.
//

#include <iostream>
#include <string>
#include "FixedBlockVector.hpp"
#include "Queue.hpp"

struct Person {
    int id;
    std::string name;
    int age;

    Person(int i = 0, std::string n = "", int a = 0) : id(i), name(n), age(a) {}

    friend std::ostream& operator<<(std::ostream& os, const Person& p) {
        return os << "Person{id: " << p.id << ", name: " << p.name << ", age: " << p.age << "}";
    }
};

void demo_int() {
    std::cout << "\n=== Демонстрация работы с int ===\n";

    size_t memory_size;
    std::cout << "Введите размер memory resource (байты): ";
    std::cin >> memory_size;

    FixedBlockVectorResource resource(memory_size);
    Queue<int> queue(&resource);

    int choice;
    do {
        std::cout << "\n1. Добавить число\n";
        std::cout << "2. Удалить число\n";
        std::cout << "3. Показать первое число\n";
        std::cout << "4. Показать все числа\n";
        std::cout << "5. Размер очереди\n";
        std::cout << "0. Выход\n";
        std::cout << "Выберите: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                int value;
                std::cout << "Введите число: ";
                std::cin >> value;
                try {
                    queue.push(value);
                    std::cout << "Добавлено: " << value << "\n";
                } catch (const std::exception& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
                break;
            }
            case 2: {
                try {
                    std::cout << "Удалено: " << queue.front() << "\n";
                    queue.pop();
                } catch (const std::exception& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
                break;
            }
            case 3: {
                try {
                    std::cout << "Первое число: " << queue.front() << "\n";
                } catch (const std::exception& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
                break;
            }
            case 4: {
                if (queue.empty()) {
                    std::cout << "Очередь пуста\n";
                } else {
                    std::cout << "Все числа: ";
                    for (auto it = queue.begin(); it != queue.end(); ++it) {
                        std::cout << *it << " ";
                    }
                    std::cout << "\n";
                }
                break;
            }
            case 5: {
                std::cout << "Размер очереди: " << queue.size() << "\n";
                break;
            }
        }
    } while (choice != 0);
}

void demo_person() {
    std::cout << "\n=== Демонстрация работы с Person ===\n";

    size_t memory_size;
    std::cout << "Введите размер memory resource (байты): ";
    std::cin >> memory_size;

    FixedBlockVectorResource resource(memory_size);
    Queue<Person> queue(&resource);

    int choice;
    do {
        std::cout << "\n1. Добавить Person\n";
        std::cout << "2. Удалить Person\n";
        std::cout << "3. Показать первого Person\n";
        std::cout << "4. Показать всех Person\n";
        std::cout << "5. Размер очереди\n";
        std::cout << "0. Выход\n";
        std::cout << "Выберите: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                int id, age;
                std::string name;
                std::cout << "Введите ID: ";
                std::cin >> id;
                std::cout << "Введите имя: ";
                std::cin >> name;
                std::cout << "Введите возраст: ";
                std::cin >> age;

                try {
                    queue.push(Person(id, name, age));
                    std::cout << "Person добавлен\n";
                } catch (const std::exception& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
                break;
            }
            case 2: {
                try {
                    std::cout << "Удален: " << queue.front() << "\n";
                    queue.pop();
                } catch (const std::exception& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
                break;
            }
            case 3: {
                try {
                    std::cout << "Первый Person: " << queue.front() << "\n";
                } catch (const std::exception& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
                break;
            }
            case 4: {
                if (queue.empty()) {
                    std::cout << "Очередь пуста\n";
                } else {
                    std::cout << "Все Person:\n";
                    for (auto it = queue.begin(); it != queue.end(); ++it) {
                        std::cout << "  " << *it << "\n";
                    }
                }
                break;
            }
            case 5: {
                std::cout << "Размер очереди: " << queue.size() << "\n";
                break;
            }
        }
    } while (choice != 0);
}

int main() {
    std::cout << "ЛАБОРАТОРНАЯ РАБОТА 05: ОЧЕРЕДЬ С FIXED BLOCK MEMORY RESOURCE\n";

    int main_choice;
    do {
        std::cout << "\n=== ГЛАВНОЕ МЕНЮ ===\n";
        std::cout << "1. Демо с int\n";
        std::cout << "2. Демо с Person\n";
        std::cout << "0. Выход\n";
        std::cout << "Выберите: ";
        std::cin >> main_choice;

        switch (main_choice) {
            case 1:
                demo_int();
                break;
            case 2:
                demo_person();
                break;
            case 0:
                std::cout << "Выход...\n";
                break;
            default:
                std::cout << "Неверный выбор!\n";
                break;
        }
    } while (main_choice != 0);

    return 0;
}