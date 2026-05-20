#include <cstring>
#include <iostream>
#include <vector>
#include <limits> //для использования numeric_limits<streamsize>::max() - максимальное значение для типа(сколько нужно игнорировать символов)

#ifdef _WIN32
#include <windows.h> //для русского текста
#endif

using namespace std;

//абстрактный базовый класс для генерации чисел
class StirlingGen
{
protected: //для доступа в наследниках
    int n, k; //кол-во элементов и циклов
    unsigned long long combinationsCount; //счётчик комбинаций

    virtual void print() = 0; //чистая виртуальная функция 
    virtual void back_track(int m) = 0; //рекурсия алгоритма перебора

    bool correctness() const //проверка корректности ввода n k
    {
        return (k >= 0 && k <= n && n > 0);
    }
    
public:
    StirlingGen(int n, int k) : n(n), k(k), combinationsCount(0) {} //конструктор инициализирует поля и обнуляет счётчик 
    virtual ~StirlingGen() {} //деструктор

    virtual void RunCode() = 0; //запуск генерации
    
    unsigned long long getCombCount() const  //геттер чтобы получить кол-во комбинаций(по сути не обязателен, но можно использовать)
    { 
        return combinationsCount; 
    }
    
    static unsigned long long calcul_Stirling1(int n, int k); //метод для вычисления чисел 1ого рода
    static unsigned long long calcul_Stirling2(int n, int k); //метод для вычисления чисел 2ого рода
};

unsigned long long StirlingGen::calcul_Stirling1(int n, int k) //реализация вычислений 1ого рода
{   //проверка случаев 
    if (k == 0 && n == 0) //0 элементов в 0 циклов = 1 перестановка
    {
        return 1;
    }
    if (k == 0 || n == 0) //либо элементов 0 либо циклов 0 - невозможно
    {
        return 0;
    }
    if (k > n) //циклов не может быть больше чем элементов
    {
        return 0;
    }
    //кэширование результатов
    //table[100][100] - таблица для хранения уже вычисленных значений(100 на всякий случай)
    static vector<vector<unsigned long long>> table(100,vector<unsigned long long>(100, 0)); //static - переменная создаётся один раз и сохраняет значение между вызовами
    static bool initialized = false; //флаг для понимания что таблица инициализированна
    
    //инициализация таблицы
    if (!initialized) 
    {
        table[0][0] = 1; //проверка случая
        initialized = true;
    }
    //если значение вычислено то возврат из кэша
    if (table[n][k] != 0) 
    {
        return table[n][k];
    }
    
    table[n][k] = calcul_Stirling1(n-1, k-1) + (n-1) * calcul_Stirling1(n-1, k); //реккурентная формула чисел стирлинга 1ого рода
    return table[n][k];
}

//реализация чисел 2ого рода
unsigned long long StirlingGen::calcul_Stirling2(int n, int k) 
{   //проверка как и в 1ом роде
    if (k == 0 && n == 0) 
    {
        return 1;
    }
    if (k == 0 || n == 0) 
    {
        return 0;
    }
    if (k > n) 
    {
        return 0;
    }
    //table как и в 1ом случае
    static vector<vector<unsigned long long>> table(100,vector<unsigned long long>(100, 0));
    static bool initialized = false;
    
    if (!initialized) 
    {
        table[0][0] = 1;
        initialized = true;
    }
    
    if (table[n][k] != 0) 
    {
        return table[n][k];
    }
    
    table[n][k] = calcul_Stirling2(n-1, k-1) + k * calcul_Stirling2(n-1, k);//рукурентная формула для чисел 2ого рода
    return table[n][k];
}

//класс для 1ого рода
class StirlingGen1 : public StirlingGen //наследник базового класса
{
private:
    vector<vector<int>> cycles_; //хранение текущей перестановки в виде цикла
    //пример: cycles_ = { {1,3}, {2,4} } означает два цикла: (1 3) и (2 4)
    
    //метод вывода
    void print() override //override - проверка переопределяемости виртуального метода
    {   //перебор всех циклов
        for (size_t i = 0; i < cycles_.size(); i++) 
        {
            const vector<int>& cycle = cycles_[i]; // ссылка на i-й цикл (без копирования)
            cout << "(";
            for (size_t j = 0; j < cycle.size(); j++) //перебор элементов внутри цикла
            {
                cout << cycle[j]; //вывод элемента
                if (j < cycle.size() - 1) //проверка если не последний элемент то пробел ставит
                {
                    cout << " ";
                }
            }
            cout << ")";
        }
        cout << endl;
    }
    
    void back_track(int m) override //рекурсивная генерация где m - текущий обрабатываемвый элемент
    {
        if (m > n) //если все элементы отработали
        {
            if (static_cast<int>(cycles_.size()) == k) //если кол-во циклов = нужно нам k то выводим и считаем
            {
                print();
                combinationsCount++;
            }
            return;
        }
        
        //вариант 1 - новый цикл с элементом m
        cycles_.push_back({m}); //добавляем новый цикл только с m
        back_track(m + 1); //обработка следующего элемента
        cycles_.pop_back(); //откат изменений
        
        //вариант 2 - вставляем m в существующий цикл
        for (size_t i = 0; i < cycles_.size(); i++) 
        {
            size_t cycleLength = cycles_[i].size(); //длина текущего цикла
            for (size_t pos = 0; pos < cycleLength; pos++) //вставка m на все позиции
            {   //вставляем m после позиции pos
                cycles_[i].insert(cycles_[i].begin() + pos + 1, m);
                back_track(m + 1); //рекурсивный вызов
                cycles_[i].erase(cycles_[i].begin() + pos + 1); //откат
            }
        }
    }
    
public:
    StirlingGen1(int n, int k) : StirlingGen(n, k) {} //конструктор вызывающий базовый
    
    void RunCode() override
    {
        if (!correctness()) //проверка на корректность
        {
            cout << "Ошибка: некорректные параметры n=" << n << ", k=" << k << endl;
            cout << "Должно быть: 0 <= k <= n, n > 0" << endl;
            return;
        }
        
        cycles_.clear(); //очистка предыдуших результатов
        combinationsCount = 0; //обнуление счётчика
        
        cout << "\n=== Числа Стирлинга 1-го рода ===" << endl;
        cout << "Перестановки " << n << " элементов с " << k << " циклами:\n" << endl;
        
        back_track(1); //перебор с элемента 1
        
        cout << "\nВсего перестановок: " << combinationsCount << endl;
        cout << "Теоретическое значение c(" << n << "," << k << ") = " << calcul_Stirling1(n, k) << endl;
    }
};

//класс для генерации 2ого рода
class StirlingGen2 : public StirlingGen
{
private:
    vector<vector<int>> blocks_; //хранение разбиений на блоки
    
    void print() override //метод вывода для разбиений
    {
        for (size_t i = 0; i < blocks_.size(); i++) 
        {
            const vector<int>& block = blocks_[i]; //ссылка на i-й блок
            cout << "{";
            for (size_t j = 0; j < block.size(); j++) 
            {
                cout << block[j];
                if (j < block.size() - 1) 
                {
                    cout << ",";
                }
            }
            cout << "}";
        }
        cout << endl;
    }
    
    void back_track(int m) override
    {
        if (m > n) 
        {
            if (static_cast<int>(blocks_.size()) == k) 
            {
                print();
                combinationsCount++;
            }
            return;
        }
        
        //вариант 1 - добавляем m в существующие блоки
        for (size_t i = 0; i < blocks_.size(); i++) 
        {
            blocks_[i].push_back(m);
            back_track(m + 1);
            blocks_[i].pop_back();
        }
        //вариант 2 - создаём новый блок с m (если ещё не достигли k блоков)
        if (static_cast<int>(blocks_.size()) < k) 
        {
            blocks_.push_back({m});
            back_track(m + 1);
            blocks_.pop_back();
        }
    }
    
public:
    StirlingGen2(int n, int k) : StirlingGen(n, k) {}
    
    void RunCode() override //аналогично как и в 1ом роде
    {
        if (!correctness()) 
        {
            cout << "Ошибка: некорректные параметры n=" << n << ", k=" << k << endl;
            cout << "Должно быть: 0 <= k <= n, n > 0" << endl;
            return;
        }
        
        blocks_.clear();
        combinationsCount = 0;
        
        cout << "\n=== Числа Стирлинга 2-го рода ===" << endl;
        cout << "Разбиения множества {1.." << n << "} на " << k << " блоков:\n" << endl;
        
        back_track(1);
        
        cout << "\nВсего разбиений: " << combinationsCount << endl;
        cout << "Теоретическое значение S(" << n << "," << k << ") = " << calcul_Stirling2(n, k) << endl;
    }
};

void clearInput() //функция чтобы прога жила(в случае если пользователь вместо чисел начнёт вводить символы)
{
    cin.clear(); //сброс флагов ошибок
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); //очистка буфера ввода(игнорируем максимально возможное количество символов)
}

void printHelp(char *program_name)
{
    cout << "Использование: "<< program_name << " [опции]\n";
    cout << "Опции:\n";
    cout << "  /?, /help                 Показать эту справку и выйти.\n";
    cout << "  /v, /version              Показать версию программы.\n";
    cout << "  /n           <число>      Количество элементов (целое от 1 до 15).\n";
    cout << "  /k           <число>      Количество циклов/блоков (целое от 1 до n).\n";
    cout << "  /t           <1|2|3>      Тип генерации:\n";
    cout << "                              1 - только числа 1-го рода,\n";
    cout << "                              2 - только числа 2-го рода,\n";
    cout << "                              3 - оба рода.\n";
}

void interactiveInput(int &n, int &k, int &choice)
{
    // Ввод n
    while (true) 
    {
        cout << "Введите n (количество элементов, 1..15): ";
        if (cin >> n && n >= 1 && n <= 15) 
        {
            break;
        }
        cout << "Ошибка! Введите целое число от 1 до 15." << endl;
        clearInput();
    }

    // Ввод k
    while (true) 
    {
        cout << "Введите k (количество циклов/блоков, 1.." << n << "): ";
        if (cin >> k && k >= 1 && k <= n) 
        {
            break;
        }
        cout << "Ошибка! Введите целое число от 1 до " << n << "." << endl;
        clearInput();
    }

    // Выбор режима
    cout << "\nВыберите режим:" << endl;
    cout << "1 - Числа Стирлинга 1-го рода (перестановки с циклами)" << endl;
    cout << "2 - Числа Стирлинга 2-го рода (разбиения множества)" << endl;
    cout << "3 - Оба режима" << endl;
    cout << "Ваш выбор: ";

    while (!(cin >> choice) || choice < 1 || choice > 3) 
    {
        cout << "Ошибка! Введите 1, 2 или 3: ";
        clearInput();
    }
}

bool parseArg(int argc, char **argv, int &n, int &k, int &choice)
{
    bool n_set = false, k_set = false, t_set = false;

    if (argc == 1)
    {
        return false;
    }

    // Цикл разбора аргументов (начинаем с 1, пропуская имя программы)
    for (int i = 1; i < argc; i++)
    {
        // Аргумент справки
        if (!strcmp(argv[i], "/?") || !strcmp(argv[i], "/help"))
        {
            printHelp(*argv);
            exit(1);
        }

        // Аргумент версии
        else if (!strcmp(argv[i], "/v") || !strcmp(argv[i], "/version"))
        {
            cout << "Генератор чисел Стирлинга версии 1.0\n";
            exit(1);
        }

        // Аргумент n
        else if (!strcmp(argv[i], "/n"))
        {
            if (i + 1 == argc) // нет следующего аргумента
            {
                cout << "Ошибка: не задан n. ";
                goto usage;
            }

            n = atoi(argv[++i]);
            if (n < 1 || n > 15)
            {
                cerr << "Ошибка: n должно быть от 1 до 15. ";
                goto usage;
            }
            n_set = true;
        }

        // Аргумент k
        else if (!strcmp(argv[i], "/k"))
        {
            if (i + 1 == argc)
            {
                cout << "Ошибка: не задан k. ";
                goto usage;
            }

            k = atoi(argv[++i]);
            if (k < 1)
            {
                cerr << "Ошибка: k должно быть >= 1. ";
                goto usage;
            }
            k_set = true;
        }

        // Аргумент type
        else if (!strcmp(argv[i], "/type") || !strcmp(argv[i], "/t"))
        {
            if (i + 1 == argc)
            {
                cout << "Ошибка: не задан t. ";
                goto usage;
            }

            choice = atoi(argv[++i]);
            if (choice < 1 || choice > 3)
            {
                cerr << "Ошибка: тип должен быть 1, 2 или 3. ";
                goto usage;
            }
            t_set = true;
        }

        else
        {
            cerr << "Неизвестный аргумент: " << argv[i] << ". ";
            goto usage;
        }
    }

    // Проверка, что три параметра заданы
    if (argc > 1)
    {
        if (!n_set || !k_set || !t_set)
        {
            cerr << "Ошибка: необходимо указать -n, -k и -t. ";
            goto usage;
        }
        if (k > n)
        {
            cerr << "Ошибка: k не может быть больше n. ";
            exit(1);
        }
    }

    return true;

usage:
    cout << "(используйте /? для справки)\n";
    exit(1);
}

void run(int n, int k, int choice)
{
    StirlingGen* generator1 = nullptr; //указатель на объект 1ого рода
    StirlingGen* generator2 = nullptr; //указатель на объект 2ого рода
    
    //если выбран 1 или 3 
    if (choice == 1 || choice == 3) 
    {
        generator1 = new StirlingGen1(n, k); //создание объекта в куче
        generator1->RunCode();
    }
    //если выбран 2 или 3
    if (choice == 2 || choice == 3) 
    {
        generator2 = new StirlingGen2(n, k);
        generator2->RunCode();
    }
    
    //освобождение памяти
    delete generator1;
    delete generator2;
    
    cout << "\nНажмите Enter для выхода...";
    cin.ignore();
    cin.get(); //ждёт нажатия Enter от польззователя
}

int main(int argc, char **argv) 
{
    //русский язык
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, "ru_RU.UTF-8");
#endif

    int n, k, choice; //choice - выбор режима

    if (!parseArg(argc, argv, n, k, choice))
    {
        interactiveInput(n, k, choice);
    }

    run(n, k, choice);
    return 0;
}
