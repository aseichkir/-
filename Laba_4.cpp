#include <windows.h>
#include <iostream>
#include "Laba_4.h"

using namespace std;

extern HDC hdc;

// ============================================================================
// М А Т Р И Ц А   П Е Р Е Х О Д О В
// ============================================================================

int GetNewBusType(int obstacleType, int busType) {
    static const int transitionMatrix[OBSTACLE_TYPES][BUS_TYPES] = {
        //                     0    1    2    3    4   5   6  7
        //                     BP   P   BG    G    BM  M   C  MB
        /*стена*/             {0,   0,   2,   2,   4,  4 , 6 , 1},
       
        /*дервео*/            {6,   6,   6,   6,   6,  6 , 6 ,6 },
        
        /*Трансформер*/       {1,   7,   3,   3,   5,  5 , 6  ,7 },

        /*Людишки*/           {2,   2,   4,   4,   4,  4 , 6 , 2 }
    };

    if (obstacleType >= 0 && obstacleType < OBSTACLE_TYPES &&
        busType >= 0 && busType < BUS_TYPES) {
        return transitionMatrix[obstacleType][busType];
    }

    return 6;  // По умолчанию - разбитый
}

// ============================================================================
// Р Е А Л И З А Ц И Я   Location
// ============================================================================

// Конструктор класса Location
Location::Location(int InitX, int InitY) : X(InitX), Y(InitY) {}

// Методы доступа к координатам
int Location::GetX() { return X; }
int Location::GetY() { return Y; }
void Location::SetX(int NewX) { X = NewX; }
void Location::SetY(int NewY) { Y = NewY; }

// ============================================================================
// Р Е А Л И З А Ц И Я   Point
// ============================================================================

// Конструктор точки
Point::Point(int InitX, int InitY) : Location(InitX, InitY) {
    Visible = false;
    leftBorder = rightBorder = topBorder = bottomBorder = 0;
    width = height = 0;
    objectType = 0;

}

// Методы видимости
bool Point::GetVisible() { return Visible; }
void Point::SetVisible(bool NewVisible) { Visible = NewVisible; }

// Проверка столкновения AABB (Axis-Aligned Bounding Box)
bool Point::CheckCollision(ICollidable* other) {
    if (!other) return false;

    return !(rightBorder < other->GetLeftBorder() ||
        leftBorder > other->GetRightBorder() ||
        bottomBorder < other->GetTopBorder() ||
        topBorder > other->GetBottomBorder());
}
// Геттеры для границ
int Point::GetLeftBorder() { return leftBorder; }
int Point::GetRightBorder() { return rightBorder; }
int Point::GetTopBorder() { return topBorder; }
int Point::GetBottomBorder() { return bottomBorder; }

//Геттер для типа объекта
int Point::GetObjectType() { return objectType; }

// ============================================================================
// Р Е А Л И З А Ц И Я   Obstacle
// ============================================================================

// Конструктор препятствия
Obstacle::Obstacle(int InitX, int InitY, int Width, int Height, int ObstacleType)
    : Point(InitX, InitY) {
    width = Width;                    
    height = Height;                  
    objectType = ObstacleType;      
    Visible = false;
    UpdateHitbox();
}
// Видимость препятствия
bool Obstacle::GetVisible() { return Visible; }
void Obstacle::SetVisible(bool NewVisible) { Visible = NewVisible; }

// Проверка столкновения для препятствия
bool Obstacle::CheckCollision(ICollidable* other) {
    if (!other) return false;

    return !(rightBorder < other->GetLeftBorder() ||
        leftBorder > other->GetRightBorder() ||
        bottomBorder < other->GetTopBorder() ||
        topBorder > other->GetBottomBorder());
}

// Геттеры границ препятствия
int Obstacle::GetLeftBorder() { return leftBorder; }
int Obstacle::GetRightBorder() { return rightBorder; }
int Obstacle::GetTopBorder() { return topBorder; }
int Obstacle::GetBottomBorder() { return bottomBorder; }

// Скрыть препятствие (закрасить черным)
void Obstacle::Hide() {
    int x0 = GetX();
    int y0 = GetY();

    HPEN blackPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
    HBRUSH blackBrush = (HBRUSH)GetStockObject(BLACK_BRUSH);

    HPEN oldPen = (HPEN)SelectObject(hdc, blackPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    Rectangle(hdc, x0, y0, x0 + width, y0 + height);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(blackPen);

    SetVisible(false);
}

// Обновление hitbox препятствия
void Obstacle::UpdateHitbox() {
    int x0 = GetX();
    int y0 = GetY();

    leftBorder = x0;
    rightBorder = x0 + width;
    topBorder = y0;
    bottomBorder = y0 + height;
}

// Дополнительные геттеры
int Obstacle::GetWidth() { return width; }
int Obstacle::GetHeight() { return height; }

// ============================================================================
// Р Е А Л И З А Ц И Я   Bus
// ============================================================================

// Конструктор автобуса
Bus::Bus(int InitX, int InitY, int Radius, int BusType)
    : Point(InitX, InitY), R(Radius), busType(BusType) {
    // UpdateHitbox() удален отсюда - это чисто виртуальная функция
    // Каждый производный класс должен реализовать его самостоятельно
}

void Bus::Show()
{
    DrawBody();
    DrawTube();
    DrawWindow();
    DrawWhell();
    DrawReadBumper();

}
// Общая реализация колес для всех автобусов
void Bus::DrawWhell() {
    int x0 = GetX();
    int y0 = GetY();

    HPEN whitePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    // Стандартные колеса (переднее и заднее)
    Ellipse(hdc, x0 - R, y0 - R, x0 + R, y0 + R);
    Ellipse(hdc, x0 + 9 * R, y0 - R, x0 + 11 * R, y0 + R);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(whitePen);
    DeleteObject(blackBrush);
}

void Bus::DrawWindow() {
    int x0 = GetX();
    int y0 = GetY();

    HPEN whitePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    Rectangle(hdc, x0 - R, y0 - 4 * R, x0 + 2 * R, y0 - 2 * R);
    Rectangle(hdc, x0 + 6 * R, y0 - 4 * R, x0 + 8 * R, y0 - 2 * R);
    Rectangle(hdc, x0 + 9 * R, y0 - 4 * R, x0 + 11 * R, y0 - 2 * R);


    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(whitePen);
    DeleteObject(blackBrush);
}


// Общая реализация корпуса для всех автобусов
void Bus::DrawBody() {
    int x0 = GetX();
    int y0 = GetY();

    HPEN whitePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    // Стандартный корпус автобуса
    Rectangle(hdc, x0 - 2 * R, y0 - 5 * R, x0 + 12 * R, y0);
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(whitePen);
    DeleteObject(blackBrush);
}

void Bus::DrawTube()
{
    int x0 = GetX();
    int y0 = GetY();

    HPEN whitePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    Rectangle(hdc, x0, y0 - 7 * R, x0 + R, y0 - 4 * R);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(whitePen);
    DeleteObject(blackBrush);
}

void Bus::DrawReadBumper() {}
// Скрыть автобус
void Bus::Hide() {
    HPEN blackPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
    HBRUSH blackBrush = (HBRUSH)GetStockObject(BLACK_BRUSH);

    HPEN oldPen = (HPEN)SelectObject(hdc, blackPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    Rectangle(hdc, leftBorder - 5, topBorder - 5, rightBorder + 5, bottomBorder + 5);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(blackPen);

    SetVisible(false);
}

// Переместить автобус в новые координаты
void Bus::MoveTo(int NewX, int NewY) {
    Hide();
    SetX(NewX);
    SetY(NewY);
    UpdateHitbox();  // Это вызовет реализацию из производного класса
    Show();
}

// Движение автобуса (без проверки столкновений)
void Bus::Drag(int Step) {
    int FigX = GetX();
    int FigY = GetY();

    while (1) {
        if (KEY_DOWN(VK_ESCAPE)) break;

        bool moved = false;
        if (KEY_DOWN(VK_LEFT)) { FigX -= Step; moved = true; }
        if (KEY_DOWN(VK_RIGHT)) { FigX += Step; moved = true; }
        if (KEY_DOWN(VK_UP)) { FigY -= Step; moved = true; }
        if (KEY_DOWN(VK_DOWN)) { FigY += Step; moved = true; }

        if (moved) {
            MoveTo(FigX, FigY);
            Sleep(100);
        }
    }
}

// Движение с проверкой столкновений
int Bus::DragWithCollision(int Step, Obstacle** obstacles, int obstacleCount, Human** humans, int humanCount)
{
    if (busType == 6) return -1; // Проверка типа
    int _Step = Step;
    _Step += GetBoost();
    int FigX = GetX();
    int FigY = GetY();

    while (1) {
        if (KEY_DOWN(VK_ESCAPE)) return -1;

        bool moved = false;
        if (KEY_DOWN(VK_LEFT)) { FigX -= _Step; moved = true; }
        if (KEY_DOWN(VK_RIGHT)) { FigX += _Step; moved = true; }
        if (KEY_DOWN(VK_UP)) { FigY -= _Step; moved = true; }
        if (KEY_DOWN(VK_DOWN)) { FigY += _Step; moved = true; }

        if (moved) {
            MoveTo(FigX, FigY);

            // Проверка всех препятствий на столкновение
            for (int i = 0; i < obstacleCount; i++) {
                if (obstacles[i] && CheckCollision(obstacles[i])) {
                    Hide();
                    return obstacles[i]->GetObjectType(); // Возврат индекса столкнувшегося препятствия
                }
            }

            for (int i = 0; i < humanCount; i++)
            {
                if (humans[i] && CheckCollision(humans[i])) {
                    peopleCount++;
                    humans[i]->Hide();
                    return 100+i;
                }
            }

            Sleep(100);
        }
    }

    return -1; // Столкновений не было
}

void Bus::UpdateHitbox() {
    int x0 = GetX();
    int y0 = GetY();

    leftBorder = x0 - 2 * R;
    rightBorder = x0 + 12 * R;
    topBorder = y0 - 5 * R;
    bottomBorder = y0 + R;
}
// Геттеры автобуса
int Bus::GetBusType() { return busType; }
int Bus::GetPeopleCount() { return peopleCount; }
int Bus::GetMaxPeople() { return maxPeople; }

bool Bus::CanMove() { return busType != 2; }

// ============================================================================
// Р Е А Л И З А Ц И Я   BusPazik
// ============================================================================

// Конструктор автобуса ПАЗ
BusPazik::BusPazik(int InitX, int InitY, int Radius) : Bus(InitX, InitY, Radius, 0) {
    UpdateHitbox(); // Инициализация hitbox
    maxPeople = 10;
    
}


// Обновление hitbox автобуса ПАЗ
void BusPazik::UpdateHitbox() {
    int x0 = GetX();
    int y0 = GetY();

    leftBorder = x0 - 2 * R;
    rightBorder = x0 + 12 * R;
    topBorder = y0 - 5 * R;
    bottomBorder = y0 + R;
}

void BusPazik::DrawTube() {}


Pazik::Pazik(int InitX, int InitY, int Radius) : BusPazik(InitX, InitY, Radius) {
    UpdateHitbox();
    maxPeople = 13;
    busType = 1;
    boost = 3;
}

void Pazik::DrawWhell() {
    int x0 = GetX();
    int y0 = GetY();

    HPEN whitePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

 
    Ellipse(hdc, x0 - R, y0 - R, x0 + R, y0 + R);
    Ellipse(hdc, x0 + 9 * R, y0 - R, x0 + 11 * R, y0 + R);
    Ellipse(hdc, x0 + 7 * R, y0 - R, x0 + 9 * R, y0 + R);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(whitePen);
    DeleteObject(blackBrush);
}

void Pazik::DrawWindow() {
    int x0 = GetX();
    int y0 = GetY();

    HPEN whitePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    Rectangle(hdc, x0 - R, y0 - 4 * R, x0 + 2 * R, y0 - 2 * R);
    Rectangle(hdc, x0 + 6 * R, y0 - 4 * R, x0 + 11 * R, y0 - 2 * R);


    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(whitePen);
    DeleteObject(blackBrush);
}

ModernPazik::ModernPazik(int InitX, int InitY, int Radius) : Pazik(InitX, InitY, Radius) {
    UpdateHitbox();
    maxPeople = 15;
    busType = 7;
    boost = 4;
}

void ModernPazik::DrawReadBumper() {
    int x0 = GetX();
    int y0 = GetY();

    HPEN whitePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    Ellipse(hdc, x0 + 12 * R, y0 - 6 * R, x0 + 13 * R, y0 - 2 * R);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(whitePen);
    DeleteObject(blackBrush);
}

void ModernPazik :: Hide() {
    int x0 = GetX();
    int y0 = GetY();
    HPEN blackPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
    HBRUSH blackBrush = (HBRUSH)GetStockObject(BLACK_BRUSH);

    HPEN oldPen = (HPEN)SelectObject(hdc, blackPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    Rectangle(hdc, leftBorder - 5, topBorder - 5, rightBorder + 5, bottomBorder + 5);
    Ellipse(hdc, x0 + 12 * R, y0 - 6 * R, x0 + 13 * R, y0 - 2 * R);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(blackPen);

    SetVisible(false);
}
// ============================================================================
// Р Е А Л И З А Ц И Я   BusGazel
// ============================================================================

// Конструктор автобуса Газель
Gazel::Gazel(int InitX, int InitY, int Radius) : BusGazel(InitX, InitY, Radius, 3) {
    UpdateHitbox();
    maxPeople = 20;
    boost = 9;
}

void Gazel::Hide()
{
    int x0 = GetX();
    int y0 = GetY();
    HPEN blackPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
    HBRUSH blackBrush = (HBRUSH)GetStockObject(BLACK_BRUSH);

    HPEN oldPen = (HPEN)SelectObject(hdc, blackPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    Rectangle(hdc, leftBorder - 5, topBorder - 5, rightBorder + 5, bottomBorder + 5);
    Rectangle(hdc, x0, y0 - 7 * R, x0 + R, y0 - 4 * R);


    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(blackPen);

    SetVisible(false);
}

void Gazel::DrawTube()
{
    int x0 = GetX();
    int y0 = GetY();

    HPEN whitePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    Rectangle(hdc, x0, y0 - 7 * R, x0 + R, y0 - 4 * R);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(whitePen);
    DeleteObject(blackBrush);
}

void Gazel::DrawWhell()
{
    int x0 = GetX();
    int y0 = GetY();

    HPEN whitePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    // Стандартные колеса (переднее и заднее)
    Rectangle(hdc, x0 - R, y0 - R, x0 + R, y0 + R);
    Rectangle(hdc, x0 + 9 * R, y0 - R, x0 + 11 * R, y0 + R);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(whitePen);
    DeleteObject(blackBrush);
}



// Конструктор автобуса ПАЗ
BusModern::BusModern(int InitX, int InitY, int Radius) : Bus(InitX, InitY, Radius, 4) {
    UpdateHitbox(); // Инициализация hitbox
    maxPeople = 25;
    boost = 12;
}

void BusModern::DrawWhell()
{
    int x0 = GetX();
    int y0 = GetY();

    HPEN whitePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    // Стандартные колеса (переднее и заднее)
    Rectangle(hdc, x0 - R, y0 - R, x0 + R, y0 + R);
    Rectangle(hdc, x0 + 9 * R, y0 - R, x0 + 11 * R, y0 + R);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(whitePen);
    DeleteObject(blackBrush);
}

void BusModern::DrawBody()
{
    int x0 = GetX();
    int y0 = GetY();

    HPEN whitePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    Ellipse(hdc, x0 - 2 * R, y0 - 8 * R, x0 + 12 * R, y0);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(whitePen);
    DeleteObject(blackBrush);
}


void BusModern::DrawWindow()
{
    int x0 = GetX();
    int y0 = GetY();

    HPEN whitePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    Ellipse(hdc, x0, y0 - 5*R, x0 + 3 * R, y0 - 3 * R);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(whitePen);
    DeleteObject(blackBrush);
}

// Обновление hitbox автобуса ПАЗ
void BusModern::UpdateHitbox() {
    int x0 = GetX();
    int y0 = GetY();

    leftBorder = x0 - 2 * R;
    rightBorder = x0 + 12 * R;
    topBorder = y0 - 8 * R;
    bottomBorder = y0 + R;
}

//void BusPazik::DrawTube() {}

Modern::Modern(int InitX, int InitY, int Radius) : BusModern(InitX, InitY, Radius) {
    UpdateHitbox(); // Инициализация hitbox
    maxPeople = 10;
    busType=5;
    boost = 15;
}

void Modern::DrawTube() {
    int x0 = GetX();
    int y0 = GetY();

    HPEN whitePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    Ellipse(hdc, x0, y0 - 10*R, x0 + 10 * R, y0 - 8 * R);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(whitePen);
    DeleteObject(blackBrush);
}

void Modern::DrawReadBumper() {
    int x0 = GetX();
    int y0 = GetY();

    HPEN whitePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    Ellipse(hdc, x0+12*R, y0 - 6*R, x0 + 13 * R, y0 - 2 * R);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(whitePen);
    DeleteObject(blackBrush);
}

void Modern::UpdateHitbox() {
    int x0 = GetX();
    int y0 = GetY();

    leftBorder = x0 - 2 * R;
    rightBorder = x0 + 13 * R;
    topBorder = y0 - 10 * R;
    bottomBorder = y0 + R;
}
// ============================================================================
// Р Е А Л И З А Ц И Я   CrashedBus
// ============================================================================

// Конструктор разбитого автобуса
CrashedBus::CrashedBus(int InitX, int InitY, int Radius) : Bus(InitX, InitY, Radius, 6) {
    UpdateHitbox();
    maxPeople = 0;
}

void CrashedBus::DrawWhell() {
    int x0 = GetX();
    int y0 = GetY();

    HPEN redPen = CreatePen(PS_SOLID, 2, RGB(255, 0, 0));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, redPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    // Отлетевшие колеса
    Ellipse(hdc, x0 - 2 * R, y0 + R, x0, y0 + 3 * R);
    Ellipse(hdc, x0 + 6 * R, y0 - 3 * R, x0 + 8 * R, y0 - R);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(redPen);
    DeleteObject(blackBrush);

}

void CrashedBus::DrawTube()
{

}

void CrashedBus::DrawBody() {
    int x0 = GetX();
    int y0 = GetY();

    HPEN redPen = CreatePen(PS_SOLID, 2, RGB(255, 0, 0));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, redPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    // Искаженный корпус
    Rectangle(hdc, x0 - 2 * R, y0 - R, x0 + 12 * R, y0);
    Rectangle(hdc, x0, y0 - 3 * R, x0 + 3 * R, y0 - R);
    Rectangle(hdc, x0 + 4 * R, y0 - R, x0 + 9 * R, y0 + 2 * R);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(redPen);
    DeleteObject(blackBrush);

}
void CrashedBus::DrawWindow()
{

}
// Обновление hitbox разбитого автобуса
void CrashedBus::UpdateHitbox() {
    int x0 = GetX();
    int y0 = GetY();

    leftBorder = x0 - 2 * R;
    rightBorder = x0 + 12 * R;
    topBorder = y0 - 5 * R;
    bottomBorder = y0 + R;
}

// Разбитый автобус не может двигаться
int CrashedBus:: DragWithCollision(int Step, Obstacle** obstacles, int obstacleCount, Human** humans, int humanCount)
{
    return -1;  // Разбитый автобус не двигается
}

// ============================================================================
// Р Е А Л И З А Ц И Я   GAZEL
// ============================================================================

BusGazel::BusGazel(int InitX, int InitY, int Radius, int BusType) : Bus(InitX, InitY, Radius, 2) {
    UpdateHitbox();
    maxPeople = 16;
    boost = 6;
}



void BusGazel::DrawBody() {
    int x0 = GetX();
    int y0 = GetY();

    HPEN whitePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    // Корпус
    Rectangle(hdc, x0 - 2 * R, y0 - R, x0 + 12 * R, y0);
    // Кабина и кузов
    Rectangle(hdc, x0 - 2 * R, y0 - 4 * R, x0 + 3 * R, y0 - R);
    Rectangle(hdc, x0 + 4 * R, y0 - 5 * R, x0 + 12 * R, y0 - R);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(whitePen);
    DeleteObject(blackBrush);
}


void BusGazel::DrawWindow()
{

}

void BusGazel::DrawTube()
{

}





// ============================================================================
// Р Е А Л И З А Ц И Я   Wall
// ============================================================================

// Конструктор стены
Wall::Wall(int InitX, int InitY, int Width, int Height)
    : Obstacle(InitX, InitY, Width, Height, 0) {}

// Отрисовка стены (серый прямоугольник)
void Wall::Show() {
    int x0 = GetX();
    int y0 = GetY();

    HPEN grayPen = CreatePen(PS_SOLID, 2, RGB(128, 128, 128));
    HBRUSH grayBrush = CreateSolidBrush(RGB(128, 128, 128));

    HPEN oldPen = (HPEN)SelectObject(hdc, grayPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, grayBrush);

    Rectangle(hdc, x0, y0, x0 + width, y0 + height);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(grayPen);
    DeleteObject(grayBrush);

    SetVisible(true);
}

// ============================================================================
// Р Е А Л И З А Ц И Я   Tree
// ============================================================================

// Конструктор дерева
Tree::Tree(int InitX, int InitY, int Width, int Height)
    : Obstacle(InitX, InitY, Width, Height, 1), trunkHeight(Height / 3) {}

// Отрисовка дерева (ствол + крона)
void Tree::Show() {
    int x0 = GetX();
    int y0 = GetY();

    // Ствол
    HPEN brownPen = CreatePen(PS_SOLID, 2, RGB(101, 67, 33));
    HBRUSH brownBrush = CreateSolidBrush(RGB(101, 67, 33));

    HPEN oldPen = (HPEN)SelectObject(hdc, brownPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brownBrush);

    int trunkTop = y0 + 2 * height / 3;
    Rectangle(hdc,
        x0 + width / 2 - width / 6,
        trunkTop,
        x0 + width / 2 + width / 6,
        y0 + height);

    // Крона
    HPEN greenPen = CreatePen(PS_SOLID, 2, RGB(34, 139, 34));
    HBRUSH greenBrush = CreateSolidBrush(RGB(34, 139, 34));

    SelectObject(hdc, greenPen);
    SelectObject(hdc, greenBrush);

    Ellipse(hdc, x0, y0, x0 + width, trunkTop);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(brownPen);
    DeleteObject(brownBrush);
    DeleteObject(greenPen);
    DeleteObject(greenBrush);

    SetVisible(true);
}

// ============================================================================
// Р Е А Л И З А Ц И Я   Transformer
// ============================================================================

// Конструктор трансформера
Transformer::Transformer(int InitX, int InitY, int Radius, int TransformToType)
    : Obstacle(InitX, InitY, Radius * 2, Radius * 2, 2), transformToType(TransformToType) {}

// Отрисовка трансформера (зеленый круг)
void Transformer::Show() {
    int x0 = GetX();
    int y0 = GetY();
    int r = width / 2;

    HPEN greenPen = CreatePen(PS_SOLID, 2, RGB(0, 255, 0));
    HBRUSH greenBrush = CreateSolidBrush(RGB(0, 255, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, greenPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, greenBrush);

    Ellipse(hdc, x0, y0, x0 + width, y0 + height);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(greenPen);
    DeleteObject(greenBrush);

    SetVisible(true);
}

// ============================================================================
// CLASS HUMAN
// ============================================================================

Human::Human(int InitX, int InitY, int R) : Point(InitX, InitY), R(R) {
    UpdateHitbox();
    objectType = 3;
};

void Human :: Show() {
    int x0 = GetX();
    int y0 = GetY();

    HPEN whitePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HBRUSH whiteBrush = CreateSolidBrush(RGB(255, 255, 255));

    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, whiteBrush);

    Ellipse(hdc, x0-R, y0-R, x0 + R, y0 + R);//голова
    Ellipse(hdc, x0 - R, y0 + R, x0 + R, y0 + 3 * R);//туловище


    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(whitePen);
    DeleteObject(whiteBrush);

    SetVisible(true);
}

void Human::Hide() {
    int x0 = GetX();
    int y0 = GetY();

    HPEN whitePen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
    HBRUSH whiteBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, whiteBrush);

    Ellipse(hdc, x0 - R, y0 - R, x0 + R, y0 + R);//голова
    Ellipse(hdc, x0 - R, y0 + R, x0 + R, y0 + 3 * R);//туловище


    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(whitePen);
    DeleteObject(whiteBrush);

    SetVisible(false);
}

void Human::UpdateHitbox()
{
    int x0 = GetX();
    int y0 = GetY();

    leftBorder = x0-R;
    rightBorder = x0 + R;
    topBorder = y0-R;
    bottomBorder = y0 + 3*R;

}

// Получение типа трансформации
int Transformer::GetTransformType() { return transformToType; }

//
void printData(Bus* bus) {
    cout << "\033[2A"; // Переместить курсор на 2 строки вверх (ANSI escape code)

    cout << "Максимальная вместимость автобуса: " << bus->GetMaxPeople()
        << "    \n"; // Пробелы для очистки остатков
    cout << "Текущее количество пассажиров: " << bus->GetPeopleCount()
        << "    \n";
}