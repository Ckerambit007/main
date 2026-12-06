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

//void describe(const Waiter& other) {
//    cout << "Викликана const функція" << endl;
//}
//
//void describe(Waiter&& other) {
//    cout << "Викликана unconst функція" << endl;
//}
//
//Waiter create(int id) {
//    Waiter local(id);
//    return local;
//}
//
//Waiter createBad(int id) {
//    Waiter local(id);
//    return std::move(local);
//}

void bubbleSort(Dish arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j + 1] < arr[j]) {
                Dish temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int indexOf(const Dish arr[], int n, const Dish& x) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == x) {
            return i;
        }
    }
    return -1;
}

// Допоміжна функція для виведення масиву
void printArray(const Dish arr[], int n) {
    for (int i = 0; i < n; ++i) {
        std::cout << "[" << i << "] " << arr[i] << "\n";
    }
}

int bubbleSort(Waiter arr[], int n) {
    int swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j + 1] < arr[j]) {
                Waiter tmp{ std::move(arr[j]) };    // 1-ше переміщення (move constructor)
                arr[j] = std::move(arr[j + 1]);     // 2-ге переміщення (move assignment)
                arr[j + 1] = std::move(tmp);        // 3-тє переміщення (move assignment)
                swaps++;
            }
        }
    }
    return swaps;
}

void printArray(const Waiter arr[], int n) {
    for (int i = 0; i < n; i++) {
        std::cout << "[" << i << "] " << arr[i] << "\n";
    }
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    Dish a;
    Dish b(3, 45.43, 5, true);
    a = b;
    Dish c{ a };
    cout << a << "\n";
    cout << a << " | " << b << "\n";
    cout << endl;

    Dish d1(1, 50.0, 200, true);
    Dish d2(1, 50.0, 200, true);
    Dish d3(2, 50.0, 200, true);
    Dish d4(1, 75.0, 200, true);

    cout << "=== Рівні об'єкти (d1 і d2) ===\n";
    cout << "d1 == d2: " << (d1 == d2) << "\n";
    cout << "d1 != d2: " << (d1 != d2) << "\n";
    cout << "d1 < d2:  " << (d1 < d2) << "\n";

    cout << "\n=== Різні лише за id (d1 і d3) ===\n";
    cout << "d1 == d3: " << (d1 == d3) << "\n";
    cout << "d1 != d3: " << (d1 != d3) << "\n";
    cout << "d1 < d3:  " << (d1 < d3) << "\n";

    cout << "\n=== Різні за першим власним полем price (d1 і d4) ===\n";
    cout << "d1 == d4: " << (d1 == d4) << "\n";
    cout << "d1 != d4: " << (d1 != d4) << "\n";
    cout << "d1 < d4:  " << (d1 < d4) << "\n";

    cout << "\n=== Prefix та Postfix ++ ===\n";
    Dish a1(5, 10.0, 150, false);

    Dish x = ++a1;
    Dish y = a1++; 
    //Prefix: спочатку price у 'a1' стає 11.0, потім повертається оновлений 'a1', з якого копіюється 'x' (price = 11.0)
    //Оскільки об'єкт продовжує жити після завершення методу, його безпечно й швидко повернути за посиланням без створення дублікатів у пам'яті.
    //Postfix: спочатку створюється копія старого стану (price = 11.0), потім 'a1' збільшується до 12.0, а в 'y' записується стара копія (price = 11.0)
    //При виході з функції ця локальна змінна знищується, тому повернути на неї посилання не можна — воно вказуватиме в нікуди (Undefined Behavior). 
    //Через це старе значення повертається виключно за значенням (копією).


    // У підсумку: в 'x' та 'y' price однаковий (11.0), а в самого 'a1' вже 12.0.
    // Якби до цього не було ++a1, різниця між x = ++a1 (11.0) та y = a1++ (10.0) полягала б у тому,
    // що prefix повертає вже змінене значення, а postfix — значення ДО збільшення.
    cout << "x: " << x << "\n";
    cout << "y: " << y << "\n";
    cout << "a1: " << a1 << "\n";
    //Сучасний компілятор бачить, що локальна змінна temp всередині operator++(int) повертається назовні для ініціалізації y, тому він не створює проміжний 
    //тимчасовий об'єкт, а будує temp одразу в комірці пам'яті змінної y. Через це проміжний деструктор не викликається.
    cout << endl;

    cout << "\n=== Сортування і пошук (Dish) ===\n";
    Dish arr[] = {
        Dish{10, 120.5, 450, false},
        Dish{11, 45.0,  150, true},
        Dish{12, 85.0,  300, false},
        Dish{11, 45.0,  150, true},
        Dish{13, 210.0, 600, false},
        Dish{14, 30.0,  100, true}
    };
    int n = sizeof(arr) / sizeof(arr[0]);

    cout << "До сортування:\n";
    printArray(arr, n);

    bubbleSort(arr, n);

    cout << "\nПісля сортування (за price):\n";
    printArray(arr, n);

    Dish targetExist{ 11, 45.0, 150, true };
    int foundIdx = indexOf(arr, n, targetExist);
    cout << "\nПошук існуючого елемента (" << targetExist << "): індекс = " << foundIdx << "\n";

    Dish targetMissing{ 99, 45.0, 150, true };
    int missingIdx = indexOf(arr, n, targetMissing);
    cout << "Пошук відсутнього елемента (" << targetMissing << "): індекс = " << missingIdx << "\n";
    //Оператор < задає строгий порядок на множині об'єктів. Щоб вирішити, чи міняти сусідні елементи arr[j] та arr[j + 1] місцями, достатньо перевірити умову arr[j + 1] < arr[j].
    //оператор < у нашому класі порівнює лише перше власне поле (price), ігноруючи id, калорійність та вегетаріанський статус. 
    //Якби ми спробували перевірити рівність через !(a < b) && !(b < a), ми б отримали лише збіг за ціною, але не за всім об'єктом (наприклад, targetMissing з id = 99 та ціною 45.0 помилково вважався б рівним страві з id = 11). 
    //Пошук indexOf шукає повну ідентичність усіх полів, яку перевіряє саме operator==.
    cout << endl;

    cout << "\n=== Другий клас (Table): += та + ===\n";
    Table b1(1, 10, 4, true);
    cout << "Початковий b1: " << b1;

    b1 += 2;
    cout << "Після b1 += 2: " << b1;

    Table res1 = b1 + 5;
    Table res2 = 5 + b1;
    cout << "Результат b1 + 5: " << res1;
    cout << "Результат 5 + b1: " << res2;

    Table resChain = b1 + 1 + 2;
    cout << "Ланцюжок b1 + 1 + 2: " << resChain;
    // Обчислюється зліва направо: спочатку (b1 + 1) повертає тимчасовий Table,
    // потім до нього додається 2 -> (тимчасовий Table) + 2

    cout << "Контроль b1 після +: " << b1;
    //У записі 5 + b ліворуч стоїть примітивний тип int (5), а не Table. Компілятор шукав би виклик (5).operator+(b),
    //але вбудований тип int не є класом і не має методів, а дописати туди власний метод мова C++ не дозволяє.
    cout << endl;

    cout << "\n=== Третій клас (Waiter): Copy Assignment (глибоке копіювання) ===\n";
    Waiter a2{ 1 };
    Waiter b2{ 2 };

    a2.setNote(10);
    b2.setNote(20);

    Waiter::resetCounters();

    a2 = b2;

    b2.setNote(99);

    cout << "a2 (note має залишитись 20): " << a2 << endl;
    cout << "b2 (note змінився на 99): " << b2 << endl;
    cout << "copyCount: " << Waiter::getCopyCount() << endl;
    cout << "moveCount: " << Waiter::getMoveCount() << endl;
    cout << endl;

    Waiter c1{ 4 };
    c1.setNote(40);

    // 1. Переміщення з іменованого об'єкта через std::move(c1)
    // Викликається MOVE assignment (operator=(Waiter&&)), оскільки 'c1' не є const,
    // а std::move(c1) явно приводить l-value 'c1' до r-value посилання (Waiter&&).
    // Ресурс (вказівник note) забирається у 'c1', а сам 'c1' переходить у стан moved-from (nullptr).
    Waiter::resetCounters();
    a2 = std::move(c1);
    cout << "1) Після a2 = std::move(c):\n";
    cout << "   a2: " << a2 << "\n";
    cout << "   c1:  " << c1 << "\n";
    cout << "   c1.isMovedFrom(): " << c1.isMovedFrom() << ", !c: " << !c1 << "\n";
    cout << "   copyCount: " << Waiter::getCopyCount() << ", moveCount: " << Waiter::getMoveCount() << "\n\n";

    // 2. Переміщення з тимчасового об'єкта Waiter{3}
    // Викликається MOVE assignment (operator=(Waiter&&)), оскільки Waiter{3} — це безіменний
    // тимчасовий об'єкт (prvalue / r-value), який усе одно знищиться на крапці з комою ';',
    // тому компілятор автоматично застосовує переміщення без std::move.
    Waiter::resetCounters();
    a2 = Waiter{ 3 };
    cout << "2) Після a2 = Waiter{3}:\n";
    cout << "   a2: " << a2 << "\n";
    cout << "   copyCount: " << Waiter::getCopyCount() << ", moveCount: " << Waiter::getMoveCount() << "\n\n";

    // 3. Спроба переміщення з константного об'єкта const Waiter k{5}
    // Викликається COPY assignment (operator=(const Waiter&)), а не move!
    // Причина: 'k' має тип const Waiter, тому std::move(k) повертає 'const Waiter&&'.
    // Move-оператор приймає неконстантне 'Waiter&&' (бо має обнулити вказівник джерела),
    // тому не підходить. Натомість константне посилання 'const Waiter&' у copy-операторі
    // здатне прийняти const r-value, і компілятор тихо виконує глибоке копіювання.
    const Waiter k{ 5 };
    Waiter::resetCounters();
    a2 = std::move(k);
    cout << "3) Після a2 = std::move(k) [const]:\n";
    cout << "a2: " << a2 << "\n";
    cout << "copyCount: " << Waiter::getCopyCount() << ", moveCount: " << Waiter::getMoveCount() << "\n";
    cout << endl;

    a2.setNote(77);
    cout << "До самоприсвоєння a2: " << a2 << "\n";

    // 1. Копіююче самоприсвоєння
    // Без перевірки if (this == &rhs) return *this; у copy assignment відбулося б наступне:
    // спочатку оператор виконав би delete note; (звільнив би власну динамічну пам'ять a2),
    // а потім спробував би прочитати значення за вже звільненим вказівником *rhs.note
    // (оскільки rhs і this вказують на той самий об'єкт). Це призвело б до висячого
    // вказівника (dangling pointer), читання сміття з пам'яті або аварійного завершення програми (UB).
    a2 = a2;
    cout << "Після a2 = a2: " << a2 << "\n";

    // 2. Переміщуюче самоприсвоєння через псевдонім (щоб уникнути попередження компілятора -Wself-move)
    // Перевірка if (this == &rhs) return *this; у move assignment так само рятує об'єкт:
    // без неї оператор видалив би note, скопіював би свій же вказівник і обнулив би його (rhs.note = nullptr),
    // через що об'єкт a2 раптово втратив би свої дані і став порожнім.
    Waiter& alias = a2;
    a2 = std::move(alias);
    cout << "Після move(alias): " << a2 << "\n";
    cout << endl;

    Waiter c2{ 10 };
    c2.setNote(555);

    // Оператор '=' є правоасоціативним, тому вираз розгортається як: a2.operator=(b2.operator=(c2)).
    // Щоб результат внутрішнього виклику (b2 = c2) можна було передати як аргумент у зовнішній (a2 = ...),
    // operator= має повертати сам змінений об'єкт за посиланням (Waiter& — return *this).
    // Повернення за посиланням також уникає створення зайвої тимчасової копії на кожному кроці ланцюжка
    // (на відміну від void, який заборонив би ланцюжок, або повернення за значенням, яке викликало б зайве копіювання).
    a2 = b2 = c2;

    cout << "Після a2 = b2 = c2:\n";
    cout << "a2: " << a2 << "\n";
    cout << "b2: " << b2 << "\n";
    cout << "c2: " << c2 << "\n\n";

    Waiter src{ 20 };
    src.setNote(888);

    Waiter dst = std::move(src);
    cout << "Стан src після переміщення (moved-from): " << src << " (isMovedFrom: " << src.isMovedFrom() << ")\n";

    Waiter copyFromMovedCtor{ src };

    Waiter copyFromMovedAssign{ 30 };
    copyFromMovedAssign.setNote(123);
    copyFromMovedAssign = src;

    cout << "Копія конструктором (copyFromMovedCtor):  " << copyFromMovedCtor << "\n";
    cout << "Копія присвоєнням (copyFromMovedAssign): " << copyFromMovedAssign << "\n";
    cout << endl;

    Waiter waiters[] = {
        Waiter{3},
        Waiter{1},
        Waiter{2},
        Waiter{5},
        Waiter{4}
    };
    int wSize = sizeof(waiters) / sizeof(waiters[0]);

    for (int i = 0; i < wSize; i++) {
        waiters[i].setNote(waiters[i].getid() * 100);
    }

    cout << "До сортування:\n";
    printArray(waiters, wSize);

    Waiter::resetCounters();
    int swaps = bubbleSort(waiters, wSize);

    cout << "\nПісля сортування (за зростанням id):\n";
    printArray(waiters, wSize);

    cout << "\nКількість обмінів (swaps): " << swaps << "\n";
    cout << "moveCount: " << Waiter::getMoveCount() << " (очікується " << swaps * 3 << ")\n";
    cout << "copyCount: " << Waiter::getCopyCount() << " (очікується 0)\n";
    cout << endl;

    std::vector<Waiter> v;
    v.reserve(5);

    for (int i = 1; i <= 5; ++i) {
        Waiter temp{ i };
        temp.setNote(i * 10);
        v.push_back(std::move(temp));
    }

    Waiter::resetCounters();
    v.erase(v.begin());

    cout << "1) Після v.erase(v.begin()):\n";
    cout << "   moveCount: " << Waiter::getMoveCount() << " (очікується 4)\n";
    cout << "   copyCount: " << Waiter::getCopyCount() << " (очікується 0)\n";
    cout << "   Елементи у векторі (залишилось " << v.size() << "):\n";
    for (size_t i = 0; i < v.size(); ++i) {
        cout << "   [" << i << "] " << v[i] << "\n";
    }

    Waiter::resetCounters();
    v[0] = v[1];
    cout << "\n2) Після v[0] = v[1] (копіювання):\n";
    cout << "   copyCount: " << Waiter::getCopyCount() << ", moveCount: " << Waiter::getMoveCount() << "\n";

    Waiter::resetCounters();
    v[0] = std::move(v[1]);
    cout << "3) Після v[0] = std::move(v[1]) (переміщення):\n";
    cout << "   copyCount: " << Waiter::getCopyCount() << ", moveCount: " << Waiter::getMoveCount() << "\n";
    cout << "   Стан v[1] після переміщення: " << v[1] << " (isMovedFrom: " << v[1].isMovedFrom() << ")\n";

    //За правилом п'яти (Rule of 5), якщо в класі явно оголошено деструктор або операції копіювання, компілятор не генерує конструктор переміщення та переміщуюче присвоєння автоматично.
    //Функція std::move лише приводить об'єкт до r-value посилання (Waiter&&), але за відсутності move-версій методів компілятор під час розв'язання перевантаження безпечно прив'язує r-value до константного посилання (const Waiter&).
    //У результаті замість швидкого перехоплення вказівника note мовчки викликаються операції глибокого копіювання, що суттєво знижує продуктивність роботи з пам'яттю.
    //Пункт 8:
    //З move: copy - 4, move - 1; Без move: copy - 5, move - 0.

    //13 л/р
    
    //Dish ownertest(2, 6.3, 2500, false);
    //Dish ownertestmove(move(ownertest));
    //ownertest.print();
    //ownertestmove.print();

    //Table customertest(3, 95, 9, false);
    //Table customertestmove(move(customertest));
    //customertest.print();
    //customertestmove.print();
    //// std::move() лише змінює категорію виразу на rvalue, а стандартний move-конструктор
    //// за замовчуванням копіює примітивні поля без їх обнулення, тому оригінал не змінився.
    //cout << endl;

    //Waiter a;
    //a.setNote(42);
    //Waiter b{ move(a) };

    //a.print();
    //a.getnote();
    //a.isMovedFrom();
    //b.print();
    //b.getnote();
    //b.isMovedFrom();
    ////Значення id в об'єкті a залишилося тим самим, оскільки id є примітивним полем,
    ////яке під час переміщення просто копіюється, а не переноситься.
    //cout << endl;

    //a.setNote(7);
    //a.print();
    //cout << endl;

    //Waiter::resetCounters();
    //const Waiter c;
    //Waiter d{ move(c) };
    //cout << Waiter::getCopyCount() << endl;
    //cout << Waiter::getMoveCount() << endl;
    ////Оскільки Move Constructor приймає тільки не константе r-value посилання, а Copy Construcor тільки константне до викликався саме він.
    ////Move-конструктор приймає неконстантне посилання(ThirdClass&&), оскільки йому потрібно змінювати джерело (обнуляти вказівник), тому він не може прийняти const - об'єкт.
    //cout << endl;

    //Waiter obj;
    //describe(obj); //Викличиться const оскільки obj l-value
    //describe(Waiter{}); //Викличиться unconst оскільки тимчасовий об'єкт r-value
    //describe(std::move(obj)); //Викличиться unconst оскільки за допомогою move ми перетворили obj на r-value
    //Waiter::resetCounters();
    //describe(create(2)); //Викличиться unconst оскільки функція повертає тимчасовий об'єкт, а він за замовчуванням r-value
    //cout << endl;

    //Waiter::resetCounters();
    //create(3);
    //cout << Waiter::getCopyCount() << endl;
    //cout << Waiter::getMoveCount() << endl;
    //Waiter::resetCounters();
    //createBad(4);
    //cout << Waiter::getCopyCount() << endl;
    //cout << Waiter::getMoveCount() << endl;
    //cout << endl;
    ///*
    // * РЕЗУЛЬТАТ:
    // * Після create():    Copy = 0, Move = 0
    // * Після createBad(): Copy = 0, Move = 1
    // *
    // * ПОПЕРЕДЖЕННЯ КОМПІЛЯТОРА ДЛЯ createBad:
    // * "warning C26479: Don't use std::move to return a local variable (es.56)."
    // *
    // * ПОЯСНЕННЯ РІЗНИЦІ:
    // * 1. У функції create() компілятор застосовує оптимізацію NRVO (Named Return Value Optimization —
    // *    оптимізація повернення іменованого значення). Замість створення об'єкта у стеку функції
    // *    та його подальшого переміщення в main(), компілятор конструює об'єкт local одразу в пам'яті,
    // *    об'єкта в яку її буде передано. Тому не викликається ні конструктор копіювання, ні move-конструктор (0 і 0).
    // * 2. У функції createBad() вираз return std::move(local) повертає вже не сам локальний об'єкт,
    // *    а rvalue-посилання (ThirdClass&&). Через це стандарт C++ забороняє компілятору застосовувати NRVO,
    // *    і програма змушена викликати move-конструктор для перенесення даних у майбутній об'єкт (Move = 1).
    // */

    //vector <Waiter> v;
    //Waiter::resetCounters();
    //v.reserve(5);
    //for (int i = 0; i < 5; i++) {
    //    v.push_back(Waiter{ i });
    //}
    //cout << Waiter::getCopyCount() << endl;
    //cout << Waiter::getMoveCount() << endl;

    //Waiter::resetCounters();
    //vector<Waiter> v2;
    //v2.reserve(5);

    //for (int i = 0; i < 5; ++i) {
    //    v2.emplace_back(i);
    //}
    //cout << Waiter::getCopyCount() << endl;
    //cout << Waiter::getMoveCount() << endl;
    //cout << endl;
    ///*
    //* ЗМІНА CAPACITY() ПІСЛЯ КОЖНОГО ДОДАВАННЯ (у компіляторі MSVC / Visual Studio):
    //* 1-й елемент (i = 0): size = 1, capacity = 1  (1 переміщення: тимчасового об'єкта у вектор)
    //* 2-й елемент (i = 1): size = 2, capacity = 2  (2 переміщення: 1 старий переїхав + 1 новий)
    //* 3-й елемент (i = 2): size = 3, capacity = 3  (3 переміщення: 2 старих переїхали + 1 новий)
    //* 4-й елемент (i = 3): size = 4, capacity = 4  (4 переміщення: 3 старих переїхали + 1 новий)
    //* 5-й елемент (i = 4): size = 5, capacity = 6  (5 переміщень: 4 старих переїхали + 1 новий)
    //*/
    ////РЕЗУЛЬТАТ ЛІЧИЛЬНИКІВ: Copy count = 0, Move count = 15. (noexcept)
    ////РЕЗУЛЬТАТ ЛІЧИЛЬНИКІВ: Copy count = 10, Move count = 5.
    ////Такий результат відбувся тому, що оскільки ми забрали слово noexcept в Move Constructor то vector не перевиділяв пам'ять для об'єктів які вже були записані в ньому, а копіював їх

    ///*
    //* 1. У Варіанті 1 (reserve(5) + push_back): Copy = 0, Move = 5.
    //* Завдяки reserve(5) вектор одразу виділив пам'ять під усі 5 елементів, тому
    //* реалокацій не відбувалося (зникли 10 зайвих переміщень). Залишилося лише 5
    //* переміщень тимчасових об'єктів Waiter{i} у буфер вектора.
    //*
    //* 2. У Варіанті 2 (reserve(5) + emplace_back): Copy = 0, Move = 0.
    //* Метод emplace_back(i) передає аргумент i напряму в конструктор Waiter і створює
    //* об'єкт безпосередньо у виділеній комірці вектора (in-place). Тимчасовий об'єкт
    //* взагалі не створюється, тому не викликається ні копіювання, ні переміщення.
    //*/

    //Waiter::resetCounters();
    //vector <Waiter> v3;
    //Waiter obj1(10);
    //v3.push_back(obj1);
    //cout << Waiter::getCopyCount() << endl;
    //cout << Waiter::getMoveCount() << endl;

    //Waiter::resetCounters();
    //Waiter obj2(20);
    //v3.push_back(std::move(obj2));
    //cout << Waiter::getCopyCount() << endl;
    //cout << Waiter::getMoveCount() << endl;
    //cout << endl;
    ///*
    //* 1. v.push_back(obj1): Copy = 1, Move = 0.
    //* Оскільки obj1 є іменованим об'єктом (l-value), вектор не має права змінювати
    //* його стан, тому викликається конструктор копіювання. Оригінал obj1 залишається
    //* повністю валідним (isMovedFrom() == false).
    //*
    //* 2. v.push_back(std::move(obj2)): Copy = 0, Move = 1.
    //* std::move(obj2) приводить об'єкт до r-value посилання, дозволяючи вектору
    //* викликати move-конструктор і «забрати» ресурси. Новий елемент у векторі
    //* створюється без копіювання, а obj2 переходить у стан moved-from (isMovedFrom() == true).
    //*/

    //cout << "Початок" << endl;

    //{
    //    vector <Waiter> v4;
    //    v4.reserve(3);
    //    v4.emplace_back(1);
    //    v4.emplace_back(2);
    //    v4.emplace_back(3);
    //    cout << "Середина" << endl;
    //}
    //
    //cout << "Кінець" << endl;
    //cout << endl;

    //12 л/р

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