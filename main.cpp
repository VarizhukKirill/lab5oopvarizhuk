#include <iostream>
#include <cstring>
#include <stdexcept>

// ═══════════════════════════════════════════════════════════════════════════
//  ЗАВДАННЯ 1: Машина -> Вантажівка (просте наслідування)
// ═══════════════════════════════════════════════════════════════════════════

class Car1 {
protected:
    char brand[50];
    int  cylinders;
    double power;

public:
    // Конструктор за замовчуванням
    Car1() : cylinders(0), power(0.0) {
        strcpy(brand, "Unknown");
        std::cout << "[Car1] Конструктор за замовч.\n";
    }

    // Конструктор з параметрами
    Car1(const char* b, int cyl, double pw) : cylinders(cyl), power(pw) {
        strcpy(brand, b);
        std::cout << "[Car1] Конструктор з параметрами: " << brand << "\n";
    }

    // Конструктор копіювання
    Car1(const Car1& o) : cylinders(o.cylinders), power(o.power) {
        strcpy(brand, o.brand);
        std::cout << "[Car1] Конструктор копіювання: " << brand << "\n";
    }

    virtual ~Car1() {
        std::cout << "[Car1] Деструктор: " << brand << "\n";
    }

    // Перепризначення марки
    void setBrand(const char* b) { strcpy(brand, b); }

    virtual void print() const {
        std::cout << "  Марка: "      << brand
                  << " | Циліндри: " << cylinders
                  << " | Потужність: "<< power << " к.с.\n";
    }
};

class Truck1 : public Car1 {
private:
    double payload; // вантажопідйомність

public:
    // Конструктор за замовчуванням
    Truck1() : Car1(), payload(0.0) {
        std::cout << "[Truck1] Конструктор за замовч.\n";
    }

    // Конструктор з усіма параметрами
    Truck1(const char* b, int cyl, double pw, double pl)
        : Car1(b, cyl, pw), payload(pl) {
        std::cout << "[Truck1] Конструктор з параметрами: " << brand << "\n";
    }

    // Конструктор з 2 параметрами (марка + вантажопідйомність)
    Truck1(const char* b, double pl) : Car1(b, 4, 150.0), payload(pl) {
        std::cout << "[Truck1] Конструктор (марка+вантаж): " << brand << "\n";
    }

    // Конструктор копіювання
    Truck1(const Truck1& o) : Car1(o), payload(o.payload) {
        std::cout << "[Truck1] Конструктор копіювання: " << brand << "\n";
    }

    ~Truck1() override {
        std::cout << "[Truck1] Деструктор: " << brand << "\n";
    }

    // Перепризначення вантажопідйомності
    void setPayload(double pl) { payload = pl; }

    void print() const override {
        Car1::print();
        std::cout << "  Вантажопідйомність: " << payload << " т.\n";
    }
};

// ═══════════════════════════════════════════════════════════════════════════
//  ЗАВДАННЯ 2: Двигун + Машина (агрегація) -> Вантажівка
// ═══════════════════════════════════════════════════════════════════════════

class Engine {
private:
    double power;

public:
    Engine() : power(0.0) {
        std::cout << "[Engine] Конструктор за замовч.\n";
    }
    explicit Engine(double pw) : power(pw) {
        std::cout << "[Engine] Конструктор: " << power << " к.с.\n";
    }
    Engine(const Engine& o) : power(o.power) {
        std::cout << "[Engine] Конструктор копіювання\n";
    }
    ~Engine() {
        std::cout << "[Engine] Деструктор (" << power << " к.с.)\n";
    }

    double getPower() const { return power; }
    void   setPower(double pw) { power = pw; }
};

class Car2 {
protected:
    char*  brand;   // вказівник на рядок
    double price;
    Engine engine;  // агрегація — містить двигун

public:
    Car2() : brand(nullptr), price(0.0), engine() {
        brand = new char[8];
        strcpy(brand, "Unknown");
        std::cout << "[Car2] Конструктор за замовч.\n";
    }

    Car2(const char* b, double pr, double pw)
        : price(pr), engine(pw) {
        brand = new char[strlen(b) + 1];
        strcpy(brand, b);
        std::cout << "[Car2] Конструктор: " << brand << "\n";
    }

    Car2(const Car2& o) : price(o.price), engine(o.engine) {
        brand = new char[strlen(o.brand) + 1];
        strcpy(brand, o.brand);
        std::cout << "[Car2] Конструктор копіювання: " << brand << "\n";
    }

    Car2& operator=(const Car2& o) {
        if (this == &o) return *this;
        delete[] brand;
        brand = new char[strlen(o.brand) + 1];
        strcpy(brand, o.brand);
        price  = o.price;
        engine = o.engine;
        return *this;
    }

    virtual ~Car2() {
        std::cout << "[Car2] Деструктор: " << (brand ? brand : "null") << "\n";
        delete[] brand;
        brand = nullptr;
    }

    const Engine& getEngine() const { return engine; }

    virtual void print() const {
        std::cout << "  Марка: "      << brand
                  << " | Ціна: "     << price << " грн"
                  << " | Двигун: "   << engine.getPower() << " к.с.\n";
    }
};

class Truck2 : public Car2 {
private:
    double payload;

public:
    Truck2() : Car2(), payload(0.0) {
        std::cout << "[Truck2] Конструктор за замовч.\n";
    }

    Truck2(const char* b, double pr, double pw, double pl)
        : Car2(b, pr, pw), payload(pl) {
        std::cout << "[Truck2] Конструктор: " << brand << "\n";
    }

    Truck2(const Truck2& o) : Car2(o), payload(o.payload) {
        std::cout << "[Truck2] Конструктор копіювання: " << brand << "\n";
    }

    ~Truck2() override {
        std::cout << "[Truck2] Деструктор: " << (brand ? brand : "null") << "\n";
    }

    void print() const override {
        Car2::print();
        std::cout << "  Вантажопідйомність: " << payload << " т.\n";
    }
};

// ═══════════════════════════════════════════════════════════════════════════
//  ЗАВДАННЯ 3: Меблі -> Стіл  (перевизначення <<, >>, копіювання, =)
// ═══════════════════════════════════════════════════════════════════════════

class Furniture {
protected:
    char  material[30];
    double price;
    char  color[20];

public:
    Furniture() : price(0.0) {
        strcpy(material, "Unknown");
        strcpy(color, "Unknown");
    }

    Furniture(const char* mat, double pr, const char* col)
        : price(pr) {
        strcpy(material, mat);
        strcpy(color, col);
    }

    // Конструктор копіювання базового класу
    Furniture(const Furniture& o) : price(o.price) {
        strcpy(material, o.material);
        strcpy(color, o.color);
        std::cout << "[Furniture] Конструктор копіювання\n";
    }

    // Оператор присвоєння базового класу
    Furniture& operator=(const Furniture& o) {
        if (this == &o) return *this;
        strcpy(material, o.material);
        price = o.price;
        strcpy(color, o.color);
        std::cout << "[Furniture] operator=\n";
        return *this;
    }

    virtual ~Furniture() {}

    // Віртуальні методи для потоків
    virtual void writeTo(std::ostream& os) const {
        os << "Матеріал: " << material
           << " | Ціна: "  << price
           << " | Колір: " << color;
    }

    virtual void readFrom(std::istream& is) {
        std::cout << "  Матеріал: ";  is >> material;
        std::cout << "  Ціна: ";      is >> price;
        std::cout << "  Колір: ";     is >> color;
    }

    // Перевизначення << та >> через віртуальні методи
    friend std::ostream& operator<<(std::ostream& os, const Furniture& f) {
        f.writeTo(os);
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Furniture& f) {
        f.readFrom(is);
        return is;
    }
};

class Table : public Furniture {
private:
    double width;
    double length;
    int    legs;

public:
    Table() : Furniture(), width(0), length(0), legs(4) {}

    Table(const char* mat, double pr, const char* col,
          double w, double l, int lg)
        : Furniture(mat, pr, col), width(w), length(l), legs(lg) {}

    // Конструктор копіювання — через базовий клас
    Table(const Table& o) : Furniture(o), width(o.width), length(o.length), legs(o.legs) {
        std::cout << "[Table] Конструктор копіювання\n";
    }

    // Оператор присвоєння — через базовий клас
    Table& operator=(const Table& o) {
        if (this == &o) return *this;
        Furniture::operator=(o);   // викликаємо = базового
        width  = o.width;
        length = o.length;
        legs   = o.legs;
        std::cout << "[Table] operator=\n";
        return *this;
    }

    ~Table() override {}

    void writeTo(std::ostream& os) const override {
        Furniture::writeTo(os);
        os << "\n  Розмір: " << width << "x" << length << " м"
           << " | Ніжок: " << legs;
    }

    void readFrom(std::istream& is) override {
        Furniture::readFrom(is);
        std::cout << "  Ширина (м): ";  is >> width;
        std::cout << "  Довжина (м): "; is >> length;
        std::cout << "  Кількість ніжок: "; is >> legs;
    }
};

// ═══════════════════════════════════════════════════════════════════════════
//  ТЕСТИ
// ═══════════════════════════════════════════════════════════════════════════

void testTask1() {
    std::cout << "\n====== ЗАВДАННЯ 1: Car1 -> Truck1 ======\n\n";

    std::cout << "-- Конструктори --\n";
    Car1 c1;
    Car1 c2("Toyota", 4, 120.0);
    Car1 c3(c2);

    Truck1 t1;
    Truck1 t2("MAN", 6, 300.0, 10.0);
    Truck1 t3("Volvo", 5.0);
    Truck1 t4(t2);

    std::cout << "\n-- Вивід --\n";
    std::cout << "c2: "; c2.print();
    std::cout << "t2: "; t2.print();
    std::cout << "t3: "; t3.print();

    std::cout << "\n-- Перепризначення --\n";
    c2.setBrand("Honda");
    std::cout << "c2 після setBrand: "; c2.print();
    t2.setPayload(15.0);
    std::cout << "t2 після setPayload: "; t2.print();

    std::cout << "\n-- Поліморфізм (вказівник на базовий клас) --\n";
    Car1* ptr = &t2;
    ptr->print();

    std::cout << "\n-- Деструктори --\n";
}

void testTask2() {
    std::cout << "\n====== ЗАВДАННЯ 2: Engine + Car2 -> Truck2 ======\n\n";

    std::cout << "-- Конструктори --\n";
    Engine e1;
    Engine e2(200.0);
    Engine e3(e2);
    std::cout << "e2.power = " << e2.getPower() << "\n";

    Car2 car1;
    Car2 car2("BMW", 50000.0, 180.0);
    Car2 car3(car2);

    Truck2 tr1;
    Truck2 tr2("DAF", 120000.0, 400.0, 20.0);
    Truck2 tr3(tr2);

    std::cout << "\n-- Вивід --\n";
    std::cout << "car2: "; car2.print();
    std::cout << "tr2:  "; tr2.print();
    std::cout << "tr3 (копія tr2): "; tr3.print();

    std::cout << "\n-- Присвоєння --\n";
    car1 = car2;
    std::cout << "car1 після car1=car2: "; car1.print();

    std::cout << "\n-- Двигун через getEngine() --\n";
    std::cout << "tr2 потужність двигуна: " << tr2.getEngine().getPower() << " к.с.\n";

    std::cout << "\n-- Деструктори --\n";
}

void testTask3() {
    std::cout << "\n====== ЗАВДАННЯ 3: Furniture -> Table ======\n\n";

    std::cout << "-- Створення об'єктів --\n";
    Furniture f1("Дуб", 3500.0, "Коричневий");
    Table t1("Сосна", 2000.0, "Білий", 1.2, 0.8, 4);
    Table t2("Метал", 5000.0, "Чорний", 1.5, 0.9, 6);

    std::cout << "\n-- Вивід через << --\n";
    std::cout << "f1: " << f1 << "\n";
    std::cout << "t1: " << t1 << "\n";
    std::cout << "t2: " << t2 << "\n";

    std::cout << "\n-- Конструктор копіювання --\n";
    Table t3(t1);
    std::cout << "t3 (копія t1): " << t3 << "\n";

    std::cout << "\n-- Оператор присвоєння --\n";
    t3 = t2;
    std::cout << "t3 після t3=t2: " << t3 << "\n";

    std::cout << "\n-- Введення з клавіатури --\n";
    Table tInput;
    std::cout << "Введіть дані для столу:\n";
    std::cin >> tInput;
    std::cout << "Введений стіл: " << tInput << "\n";

    std::cout << "\n-- Поліморфізм --\n";
    Furniture* fp = &t1;
    std::cout << "Через вказівник Furniture*: " << *fp << "\n";
}

int main() {
    testTask1();
    testTask2();
    testTask3();
    return 0;
}
