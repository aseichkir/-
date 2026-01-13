/******************************************************************
* О Б Ъ Е К Т Н О - О Р И Е Н Т И Р О В А Н Н О Е ПРОГРАММИРОВАНИЕ*
*-----------------------------------------------------------------*
* Project Type  : QT Console Application                          *
* Project Name  : PRINCIPES_ООП\                                  *
* File Name     : ExOOP_ШАБЛОН.СPP                                *
* Language      : C++ QT ver. 5.12.2 Qt Creator 4.8.2.            *
* Programmer(s) : Чечиков Ю.Б.  &  Секретарев В.Е.                *
* Modified By   : Чечиков Ю.Б.                                    *
* Created       : 26/04/04                                        *
* Last Revision : 20/02/25                                        *
* Comment(s)    : ЗАГОТОВКА ДЛЯ РАБОТЫ В КОНСОЛЬНОМ ОКНЕ          *
*                                                                 *
******************************************************************/

#include <windows.h>
#include <iostream>
#include "Laba_4.h"
#include <cstdlib>  // Для rand()
#include <ctime>    // Для time()


using namespace std;

// Макрос для проверки нажатия клавиш (возвращает 1 если клавиша нажата)
#define KEY_DOWN(vk_code) ((GetAsyncKeyState(vk_code) & 0x8000) ? 1 : 0)

// Глобальный контекст устройства для рисования
HDC hdc;

int main() {
    setlocale(LC_ALL, "Russian");
    srand(static_cast<unsigned int>(time(0)));

    cout << "Максимальная вместимость автобуса: \n";
    cout << "Текущее количество пассажиров: \n";

    // Получаем дескриптор консольного окна для рисования
    HWND hwnd = GetConsoleWindow();
    if (hwnd == NULL) {
        cout << "ОШИБКА: Не удалось найти дескриптор консольного окна!\n";
        return 1;
    }

    // Получаем контекст устройства (DC) для рисования в консольном окне
    hdc = GetWindowDC(hwnd);
    if (hdc == 0) {
        cout << "ОШИБКА: Не удалось получить контекст устройства!\n";
        return 2;
    }

    cout << "Графическая система инициализирована успешно!\n";

    // Настройка параметров для начальной позиции автобуса
    int x0 = 300, y0 = 300, radius = 10;

    // Счетчик для собранных человечков
    int generalHumanCount = 0;

    // Создание массива препятствий
    const int obstacleCount = 3;
    Obstacle* obstacles[obstacleCount];

    // Создание массива человечков
    int headR = 10;
    const int humanCount = 5;
    Human* humans[humanCount];

    // Инициализация массива человечков
    for (int i = 0; i < humanCount; i++)
    {
        humans[i]=new Human(100+i*50, 100+i*50, headR);
    }

    // Инициализация различных типов препятствий
    obstacles[0] = new Wall(500, 300, 100, 100);          // Стена
    obstacles[1] = new Tree(700, 200, 60, 120);           // Дерево
    obstacles[2] = new Transformer(400, 500, 30, 1);      // Трансформер

    // Создание начального автобуса (тип Газель)
    Bus* currentBus = new BusPazik(x0, y0, radius);

    // Отображение всех объектов на экране
    for (int i = 0; i < obstacleCount; i++) {
        obstacles[i]->Show();    // Показать каждое препятствие
    }

    


    currentBus->Show();          // Показать автобус

    cout << "1 - Начать движение автобуса\n";

    // Флаги состояния программы
    bool isBusCrashed = false;   // Автобус разбит?
    bool isMoving = false;       // Автобус движется?

    // Главный игровой цикл
    while (1) {
        // Клавиша 2 - создание нового автобуса Газель (только если текущий разбит)
        if (KEY_DOWN(50) && isBusCrashed) {
            // Удалить старый автобус
            currentBus->Hide();
            delete currentBus;

            // Создать новый автобус Газель
            currentBus = new BusPazik(x0, y0, radius);
            currentBus->Show();

            // Сбросить флаги состояния
            isBusCrashed = false;
            isMoving = false;

            printData(currentBus);

            // Перерисовать все препятствия
            for (int i = 0; i < obstacleCount; i++) {
                obstacles[i]->Show();
            }

            for (int i = 0; i < humanCount; i++) {
                humans[i]->Show();    // Показать каждое препятствие
            }
            Sleep(500);  // Пауза для предотвращения многократного срабатывания
        }

        

        // Клавиша 1 - начать движение автобуса (если он не разбит и не движется)
        if (KEY_DOWN(49) && !isBusCrashed && !isMoving) {
            isMoving = true;
            cout << "Движение начато!\n";
        }

        // Если автобус движется и не разбит - обрабатываем движение
        if (isMoving && !isBusCrashed) {
            // Двигаем автобус с проверкой столкновений
            int collisionIndex = currentBus->DragWithCollision(40, obstacles, obstacleCount, humans, humanCount);

            // Если произошло столкновение
            if (collisionIndex != -1 && collisionIndex<100) {
                // Получаем типы объектов для определения результата столкновения
                int currentType = currentBus->GetBusType();
                int obstacleType = obstacles[collisionIndex]->GetObjectType();

                // Получаем новый тип автобуса согласно матрице переходов
                int newBusType = GetNewBusType(obstacleType, currentType);

                if (newBusType != -1) {
                    // Запоминаем позицию столкновения
                    int crashX = currentBus->GetX();
                    int crashY = currentBus->GetY();

                    // Удаляем старый автобус
                    currentBus->Hide();
                    delete currentBus;

                    // Создаем новый автобус в зависимости от результата столкновения
                    switch (newBusType) {
                    case 0:
                        currentBus = new BusPazik(crashX, crashY, radius);
                        isBusCrashed = false;  // Автобус не разбит
                        isMoving = true;       // Продолжаем движение
                        printData(currentBus);
                        break;
                    case 1:
                        currentBus = new Pazik(crashX, crashY, radius);
                        isBusCrashed = false;
                        isMoving = true;
                        printData(currentBus);
                        break;
                    case 2:
                        currentBus = new BusGazel(crashX, crashY, radius);
                        isBusCrashed = false;  // Автобус не разбит
                        isMoving = true;       // Продолжаем движение
                        printData(currentBus);
                        break;
                    case 3:
                        currentBus = new Gazel(crashX, crashY, radius);
                        isBusCrashed = false;
                        isMoving = true;
                        break;
                    case 4:
                        currentBus = new BusModern(crashX, crashY, radius);
                        isBusCrashed = false;  // Автобус не разбит
                        isMoving = true;       // Продолжаем движение
                        printData(currentBus);
                        break;
                    case 5:
                        currentBus = new Modern(crashX, crashY, radius);
                        isBusCrashed = false;
                        isMoving = true;
                        printData(currentBus);
                        break;
                    case 6:
                        currentBus = new CrashedBus(crashX, crashY, radius);
                        isBusCrashed = true;   // Автобус разбит
                        isMoving = false;      // Движение остановлено
                        break;
                    case 7:
                        currentBus = new ModernPazik(crashX, crashY, radius);
                        isBusCrashed = false;
                        isMoving = true;
                        printData(currentBus);
                        break;


                    }
                    // Показать новый автобус
                    currentBus->Show();

                    // Перерисовать препятствия
                    for (int i = 0; i < obstacleCount; i++) {
                        obstacles[i]->Show();

                    }

                    // Сообщить пользователю о состоянии автобуса
                    if (isBusCrashed) {
                        cout << "Автобус разрушен! Нажмите 2 для создания нового\n";
                    }
                    
                }
            }
            else {
                // Если движения нет (пользователь перестал нажимать клавиши)
                isMoving = false;

            }

            // Столкноыение с человеком
            if (collisionIndex > 99) 
            {
                generalHumanCount++;
                //Перемещение с человечком
                bool flag;
                int ind = collisionIndex - 100;
                
                // Генерация случайных координат в пределах экрана(например, 800x600)
                int screenWidth = 800;
                int screenHeight = 600;
                int minDistance = 50;  // Минимальное расстояние от края
                int newX, newY;
                do {
                    flag = true;
                    
                    // Новая позиция - случайная в пределах экрана
                    newX = minDistance + rand() % (screenWidth - 2 * minDistance);
                    newY = minDistance + rand() % (screenHeight - 2 * minDistance);
                    humans[ind]->SetX(newX);
                    humans[ind]->SetY(newY);
                    humans[ind]->UpdateHitbox();
                    for (int i = 0; i < obstacleCount; i++) {
                        if (humans[ind]->CheckCollision(obstacles[i])) {
                            flag=false;
                        }
                    }

                } while (!flag);
                humans[ind]->Show();

                printData(currentBus);

                
                // Если автобус забит
                if (currentBus->GetPeopleCount() > currentBus->GetMaxPeople()) {
                    
                    int currentType = currentBus->GetBusType();
                    int obstacleType = humans[ind]->GetObjectType();

                    // Получаем новый тип автобуса согласно матрице переходов
                    int newBusType = GetNewBusType(obstacleType, currentType);

                    // Запоминаем позицию столкновения
                    int crashX = currentBus->GetX();
                    int crashY = currentBus->GetY();
                    // Удаляем старый автобус
                    currentBus->Hide();
                    delete currentBus;

                    // Создаем новый автобус в зависимости от результата столкновения
                    switch (newBusType) {
                    case 0:  // Газель
                        currentBus = new BusPazik(crashX, crashY, radius);
                        isBusCrashed = false;  // Автобус не разбит
                        isMoving = true;       // Продолжаем движение
                        printData(currentBus);


                        break;
                    case 1:  // ПАЗ
                        currentBus = new Pazik(crashX, crashY, radius);
                        isBusCrashed = false;
                        isMoving = true;
                        printData(currentBus);

                        break;
                    case 2:  // Газель
                        currentBus = new BusGazel(crashX, crashY, radius);
                        isBusCrashed = false;  // Автобус не разбит
                        isMoving = true;       // Продолжаем движение
                        printData(currentBus);

                        break;
                    case 3:  // ПАЗ
                        currentBus = new Gazel(crashX, crashY, radius);
                        isBusCrashed = false;
                        isMoving = true;
                        printData(currentBus);

                        break;
                    case 4:  // Газель
                        currentBus = new BusModern(crashX, crashY, radius);
                        isBusCrashed = false;  // Автобус не разбит
                        isMoving = true;       // Продолжаем движение
                        printData(currentBus);

                        break;
                    case 5:  // ПАЗ
                        currentBus = new Modern(crashX, crashY, radius);
                        isBusCrashed = false;
                        isMoving = true;
                        printData(currentBus);

                        break;
                    case 6:  // Разбитый автобус
                        currentBus = new CrashedBus(crashX, crashY, radius);
                        isBusCrashed = true;   // Автобус разбит
                        isMoving = false;      // Движение остановлено

                        break;
                    

                    }
                    // Показать новый автобус
                    currentBus->Show();
                }
                //
                isBusCrashed = false;  // Автобус не разбит
                isMoving = true;       // Продолжаем движение
            }
        }

        // Клавиша 6 - выход из программы
        if (KEY_DOWN(54)) {
            // Освобождение памяти
            delete currentBus;  // Удалить автобус
            for (int i = 0; i < obstacleCount; i++) {
                delete obstacles[i];  // Удалить каждое препятствие
            }
            break;  // Выход из цикла
        }

        Sleep(50);  // Небольшая пауза для уменьшения нагрузки на процессор
    }

    return 0;  // Успешное завершение программы
}