#pragma once
#ifndef FILE1_H
#define FILE1_H

#include <windows.h>

// Макрос для проверки нажатия клавиш
#define KEY_DOWN(vk_code) ((GetAsyncKeyState(vk_code) & 0x8000) ? 1 : 0)

// Типы объектов для матрицы переходов
const int OBSTACLE_TYPES = 4;  // Количество типов препятствий
const int BUS_TYPES = 8;       // Количество типов автобусов

// ============================================================================
// И Н Т Е Р Ф Е Й С Ы   (интерфейсы/абстрактные классы)
// ============================================================================

// Интерфейс для объектов с видимостью (можно показать/скрыть)
class IVisibility {
public:

    virtual void DrawWhell() = 0;
    virtual void DrawWindow() = 0;
    virtual void DrawBody() = 0;
    virtual void DrawTube() = 0;
    virtual void DrawReadBumper() = 0;
    virtual void Show() = 0;   // Показать объект
    virtual void Hide() = 0;   // Скрыть объект
};

// Интерфейс для объектов, которые могут перемещаться
class IMovement {
public:
    virtual void MoveTo(int NewX, int NewY) = 0;  // Переместить в указанные координаты
    virtual void Drag(int Step) = 0;              // Перемещение с клавиатуры
};

// Интерфейс для объектов, которые могут сталкиваться
class ICollidable {
public:
    virtual bool CheckCollision(ICollidable* other) = 0;  // Проверить столкновение с другим объектом

    // Методы для получения границ объекта (используются в проверке столкновений)
    virtual void UpdateHitbox() = 0;   // Обновить границы столкновения
    virtual int GetLeftBorder() = 0;   // Левая граница
    virtual int GetRightBorder() = 0;  // Правая граница
    virtual int GetTopBorder() = 0;    // Верхняя граница
    virtual int GetBottomBorder() = 0; // Нижняя граница

};

// ============================================================================
// Б А З О В Ы Е   К Л А С С Ы   (основные родительские классы)
// ============================================================================

// Базовый класс для хранения координат объекта
class Location {
protected:
    int X, Y;  // Координаты объекта

public:
    Location(int InitX, int InitY);  // Конструктор с начальными координатами
    virtual ~Location() {}           // Виртуальный деструктор

    // Методы доступа к координатам
    int GetX();              // Получить X координату
    int GetY();              // Получить Y координату
    void SetX(int NewX);     // Установить X координату
    void SetY(int NewY);     // Установить Y координату
};

// АБСТРАКТНЫЙ КЛАСС ДЛЯ ДВИЖУЩИХСЯ ОБЪЕКТОВ
// Наследует Location, IVisibility, IMovement и ICollidable
class Point : public Location, public ICollidable {
protected:
    bool Visible;  // Видим ли объект в данный момент

    // Границы для проверки столкновений
    int leftBorder, rightBorder, topBorder, bottomBorder;

    int width, height; // Размеры препятствия

    int objectType;


public:
    Point(int InitX, int InitY);
    virtual ~Point() {}

    // Методы для работы с видимостью
    bool GetVisible();               // Получить состояние видимости
    void SetVisible(bool NewVisible);// Установить видимость

    // Реализация методов ICollidable
    bool CheckCollision(ICollidable* other) override;  // Проверить столкновение
    int GetLeftBorder() override;    // Получить левую границу
    int GetRightBorder() override;   // Получить правую границу
    int GetTopBorder() override;     // Получить верхнюю границу
    int GetBottomBorder() override;  // Получить нижнюю границу

    virtual int GetObjectType();


    // Абстрактные методы (делают класс абстрактным - должны быть реализованы в потомках)
    virtual void Show() = 0;           // Показать объект (реализация зависит от типа)
    virtual void Hide() = 0;           // Скрыть объект
    virtual void UpdateHitbox() override = 0;   // Обновить границы столкновения
};

// АБСТРАКТНЫЙ КЛАСС ДЛЯ ПРЕПЯТСТВИЙ (не двигаются!)
// Наследует Location, IVisibility и ICollidable (но не IMovement)
class Obstacle : public Point {
protected:
    bool Visible;      // Видимость препятствия


public:
    Obstacle(int InitX, int InitY, int Width = 100, int Height = 100, int objectType=0);
    virtual ~Obstacle() {}

    // Методы для работы с видимостью
    bool GetVisible();
    void SetVisible(bool NewVisible);

    // Реализация ICollidable
    bool CheckCollision(ICollidable* other) override;
    int GetLeftBorder() override;
    int GetRightBorder() override;
    int GetTopBorder() override;
    int GetBottomBorder() override;

    // Общие методы для всех препятствий (реализованы в базовом классе)
    virtual void Hide();          // Скрыть препятствие
    virtual void UpdateHitbox() override;  // Обновить границы

    // Абстрактный метод (делает класс абстрактным)
    virtual void Show() = 0;  // Каждое препятствие рисуется по-своему

    // Методы для получения информации о препятствии
    int GetWidth();          // Получить ширину
    int GetHeight();         // Получить высоту
};

class Human : public Point {
protected:
    int R;//радиус головы
public:
    Human(int InitX, int InitY, int R);
    virtual ~Human() {};


    virtual void Show();
    virtual void Hide();
    virtual void UpdateHitbox() override;
};


// АБСТРАКТНЫЙ КЛАСС ДЛЯ АВТОБУСОВ
// Наследует Point (автобусы могут двигаться)
class Bus : public Point, public IVisibility, public IMovement
{
protected:
    int R;        // Радиус колес (используется для расчета размеров)
    int busType;  // Тип автобуса (0=Газель, 1=ПАЗ, 2=разбитый, 3=трансформер)
    int peopleCount=0;
    int maxPeople;
    int boost=0;

public:
    Bus(int InitX, int InitY, int Radius, int BusType);
    virtual ~Bus() {}

    // Переопределенные методы с реализацией в базовом классе
    void Hide();                    // Скрыть автобус
    virtual void MoveTo(int NewX, int NewY) override;// Переместить автобус
    virtual void Drag(int Step) override;            // Управление клавишами

    // Чисто виртуальные методы (должны быть реализованы в конкретных классах автобусов)
    void Show();                // Нарисовать автобус
    virtual void DrawWhell() override;
    virtual void DrawWindow() override;
    virtual void DrawBody() override;
    virtual void DrawTube() override;
    virtual void DrawReadBumper() override;
    virtual void UpdateHitbox() override ;        // Обновить границы автобуса

    // Специальный метод для движения с проверкой столкновений
    // Возвращает индекс препятствия, с которым столкнулись, или -1 если столкновений нет
    virtual int DragWithCollision(int Step, Obstacle** obstacles, int obstacleCount, Human** humans, int humanCount);

    // Методы для получения информации об автобусе
    int GetBusType();  // Получить тип автобуса
    int GetPeopleCount();
    int GetMaxPeople();
    int GetBoost() { return boost; }
    bool CanMove();    // Может ли автобус двигаться (разбитый не может)
};

// ============================================================================
// К О Н К Р Е Т Н Ы Е   А В Т О Б У С Ы   (реализации конкретных типов автобусов)
// ============================================================================

// Класс автобуса ПАЗ
class BusPazik : public Bus {
public:
    BusPazik(int InitX, int InitY, int Radius);
    virtual ~BusPazik() {}

    virtual void DrawTube() override;
    virtual void UpdateHitbox() override; // Обновляет границы ПАЗа
};



class Pazik : public BusPazik {
public:
    Pazik(int InitX, int Init, int Radius);
    virtual ~Pazik() {}

    virtual void DrawWhell() override;
    virtual void DrawWindow() override;
};

class ModernPazik : public Pazik {
public:
    ModernPazik(int InitX, int InitY, int Radius);
    virtual ~ModernPazik() {}

    virtual void DrawReadBumper() override;
    virtual void Hide() override;
};


class BusGazel : public Bus
{
public:
    BusGazel(int InitX, int InitY, int Radius, int BusType = 3);
    virtual ~BusGazel() {}
    virtual void DrawBody() override;
    virtual void DrawWindow() override;
    virtual void DrawTube() override;

    //virtual void UpdateHitbox() override;
};


// Класс от газели 
class Gazel : public BusGazel
{
public:
    Gazel(int InitX, int InitY, int Radius);
    virtual ~Gazel() {}

    virtual void Hide() override;
    virtual void DrawWhell() override;
    virtual void DrawTube() override;
    //virtual void UpdateHitbox() override; // Обновляет границы
};


class BusModern : public Bus
{
public:
    BusModern(int InitX, int InitY, int Radius);
    virtual ~BusModern() {}
    virtual void DrawBody() override;
    virtual void DrawWindow() override;
    virtual void DrawWhell() override;

    virtual void UpdateHitbox() override;

};


class Modern : public BusModern
{
public:
    Modern(int InitX, int InitY, int Radius);
    virtual ~Modern() {}
    virtual void DrawTube() override;
    virtual void DrawReadBumper() override;
    virtual void UpdateHitbox() override;

};


// Класс разбитого автобуса
class CrashedBus : public Bus {
public:
    CrashedBus(int InitX, int InitY, int Radius);
    virtual ~CrashedBus() {}

    //virtual void Show() override;         // Рисует разбитый автобус
    virtual void DrawBody() override;
    virtual void DrawWhell() override;
    virtual void DrawWindow() override;
    virtual void DrawTube() override;
    virtual void UpdateHitbox() override; // Обновляет границы разбитого автобуса

    // Разбитый автобус не может двигаться - переопределяем метод
    virtual int DragWithCollision(int Step, Obstacle** obstacles, int obstacleCount, Human** humans, int humanCount) override;
};

// ============================================================================
// К О Н К Р Е Т Н Ы Е   П Р Е П Я Т С Т В И Я   (реализации конкретных типов препятствий)
// ============================================================================

// Класс стены
class Wall : public Obstacle {
public:
    Wall(int InitX, int InitY, int Width = 100, int Height = 100);
    virtual ~Wall() {}

    virtual void Show() override;  // Рисует стену
};

// Класс дерева
class Tree : public Obstacle {
private:
    int trunkHeight;  // Высота ствола дерева

public:
    Tree(int InitX, int InitY, int Width = 60, int Height = 120);
    virtual ~Tree() {}

    virtual void Show() override;  // Рисует дерево
};

// Класс трансформера (преобразует автобус в другой тип)
class Transformer : public Obstacle {
protected:
    int transformToType;  // Тип автобуса, в который трансформируется

public:
    Transformer(int InitX, int InitY, int Radius, int TransformToType = 0);
    virtual ~Transformer() {}

    virtual void Show() override;  // Рисует трансформер
    int GetTransformType();        // Получить тип преобразования
};

// ============================================================================
// Ф У Н К Ц И Я   П Р Е О Б Р А З О В А Н И Я   Т И П О В
// ============================================================================

// Функция определяет новый тип автобуса после столкновения с препятствием
// Использует матрицу переходов
int GetNewBusType(int obstacleType, int busType);

//
void printData(Bus* bus);
#endif  // FILE1_H