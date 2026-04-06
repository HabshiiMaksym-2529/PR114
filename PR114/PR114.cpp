#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <limits>
#include <cstring>
#define NOMINMAX
#include <Windows.h>

using namespace std;

const int STR = 50;

struct Tovar
{
    char nazva[STR];
    char magaz[STR];
    double vartist;
    double kilkist;
    char odVymiru[STR];
};

int InputInt(const string& msg);
double InputDouble(const string& msg);
void InputText(const string& msg, char* dest, int size);
void InputTovar(Tovar& t);
double TotalPrice(const Tovar& t);

void CreateFile(const char* fname, int n);
void PrintFile(const char* fname);
void AddTovar(const char* fname);
void DeleteByIndex(const char* fname, int index);
void DeleteByName(const char* fname, const char* name);
void EditTovar(const char* fname, int index);

int GetRecordCount(const char* fname);
bool ReadTovarAt(const char* fname, int index, Tovar& t);
bool WriteTovarAt(const char* fname, int index, const Tovar& t);

void SortByShop(const char* fname);
void SortByTotalPrice(const char* fname);

void PrintByShop(const char* fname, const char* shop);
void PrintByPriceRange(const char* fname, double minPrice, double maxPrice);

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fname[260];
    cout << "Введіть ім'я бінарного файлу: ";
    cin.getline(fname, 260);

    int choice;
    do
    {
        cout << "\nМеню:\n";
        cout << "1 - Створити файл\n";
        cout << "2 - Вивести весь список\n";
        cout << "3 - Додати товар\n";
        cout << "4 - Вилучити товар за номером\n";
        cout << "5 - Вилучити товар за назвою\n";
        cout << "6 - Редагувати товар за номером\n";
        cout << "7 - Сортувати за назвою магазину\n";
        cout << "8 - Сортувати за загальною вартістю\n";
        cout << "9 - Вивести товари заданого магазину\n";
        cout << "10 - Вивести товари із заданого діапазону вартості\n";
        cout << "0 - Вихід\n";

        choice = InputInt("Ваш вибір: ");

        switch (choice)
        {
        case 1:
        {
            int n = InputInt("Введіть кількість товарів: ");
            while (n <= 0)
                n = InputInt("Кількість має бути > 0. Введіть ще раз: ");
            CreateFile(fname, n);
            break;
        }
        case 2:
            PrintFile(fname);
            break;
        case 3:
            AddTovar(fname);
            break;
        case 4:
        {
            int count = GetRecordCount(fname);
            if (count == 0)
                cout << "Файл порожній.\n";
            else
            {
                PrintFile(fname);
                int index = InputInt("Введіть номер товару для вилучення: ");
                DeleteByIndex(fname, index - 1);
            }
            break;
        }
        case 5:
        {
            int count = GetRecordCount(fname);
            if (count == 0)
                cout << "Файл порожній.\n";
            else
            {
                char name[STR];
                InputText("Введіть назву товару: ", name, STR);
                DeleteByName(fname, name);
            }
            break;
        }
        case 6:
        {
            int count = GetRecordCount(fname);
            if (count == 0)
                cout << "Файл порожній.\n";
            else
            {
                PrintFile(fname);
                int index = InputInt("Введіть номер товару для редагування: ");
                EditTovar(fname, index - 1);
            }
            break;
        }
        case 7:
            SortByShop(fname);
            break;
        case 8:
            SortByTotalPrice(fname);
            break;
        case 9:
        {
            int count = GetRecordCount(fname);
            if (count == 0)
                cout << "Файл порожній.\n";
            else
            {
                char shop[STR];
                InputText("Введіть назву магазину: ", shop, STR);
                PrintByShop(fname, shop);
            }
            break;
        }
        case 10:
        {
            int count = GetRecordCount(fname);
            if (count == 0)
                cout << "Файл порожній.\n";
            else
            {
                double minP = InputDouble("Введіть мінімальну вартість: ");
                double maxP = InputDouble("Введіть максимальну вартість: ");
                if (minP > maxP)
                {
                    double t = minP;
                    minP = maxP;
                    maxP = t;
                }
                PrintByPriceRange(fname, minP, maxP);
            }
            break;
        }
        case 0:
            break;
        default:
            cout << "Невірний пункт меню.\n";
        }
    } while (choice != 0);

    return 0;
}

int InputInt(const string& msg)
{
    int x;
    while (true)
    {
        cout << msg;
        cin >> x;
        if (!cin.fail())
        {
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            return x;
        }
        cout << "Помилка вводу. Спробуйте ще раз.\n";
        cin.clear();
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');
    }
}

double InputDouble(const string& msg)
{
    double x;
    while (true)
    {
        cout << msg;
        cin >> x;
        if (!cin.fail())
        {
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            return x;
        }
        cout << "Помилка вводу. Спробуйте ще раз.\n";
        cin.clear();
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');
    }
}

void InputText(const string& msg, char* dest, int size)
{
    string s;
    cout << msg;
    getline(cin, s);
    while (s.length() == 0)
    {
        cout << "Рядок не може бути порожнім. Введіть ще раз: ";
        getline(cin, s);
    }

    strncpy_s(dest, size, s.c_str(), _TRUNCATE);
}

void InputTovar(Tovar& t)
{
    InputText("Назва товару: ", t.nazva, STR);
    InputText("Назва магазину: ", t.magaz, STR);

    t.vartist = InputDouble("Вартість одиниці товару (грн): ");
    while (t.vartist < 0)
        t.vartist = InputDouble("Вартість не може бути від'ємною. Введіть ще раз: ");

    t.kilkist = InputDouble("Кількість: ");
    while (t.kilkist < 0)
        t.kilkist = InputDouble("Кількість не може бути від'ємною. Введіть ще раз: ");

    InputText("Одиниця вимірювання: ", t.odVymiru, STR);
}

double TotalPrice(const Tovar& t)
{
    return t.vartist * t.kilkist;
}

void CreateFile(const char* fname, int n)
{
    ofstream fout(fname, ios::binary | ios::trunc);
    Tovar t;
    for (int i = 0; i < n; i++)
    {
        cout << "\nТовар №" << i + 1 << ":\n";
        InputTovar(t);
        fout.write((char*)&t, sizeof(Tovar));
    }

    fout.close();
    cout << "Файл успішно створено.\n";
}

void PrintFile(const char* fname)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
    {
        cout << "Не вдалося відкрити файл.\n";
        return;
    }

    Tovar t;
    int i = 0;

    cout << "\n====================================================================================================================\n";
    cout << left
        << setw(5) << "№"
        << setw(25) << "Назва"
        << setw(20) << "Магазин"
        << setw(12) << "Ціна"
        << setw(12) << "Кількість"
        << setw(20) << "Од. вим."
        << setw(15) << "Заг. вартість"
        << endl;
    cout << "====================================================================================================================\n";

    while (fin.read((char*)&t, sizeof(Tovar)))
    {
        cout << left
            << setw(5) << ++i
            << setw(25) << t.nazva
            << setw(20) << t.magaz
            << setw(12) << fixed << setprecision(2) << t.vartist
            << setw(12) << t.kilkist
            << setw(20) << t.odVymiru
            << setw(15) << TotalPrice(t)
            << endl;
    }

    if (i == 0)
        cout << "Файл порожній.\n";

    fin.close();
}

void AddTovar(const char* fname)
{
    ofstream fout(fname, ios::binary | ios::app);
    if (!fout)
    {
        cout << "Не вдалося відкрити файл для дописування.\n";
        return;
    }

    Tovar t;
    InputTovar(t);
    fout.write((char*)&t, sizeof(Tovar));
    fout.close();

    cout << "Товар додано.\n";
}

int GetRecordCount(const char* fname)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
        return 0;

    fin.seekg(0, ios::end);
    int count = (int)(fin.tellg() / sizeof(Tovar));
    fin.close();
    return count;
}

bool ReadTovarAt(const char* fname, int index, Tovar& t)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
        return false;

    fin.seekg(index * sizeof(Tovar), ios::beg);
    bool ok = (bool)fin.read((char*)&t, sizeof(Tovar));
    fin.close();
    return ok;
}

bool WriteTovarAt(const char* fname, int index, const Tovar& t)
{
    fstream file(fname, ios::binary | ios::in | ios::out);
    if (!file)
        return false;

    file.seekp(index * sizeof(Tovar), ios::beg);
    file.write((char*)&t, sizeof(Tovar));
    bool ok = !file.fail();
    file.close();
    return ok;
}

void DeleteByIndex(const char* fname, int index)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
    {
        cout << "Не вдалося відкрити файл.\n";
        return;
    }

    int count = GetRecordCount(fname);
    if (index < 0 || index >= count)
    {
        cout << "Невірний номер запису.\n";
        fin.close();
        return;
    }

    ofstream fout("temp.dat", ios::binary | ios::trunc);
    Tovar t;
    int i = 0;
    while (fin.read((char*)&t, sizeof(Tovar)))
    {
        if (i != index)
            fout.write((char*)&t, sizeof(Tovar));
        i++;
    }

    fin.close();
    fout.close();

    remove(fname);
    rename("temp.dat", fname);

    cout << "Запис вилучено.\n";
}

void DeleteByName(const char* fname, const char* name)
{
    ifstream fin(fname, ios::binary);
    ofstream fout("temp.dat", ios::binary | ios::trunc);
   
    Tovar t;
    bool deleted = false;

    while (fin.read((char*)&t, sizeof(Tovar)))
    {
        if (!deleted && strcmp(t.nazva, name) == 0)
            deleted = true;
        else
            fout.write((char*)&t, sizeof(Tovar));
    }

    fin.close();
    fout.close();

    if (!deleted)
    {
        remove("temp.dat");
        cout << "Товар з такою назвою не знайдено.\n";
        return;
    }

    remove(fname);
    rename("temp.dat", fname);

    cout << "Запис вилучено.\n";
}

void EditTovar(const char* fname, int index)
{
    int count = GetRecordCount(fname);
    if (index < 0 || index >= count)
    {
        cout << "Невірний номер запису.\n";
        return;
    }

    Tovar t;
    cout << "Введіть нові дані товару:\n";
    InputTovar(t);

    if (WriteTovarAt(fname, index, t))
        cout << "Запис змінено.\n";
    else
        cout << "Не вдалося змінити запис.\n";
}

void SortByShop(const char* fname)
{
    int n = GetRecordCount(fname);
    Tovar a, b;
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            ReadTovarAt(fname, j, a);
            ReadTovarAt(fname, j + 1, b);

            if (strcmp(a.magaz, b.magaz) > 0)
            {
                WriteTovarAt(fname, j, b);
                WriteTovarAt(fname, j + 1, a);
            }
        }
    }

    cout << "Файл відсортовано за назвою магазину.\n";
}

void SortByTotalPrice(const char* fname)
{
    int n = GetRecordCount(fname);
    Tovar a, b;
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            ReadTovarAt(fname, j, a);
            ReadTovarAt(fname, j + 1, b);

            if (TotalPrice(a) > TotalPrice(b))
            {
                WriteTovarAt(fname, j, b);
                WriteTovarAt(fname, j + 1, a);
            }
        }
    }

    cout << "Файл відсортовано за загальною вартістю.\n";
}

void PrintByShop(const char* fname, const char* shop)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
    {
        cout << "Не вдалося відкрити файл.\n";
        return;
    }

    Tovar t;
    bool found = false;
    int i = 1;

    while (fin.read((char*)&t, sizeof(Tovar)))
    {
        if (strcmp(t.magaz, shop) == 0)
        {
            if (!found)
            {
                cout << "\nТовари магазину \"" << shop << "\":\n";
                cout << "-------------------------------------------------------------\n";
            }

            found = true;
            cout << i << ". " << t.nazva
                << " | ціна: " << fixed << setprecision(2) << t.vartist
                << " | кількість: " << t.kilkist
                << " | " << t.odVymiru
                << " | загальна вартість: " << TotalPrice(t)
                << endl;
        }
        i++;
    }
    fin.close();
}

void PrintByPriceRange(const char* fname, double minPrice, double maxPrice)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
    {
        cout << "Не вдалося відкрити файл.\n";
        return;
    }

    Tovar t;
    bool found = false;
    int i = 1;

    while (fin.read((char*)&t, sizeof(Tovar)))
    {
        if (t.vartist >= minPrice && t.vartist <= maxPrice)
        {
            if (!found)
            {
                cout << "\nТовари у діапазоні вартості [" << minPrice << "; " << maxPrice << "]:\n";
                cout << "--------------------------------------------------------------------------\n";
            }

            found = true;
            cout << i << ". " << t.nazva
                << " | магазин: " << t.magaz
                << " | ціна: " << fixed << setprecision(2) << t.vartist
                << " | кількість: " << t.kilkist
                << " | " << t.odVymiru
                << endl;
        }
        i++;
    }
    fin.close();
}