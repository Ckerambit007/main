#include <iostream>
#include <windows.h>
#include "Dish.h"
#include "Table.h"
#include "Waiter.h"
#include <vector>
#include <utility>
using namespace std;

//void printByValue(Waiter w) {
//    w.print();
//}
//
//void printByConstRef(const Waiter& w) {
//    w.print();
//}
//
//Waiter createobject() {
//    Waiter temp(10, 12, 8, 4.9);
//    return temp;
//}

void describe(const Waiter& other) {
    cout << "Викликана const функція" << endl;
}

void describe(Waiter&& other) {
    cout << "Викликана unconst функція" << endl;
}

Waiter create(int id) {
    Waiter local(id);
    return local;
}

Waiter createBad(int id) {
    Waiter local(id);
    return std::move(local);
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    Dish ownertest(2, 6.3, 2500, false);
    Dish ownertestmove(move(ownertest));
    ownertest.print();
    ownertestmove.print();

    Table customertest(3, 95, 9, false);
    Table customertestmove(move(customertest));
    customertest.print();
    customertestmove.print();
    // std::move() лише змінює категорію виразу на rvalue, а стандартний move-конструктор
    // за замовчуванням копіює примітивні поля без їх обнулення, тому оригінал не змінився.
    cout << endl;

    Waiter a;
    a.setNote(42);
    Waiter b{ move(a) };

    a.print();
    a.getnote();
    a.isMovedFrom();
    b.print();
    b.getnote();
    b.isMovedFrom();
    //Значення id в об'єкті a залишилося тим самим, оскільки id є примітивним полем,
    //яке під час переміщення просто копіюється, а не переноситься.
    cout << endl;

    a.setNote(7);
    a.print();
    cout << endl;

    Waiter::resetCounters();
    const Waiter c;
    Waiter d{ move(c) };
    cout << Waiter::getCopyCount() << endl;
    cout << Waiter::getMoveCount() << endl;
    //Оскільки Move Constructor приймає тільки не константе r-value посилання, а Copy Construcor тільки константне до викликався саме він.
    //Move-конструктор приймає неконстантне посилання(ThirdClass&&), оскільки йому потрібно змінювати джерело (обнуляти вказівник), тому він не може прийняти const - об'єкт.
    cout << endl;

    Waiter obj;
    describe(obj); //Викличиться const оскільки obj l-value
    describe(Waiter{}); //Викличиться unconst оскільки тимчасовий об'єкт r-value
    describe(std::move(obj)); //Викличиться unconst оскільки за допомогою move ми перетворили obj на r-value
    Waiter::resetCounters();
    describe(create(2)); //Викличиться unconst оскільки функція повертає тимчасовий об'єкт, а він за замовчуванням r-value
    cout << endl;

    Waiter::resetCounters();
    create(3);
    cout << Waiter::getCopyCount() << endl;
    cout << Waiter::getMoveCount() << endl;
    Waiter::resetCounters();
    createBad(4);
    cout << Waiter::getCopyCount() << endl;
    cout << Waiter::getMoveCount() << endl;
    cout << endl;
    /*
     * РЕЗУЛЬТАТ:
     * Після create():    Copy = 0, Move = 0
     * Після createBad(): Copy = 0, Move = 1
     *
     * ПОПЕРЕДЖЕННЯ КОМПІЛЯТОРА ДЛЯ createBad:
     * "warning C26479: Don't use std::move to return a local variable (es.56)."
     *
     * ПОЯСНЕННЯ РІЗНИЦІ:
     * 1. У функції create() компілятор застосовує оптимізацію NRVO (Named Return Value Optimization —
     *    оптимізація повернення іменованого значення). Замість створення об'єкта у стеку функції
     *    та його подальшого переміщення в main(), компілятор конструює об'єкт local одразу в пам'яті,
     *    об'єкта в яку її буде передано. Тому не викликається ні конструктор копіювання, ні move-конструктор (0 і 0).
     * 2. У функції createBad() вираз return std::move(local) повертає вже не сам локальний об'єкт,
     *    а rvalue-посилання (ThirdClass&&). Через це стандарт C++ забороняє компілятору застосовувати NRVO,
     *    і програма змушена викликати move-конструктор для перенесення даних у майбутній об'єкт (Move = 1).
     */

    vector <Waiter> v;
    Waiter::resetCounters();
    v.reserve(5);
    for (int i = 0; i < 5; i++) {
        v.push_back(Waiter{ i });
    }
    cout << Waiter::getCopyCount() << endl;
    cout << Waiter::getMoveCount() << endl;

    Waiter::resetCounters();
    vector<Waiter> v2;
    v2.reserve(5);

    for (int i = 0; i < 5; ++i) {
        v2.emplace_back(i);
    }
    cout << Waiter::getCopyCount() << endl;
    cout << Waiter::getMoveCount() << endl;
    cout << endl;
    /*
    * ЗМІНА CAPACITY() ПІСЛЯ КОЖНОГО ДОДАВАННЯ (у компіляторі MSVC / Visual Studio):
    * 1-й елемент (i = 0): size = 1, capacity = 1  (1 переміщення: тимчасового об'єкта у вектор)
    * 2-й елемент (i = 1): size = 2, capacity = 2  (2 переміщення: 1 старий переїхав + 1 новий)
    * 3-й елемент (i = 2): size = 3, capacity = 3  (3 переміщення: 2 старих переїхали + 1 новий)
    * 4-й елемент (i = 3): size = 4, capacity = 4  (4 переміщення: 3 старих переїхали + 1 новий)
    * 5-й елемент (i = 4): size = 5, capacity = 6  (5 переміщень: 4 старих переїхали + 1 новий)
    */
    //РЕЗУЛЬТАТ ЛІЧИЛЬНИКІВ: Copy count = 0, Move count = 15. (noexcept)
    //РЕЗУЛЬТАТ ЛІЧИЛЬНИКІВ: Copy count = 10, Move count = 5.
    //Такий результат відбувся тому, що оскільки ми забрали слово noexcept в Move Constructor то vector не перевиділяв пам'ять для об'єктів які вже були записані в ньому, а копіював їх

    /*
    * 1. У Варіанті 1 (reserve(5) + push_back): Copy = 0, Move = 5.
    * Завдяки reserve(5) вектор одразу виділив пам'ять під усі 5 елементів, тому
    * реалокацій не відбувалося (зникли 10 зайвих переміщень). Залишилося лише 5
    * переміщень тимчасових об'єктів Waiter{i} у буфер вектора.
    *
    * 2. У Варіанті 2 (reserve(5) + emplace_back): Copy = 0, Move = 0.
    * Метод emplace_back(i) передає аргумент i напряму в конструктор Waiter і створює
    * об'єкт безпосередньо у виділеній комірці вектора (in-place). Тимчасовий об'єкт
    * взагалі не створюється, тому не викликається ні копіювання, ні переміщення.
    */

    Waiter::resetCounters();
    vector <Waiter> v3;
    Waiter obj1(10);
    v3.push_back(obj1);
    cout << Waiter::getCopyCount() << endl;
    cout << Waiter::getMoveCount() << endl;

    Waiter::resetCounters();
    Waiter obj2(20);
    v3.push_back(std::move(obj2));
    cout << Waiter::getCopyCount() << endl;
    cout << Waiter::getMoveCount() << endl;
    cout << endl;
    /*
    * 1. v.push_back(obj1): Copy = 1, Move = 0.
    * Оскільки obj1 є іменованим об'єктом (l-value), вектор не має права змінювати
    * його стан, тому викликається конструктор копіювання. Оригінал obj1 залишається
    * повністю валідним (isMovedFrom() == false).
    *
    * 2. v.push_back(std::move(obj2)): Copy = 0, Move = 1.
    * std::move(obj2) приводить об'єкт до r-value посилання, дозволяючи вектору
    * викликати move-конструктор і «забрати» ресурси. Новий елемент у векторі
    * створюється без копіювання, а obj2 переходить у стан moved-from (isMovedFrom() == true).
    */

    cout << "Початок" << endl;

    {
        vector <Waiter> v4;
        v4.reserve(3);
        v4.emplace_back(1);
        v4.emplace_back(2);
        v4.emplace_back(3);
        cout << "Середина" << endl;
    }
    
    cout << "Кінець" << endl;
    cout << endl;

    //Dish owner1;
    //Dish owner2(2, 3.4, 2500, true);
    //Dish owner3(4);
    //Dish owner4(-1, 5.5, 3125, false);
     
    //owner1.getid();
    //owner2.getprice();
    //owner3.getid();
    //owner4.getcalories();
    //owner1.print();
    //owner2.print();
    //owner3.print();
    //owner4.print();
    //cout << endl;

    //Table customer1;
    //Table customer2(6, 99, 10, false);
    //Table customer3(9);
    //Table customer4(5, 101, 13, true);

    //customer1.getid();
    //customer2.getnumber();
    //customer3.getid();
    //customer4.getseats();
    //customer1.print();
    //customer2.print();
    //customer3.print();
    //customer4.print();
    //cout << endl;

    //Waiter appraiser1;
    //Waiter appraiser2(4, 45, 15, 4.5);
    //Waiter appraiser3(5);
    //Waiter appraiser4(7, 51, 23, 4.9);

    //appraiser1.getid();
    //appraiser2.getexperience();
    //appraiser3.gettablesServed();
    //appraiser4.getrating();
    //appraiser1.print();
    //appraiser2.print();
    //appraiser3.print();
    //appraiser4.print();
    //cout << endl;

    //const Dish constDish(1, 250.5, 600, true);
    //constDish.getid();
    //constDish.getprice();
    //constDish.getcalories();
    //constDish.getvegeterian();
    //constDish.print();
    //constDish.hasSameId(owner1);
    //// constDish.setprice(300.0); // C2662: "void Dish::setprice(double)": невозможно преобразовать указатель "this" из "const Dish" в "Dish &"
    //cout << endl;

    //const Table constTable(6, 12, 4, true);
    //constTable.getid();
    //constTable.print();
    //constTable.hasSameId(customer1);
    //// constTable.setnumber(15); // C2662: "void Table::setnumber(int)": невозможно преобразовать указатель "this" из "const Table" в "Table &"
    //cout << endl;

    //const Waiter constWaiter(4, 10, 8, 4.7);
    //constWaiter.getid();
    //constWaiter.getexperience();
    //constWaiter.gettablesServed();
    //constWaiter.getrating();
    //constWaiter.getnote();
    //constWaiter.print();
    //constWaiter.hasSameId(appraiser1);
    //// constWaiter.setexperience(12); // C2662: "void Waiter::setexperience(int)": невозможно преобразовать указатель "this" из "const Waiter" в "Waiter &"
    //cout << endl;

    //Waiter Waitercopy{ appraiser2 };
    //Waitercopy.setNote(5);
    //appraiser2.print();
    //Waitercopy.print();
    //cout << endl;

    //Waiter* pointerappraiser = new Waiter(7, 13, 6, 4.8);
    //Waiter pointappraisercopy{ *pointerappraiser };
    //delete pointerappraiser;
    //pointappraisercopy.print();
    //cout << endl;

    //cout << "--- Передача за значенням ---" << endl;
    //printByValue(appraiser2);
    //cout << endl;

    //cout << "--- Передача за const посиланням ---" << endl;
    //printByConstRef(appraiser2);
    //cout << endl;

    //Waiter returnedWaiter = createobject();
    //returnedWaiter.print();
    //cout << endl;
    //// Замість того, щоб створювати локальний об'єкт temp, копіювати його у returnedWaiter і видаляти temp, компілятор одразу сконструював об'єкт у пам'яті змінної returnedWaiter, уникнувши зайвого копіювання.

    //cout << "Початок" << endl;

    //{
    //    Table t1(1, 5, 4, true);
    //    Waiter w1(1, 3, 10, 4.5);
    //}

    //cout << "Кінець" << endl;
    //cout << endl;

    //Dish* owner = new Dish(4, 6.7, 2900, false);
    //delete owner;

    return 0;

}