#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Безопасный ввод целого числа в заданном диапазоне
int readInt(const string& prompt, int minVal, int maxVal) {
    string line;
    int value = 0;
    while (true) {
        cout << prompt;
        getline(cin, line);
        try {
            size_t pos = 0;
            value = stoi(line, &pos);
            if (pos != line.size() or value < minVal or value > maxVal) {
                cout << "Ошибка ввода! Введите число от " << minVal << " до " << maxVal << ".\n";
            }
            else {
                return value;
            }
        }
        catch (...) {
            cout << "Ошибка ввода! Введите корректное целое число.\n";
        }
    }
}

// Пауза перед возвратом в меню
void waitForEnter() {
    cout << "\nНажмите Enter для продолжения...";
    string dummy;
    getline(cin, dummy);
}

// ==========================================
// 1. Класс Автомобиль
// ==========================================
class Car {
private:
    string model;         // Марка и модель
    string licensePlate;  // Госномер
    string type;          // Тип (Грузовой, Пассажирский, Рефрижератор)
    int maxPayload;       // Грузоподъемность (кг) или вместимость
    bool isOperational;   // Исправность

public:
    Car(string model = "", string plate = "", string type = "", int payload = 0, bool operational = true)
        : model(model), licensePlate(plate), type(type), maxPayload(payload), isOperational(operational) {
    }

    string getModel() const { return model; }
    string getLicensePlate() const { return licensePlate; }
    string getType() const { return type; }
    int getMaxPayload() const { return maxPayload; }
    bool getOperational() const { return isOperational; }

    void setOperational(bool status) { isOperational = status; }

    string getInfo() const {
        return model + " [" + licensePlate + "] | Тип: " + type +
            " | Грузоподъемность: " + to_string(maxPayload) + " кг | Состояние: " +
            (isOperational ? "Исправен" : "Требует ремонта");
    }
};

// ==========================================
// 2. Базовый класс Человек
// ==========================================
class Person {
protected:
    string fullName;

public:
    Person(string name = "") : fullName(name) {}
    virtual ~Person() = default;

    string getFullName() const { return fullName; }
};

// ==========================================
// 3. Класс Водитель (с закрепленным авто)
// ==========================================
class Driver : public Person {
private:
    int id;
    int experienceYears;
    Car car;        // Автомобиль закреплен за водителем (композиция)
    bool isBusy;    // Находится ли водитель в рейсе

public:
    Driver(int id, string name, int exp, const Car& assignedCar)
        : Person(name), id(id), experienceYears(exp), car(assignedCar), isBusy(false) {
    }

    int getId() const { return id; }
    int getExperience() const { return experienceYears; }
    bool getBusy() const { return isBusy; }
    void setBusy(bool status) { isBusy = status; }

    // Доступ к закрепленному автомобилю
    Car& getCar() { return car; }
    const Car& getCar() const { return car; }

    void printShort(int index) const {
        cout << index << ". " << fullName << " (стаж: " << experienceYears << " лет) | Статус: "
            << (isBusy ? "В рейсе" : "Свободен") << "\n"
            << "   Закрепленное авто: " << car.getInfo() << "\n";
    }
};

// ==========================================
// 4. Класс Заявка на рейс
// ==========================================
class Request {
private:
    int id;
    string route;         // Маршрут (откуда - куда)
    string requiredType;  // Требуемый тип авто
    int cargoWeight;      // Вес груза (кг)
    bool isAssigned;      // Назначена ли на рейс

public:
    Request(int id, string route, string reqType, int weight)
        : id(id), route(route), requiredType(reqType), cargoWeight(weight), isAssigned(false) {
    }

    int getId() const { return id; }
    string getRoute() const { return route; }
    string getRequiredType() const { return requiredType; }
    int getCargoWeight() const { return cargoWeight; }
    bool getAssigned() const { return isAssigned; }

    void setAssigned(bool status) { isAssigned = status; }

    void printInfo(int index) const {
        cout << index << ".Заявка #" << id << " | Маршрут: " << route
            << " | Требуемый тип: " << requiredType
            << " | Вес: " << cargoWeight << " кг | Статус: "
            << (isAssigned ? "В работе / Выполнена" : "Ожидает назначения") << "\n";
    }
};

// ==========================================
// 5. Класс Рейс
// ==========================================
class Trip {
private:
    int id;
    int requestIndex;     // Индекс заявки
    int driverIndex;      // Индекс водителя (вместе с его авто)
    bool isCompleted;     // Отметка о выполнении
    string driverReport;  // Отметка водителя о состоянии авто после рейса

public:
    Trip(int id, int reqIdx, int drvIdx)
        : id(id), requestIndex(reqIdx), driverIndex(drvIdx),
        isCompleted(false), driverReport("Рейс еще выполняется") {
    }

    int getId() const { return id; }
    int getRequestIndex() const { return requestIndex; }
    int getDriverIndex() const { return driverIndex; }
    bool getCompleted() const { return isCompleted; }
    string getDriverReport() const { return driverReport; }

    void completeTrip(const string& report) {
        isCompleted = true;
        driverReport = report;
    }
};

// ==========================================
// 6. Управляющий класс Автобаза (Диспетчер)
// ==========================================
class AutoBase {
private:
    vector<Driver> drivers;
    vector<Request> requests;
    vector<Trip> trips;

    // Выбор типа автомобиля из фиксированного списка
    string chooseCarType() const {
        cout << "Выберите тип автомобиля:\n"
            << "  1 - Грузовой\n"
            << "  2 - Рефрижератор\n"
            << "  3 - Пассажирский\n";
        int choice = readInt("Ваш выбор: ", 1, 3);
        if (choice == 1) return "Грузовой";
        if (choice == 2) return "Рефрижератор";
        return "Пассажирский";
    }
public:
    AutoBase() {
        // Предзаполненные данные для быстрого старта
        drivers.emplace_back(1, "Иванов Иван Иванович", 8,
            Car("МАЗ-5440", "1234 AB-7", "Грузовой", 10000, true));
        drivers.emplace_back(2, "Петров Петр Сергеевич", 5,
            Car("ГАЗель Next", "5678 CD-7", "Рефрижератор", 1500, true));
        drivers.emplace_back(3, "Сидоров Алексей Олегович", 12,
            Car("Mercedes Sprinter", "9012 EF-7", "Пассажирский", 1200, true));
        drivers.emplace_back(4, "Козлов Дмитрий Андреевич", 3,
            Car("КАМАЗ-65115", "3456 GH-7", "Грузовой", 15000, false)); // Сломан для примера

        requests.emplace_back(101, "Минск - Гомель", "Грузовой", 8000);
        requests.emplace_back(102, "Минск - Брест", "Рефрижератор", 1200);
        requests.emplace_back(103, "Минск - Гродно", "Пассажирский", 900);
    }

    // 1. Просмотр и выбор водителя (вместе с его авто)
    void viewAndSelectDriver() {
        cout << "\n=== ВОДИТЕЛИ И ЗАКРЕПЛЕННЫЕ АВТОМОБИЛИ ===\n";
        if (drivers.empty()) {
            cout << "Список водителей пуст.\n";
            return;
        }
        for (size_t i = 0; i < drivers.size(); ++i) {
            drivers[i].printShort(static_cast<int>(i + 1));
        }

        int choice = readInt("\nВыберите номер водителя для управления его авто (0 - назад): ",
            0, static_cast<int>(drivers.size()));
        if (choice == 0) return;

        Driver& drv = drivers[choice - 1];
        cout << "\nВыбран водитель: " << drv.getFullName() << "\n";
        cout << "Автомобиль: " << drv.getCar().getInfo() << "\n";

        cout << "\nДействия:\n"
            << "  1 - Изменить состояние автомобиля (Исправен / Ремонт)\n"
            << "  0 - Назад\n";
        int action = readInt("Ваш выбор: ", 0, 1);
        if (action == 1) {
            if (drv.getBusy()) {
                cout << "Нельзя менять состояние: водитель сейчас находится в рейсе!\n";
            }
            else {
                bool newState = !drv.getCar().getOperational();
                drv.getCar().setOperational(newState);
                cout << "Состояние авто обновлено: "
                    << (newState ? "Исправен" : "Требует ремонта") << ".\n";
            }
        }
    }

    // 2. Добавление нового водителя и закрепление за ним машины
    void addDriverWithCar() {
        cout << "\n=== ДОБАВЛЕНИЕ ВОДИТЕЛЯ И АВТОМОБИЛЯ ===\n";
        string name, model, plate;
        cout << "Введите ФИО водителя: ";
        getline(cin, name);
        int exp = readInt("Введите стаж водителя (лет): ", 0, 60);cout << "Введите марку и модель автомобиля: ";
        getline(cin, model);
        cout << "Введите госномер автомобиля: ";
        getline(cin, plate);
        string type = chooseCarType();
        int payload = readInt("Введите грузоподъемность (кг): ", 100, 50000);

        int newId = static_cast<int>(drivers.size()) + 1;
        drivers.emplace_back(newId, name, exp, Car(model, plate, type, payload, true));
        cout << "Водитель и закрепленный за ним автомобиль успешно добавлены!\n";
    }

    // 3. Просмотр и добавление заявок
    void manageRequests() {
        cout << "\n=== ЗАЯВКИ НА РЕЙСЫ ===\n";
        if (requests.empty()) {
            cout << "Заявок нет.\n";
        }
        else {
            for (size_t i = 0; i < requests.size(); ++i) {
                requests[i].printInfo(static_cast<int>(i + 1));
            }
        }

        cout << "\nДействия:\n"
            << "  1 - Добавить новую заявку\n"
            << "  0 - Назад\n";
        int choice = readInt("Ваш выбор: ", 0, 1);
        if (choice == 1) {
            string route;
            cout << "Введите маршрут (например, Минск - Витебск): ";
            getline(cin, route);
            string type = chooseCarType();
            int weight = readInt("Введите вес груза (кг): ", 50, 50000);

            int newId = 101 + static_cast<int>(requests.size());
            requests.emplace_back(newId, route, type, weight);
            cout << "Заявка #" << newId << " успешно создана!\n";
        }
    }

    // 4. Диспетчер: распределение заявки на рейс (выбор заявки + выбор водителя с авто)
    void assignTrip() {
        cout << "\n=== НАЗНАЧЕНИЕ РЕЙСА (ДИСПЕТЧЕР) ===\n";

        // Собираем индексы нераспределенных заявок
        vector<int> freeReqIndices;
        for (size_t i = 0; i < requests.size(); ++i) {
            if (!requests[i].getAssigned()) {
                freeReqIndices.push_back(static_cast<int>(i));
            }
        }

        if (freeReqIndices.empty()) {
            cout << "Нет свободных заявок для распределения.\n";
            return;
        }

        cout << "Доступные заявки:\n";
        for (size_t i = 0; i < freeReqIndices.size(); ++i) {
            requests[freeReqIndices[i]].printInfo(static_cast<int>(i + 1));
        }

        int reqChoice = readInt("\nВыберите номер заявки (0 - отмена): ",
            0, static_cast<int>(freeReqIndices.size()));
        if (reqChoice == 0) return;

        int reqIdx = freeReqIndices[reqChoice - 1];
        Request& selectedReq = requests[reqIdx];

        cout << "\nВыбрана заявка #" << selectedReq.getId()
            << " (" << selectedReq.getRoute() << ", требуется: "
            << selectedReq.getRequiredType() << ", " << selectedReq.getCargoWeight() << " кг).\n";

        cout << "\nВыберите водителя (автомобиль выбирается вместе с водителем):\n";
        for (size_t i = 0; i < drivers.size(); ++i) {
            drivers[i].printShort(static_cast<int>(i + 1));
        }

        int drvChoice = readInt("\nВведите номер водителя (0 - отмена): ",
            0, static_cast<int>(drivers.size()));
        if (drvChoice == 0) return;

        int drvIdx = drvChoice - 1;
        Driver& selectedDrv = drivers[drvIdx];
        const Car& car = selectedDrv.getCar();

        // Проверка условий предметной области (вариант 6)
        if (selectedDrv.getBusy()) {
            cout << "Отказ: водитель " << selectedDrv.getFullName() << " уже находится в рейсе!\n";
            return;
        }
        if (!car.getOperational()) {
            cout << "Отказ: автомобиль " << car.getModel() << " неисправен и не может выйти в рейс!\n";
            return;
        }
        if (car.getType() != selectedReq.getRequiredType()) {
            cout << "Отказ: тип автомобиля (" << car.getType()
                << ") не соответствует заявке (" << selectedReq.getRequiredType() << ")!\n";
            return;
        }
        if (car.getMaxPayload() < selectedReq.getCargoWeight()) {
            cout << "Отказ: грузоподъемность автомобиля (" << car.getMaxPayload()
                << " кг) меньше веса груза (" << selectedReq.getCargoWeight() << " кг)!\n";
            return;
        }

        // Создание рейса
        int newTripId = static_cast<int>(trips.size()) + 1;
        trips.emplace_back(newTripId, reqIdx, drvIdx);
        selectedReq.setAssigned(true);
        selectedDrv.setBusy(true);cout << "\nРейс #" << newTripId << " успешно сформирован!\n"
            << "Водитель: " << selectedDrv.getFullName() << "\n"
            << "Автомобиль: " << car.getModel() << " [" << car.getLicensePlate() << "]\n"
            << "Маршрут: " << selectedReq.getRoute() << "\n";
    }

    // 5. Водитель: отметка о выполнении рейса и состоянии автомобиля
    void completeTripMenu() {
        cout << "\n=== ОТМЕТКА О ВЫПОЛНЕНИИ РЕЙСА (ВОДИТЕЛЬ) ===\n";

        vector<int> activeTripIndices;
        for (size_t i = 0; i < trips.size(); ++i) {
            if (!trips[i].getCompleted()) {
                activeTripIndices.push_back(static_cast<int>(i));
            }
        }

        if (activeTripIndices.empty()) {
            cout << "Нет активных рейсов.\n";
            return;
        }

        cout << "Активные рейсы:\n";
        for (size_t i = 0; i < activeTripIndices.size(); ++i) {
            const Trip& t = trips[activeTripIndices[i]];
            const Request& r = requests[t.getRequestIndex()];
            const Driver& d = drivers[t.getDriverIndex()];
            cout << (i + 1) << ". Рейс #" << t.getId()
                << " | Маршрут: " << r.getRoute()
                << " | Водитель: " << d.getFullName()
                << " | Авто: " << d.getCar().getModel() << "\n";
        }

        int choice = readInt("\nВыберите номер рейса для завершения (0 - отмена): ",
            0, static_cast<int>(activeTripIndices.size()));
        if (choice == 0) return;

        Trip& trip = trips[activeTripIndices[choice - 1]];
        Driver& drv = drivers[trip.getDriverIndex()];

        cout << "\nОцените состояние автомобиля " << drv.getCar().getModel()
            << " после рейса:\n"
            << "  1 - Исправен\n"
            << "  2 - Требует ремонта (обнаружена поломка)\n";
        int stateChoice = readInt("Ваш выбор: ", 1, 2);

        bool operational = (stateChoice == 1);
        drv.getCar().setOperational(operational);
        drv.setBusy(false);

        string report = operational ? "Автомобиль исправен" : "Обнаружена неисправность, нужен ремонт";
        trip.completeTrip(report);

        cout << "\nРейс #" << trip.getId() << " отмечен как выполненный!\n"
            << "Водитель " << drv.getFullName() << " свободен. Отметка по авто: " << report << ".\n";
    }

    // 6. Просмотр всех рейсов с возможностью выбора конкретного
    void viewAllTrips() const {
        cout << "\n=== СПИСОК ВСЕХ РЕЙСОВ ===\n";
        if (trips.empty()) {
            cout << "Рейсов пока нет.\n";
            return;
        }

        for (size_t i = 0; i < trips.size(); ++i) {
            const Trip& t = trips[i];
            const Request& r = requests[t.getRequestIndex()];
            const Driver& d = drivers[t.getDriverIndex()];
            cout << (i + 1) << ". Рейс #" << t.getId()
                << " | " << r.getRoute()
                << " | Водитель: " << d.getFullName()
                << " | Статус: " << (t.getCompleted() ? "Выполнен" : "В пути") << "\n";
        }

        int choice = readInt("\nВыберите номер рейса для подробной информации (0 - назад): ",
            0, static_cast<int>(trips.size()));
        if (choice == 0) return;

        const Trip& t = trips[choice - 1];
        const Request& r = requests[t.getRequestIndex()];
        const Driver& d = drivers[t.getDriverIndex()];

        cout << "\n--- Подробности по рейсу #" << t.getId() << " ---\n"
            << "Маршрут:      " << r.getRoute() << "\n"
            << "Груз:         " << r.getCargoWeight() << " кг (" << r.getRequiredType() << ")\n"
            << "Водитель:     " << d.getFullName() << "\n"
            << "Автомобиль:   " << d.getCar().getInfo() << "\n"
            << "Статус рейса: " << (t.getCompleted() ? "Выполнен" : "В пути") << "\n"
            << "Отметка:      " << t.getDriverReport() << "\n";
    }
};

// ==========================================
// Главная функция с интерактивным меню
// ==========================================
int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif

    AutoBase autoBase;
    int selectItem = -1;

    while (selectItem != 0) {
        cout << "\n=============================================\n";
        cout << "        СИСТЕМА УПРАВЛЕНИЯ АВТОБАЗОЙ         \n";cout << "=============================================\n";
        cout << "1 - Водители и их автомобили (просмотр / выбор / ремонт)\n";
        cout << "2 - Добавить водителя с закрепленным автомобилем\n";
        cout << "3 - Заявки на рейсы (просмотр / добавление)\n";
        cout << "4 - Назначить рейс (Диспетчер: выбор заявки и водителя)\n";
        cout << "5 - Завершить рейс и отметить состояние авто (Водитель)\n";
        cout << "6 - Список рейсов (просмотр и выбор деталей)\n";
        cout << "0 - Выход\n";
        cout << "---------------------------------------------\n";

        selectItem = readInt("Выберите пункт меню: ", 0, 6);

        switch (selectItem) {
        case 1:
            autoBase.viewAndSelectDriver();
            waitForEnter();
            break;
        case 2:
            autoBase.addDriverWithCar();
            waitForEnter();
            break;
        case 3:
            autoBase.manageRequests();
            waitForEnter();
            break;
        case 4:
            autoBase.assignTrip();
            waitForEnter();
            break;
        case 5:
            autoBase.completeTripMenu();
            waitForEnter();
            break;
        case 6:
            autoBase.viewAllTrips();
            waitForEnter();
            break;
        case 0:
            cout << "Завершение работы программы.\n";
            break;
        }
    }

    return 0;
}