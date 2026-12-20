#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

enum Specialty { CS, INFORMATICS, MATH_ECON, PHYS_INF, LABOR };

struct Student
{
    char prizv[30];
    int kurs;
    Specialty spec;
    int physics;
    int math;
    union
    {
        int programming;
        int numerical_methods;
        int pedagogy;
    };
};

struct Index
{
    int pos;
    Student data;
};

// Створює файл студентів
void CreateFile(const string& filename)
{
    ofstream file(filename, ios::binary);
    if (!file) return;

    int n;
    cout << "Кількість студентів: ";
    cin >> n;

    Student s{};
    for (int i = 0; i < n; i++)
    {
        cout << "\nСтудент " << i + 1 << ":\nПрізвище: ";
        cin.ignore();
        cin.getline(s.prizv, 30);
        cout << "Курс: ";
        cin >> s.kurs;
        int sp;
        cout << "Спеціальність (0-CS 1-Інф 2-Мат 3-Фіз 4-Труд): ";
        cin >> sp;
        s.spec = (Specialty)sp;
        cout << "Фізика Математика: ";
        cin >> s.physics >> s.math;
        if (s.spec == CS) { cout << "Програмування: "; cin >> s.programming; }
        else if (s.spec == INFORMATICS) { cout << "Чис. методи: "; cin >> s.numerical_methods; }
        else { cout << "Педагогіка: "; cin >> s.pedagogy; }
        file.write((char*)&s, sizeof(s));
    }
    file.close();
}

// Виводить файл
void PrintFile(const string& filename)
{
    ifstream file(filename, ios::binary);
    Student s;
    int num = 1;
    cout << "\n№ | Прізвище        | Курс | Спец | Фіз | Мат\n";
    while (file.read((char*)&s, sizeof(s)))
    {
        cout << setw(2) << num++ << " | " << left << setw(15) << s.prizv
             << " | " << s.kurs << " | " << (int)s.spec << " | " << s.physics << " | " << s.math << endl;
    }
    file.close();
}

// Фізичне сортування за спеціальністю, потім прізвищем (спадання), потім курсом
void PhysicalSort(const string& filename)
{
    ifstream in(filename, ios::binary);
    vector<Student> students;
    Student s;
    while (in.read((char*)&s, sizeof(s)))
        students.push_back(s);
    in.close();

    sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
        if (a.spec != b.spec) return a.spec < b.spec;
        int cmp = strcmp(b.prizv, a.prizv); // спадання
        if (cmp != 0) return cmp < 0;
        return a.kurs < b.kurs;
    });

    ofstream out(filename, ios::binary | ios::trunc);
    for (auto& st : students)
        out.write((char*)&st, sizeof(st));
    out.close();
    cout << "Фізичне сортування виконано.\n";
}

// Бінарний пошук (після фізичного сортування)
bool BinarySearch(const string& filename, const string& prizv, int kurs, Specialty spec)
{
    ifstream file(filename, ios::binary);
    file.seekg(0, ios::end);
    int count = file.tellg() / sizeof(Student);
    file.seekg(0);

    int left = 0, right = count - 1;
    while (left <= right)
    {
        int mid = (left + right) / 2;
        file.seekg(mid * sizeof(Student));
        Student s;
        file.read((char*)&s, sizeof(s));

        if (s.spec == spec && s.kurs == kurs && strcmp(s.prizv, prizv.c_str()) == 0)
            return true;

        if (s.spec < spec || (s.spec == spec && strcmp(s.prizv, prizv.c_str()) > 0) ||
            (s.spec == spec && strcmp(s.prizv, prizv.c_str()) == 0 && s.kurs < kurs))
            left = mid + 1;
        else
            right = mid - 1;
    }
    return false;
}

int main()
{
    string filename;
    cout << "Ім’я файлу: ";
    cin >> filename;

    int choice;
    do
    {
        cout << "\n1. Створити файл\n2. Вивести файл\n3. Фізичне сортування\n4. Бінарний пошук\n0. Вихід\nВибір: ";
        cin >> choice;
        if (choice == 1) CreateFile(filename);
        else if (choice == 2) PrintFile(filename);
        else if (choice == 3) PhysicalSort(filename);
        else if (choice == 4)
        {
            string pr;
            int k, sp;
            cout << "Прізвище курс спеціальність: ";
            cin >> pr >> k >> sp;
            bool found = BinarySearch(filename, pr, k, (Specialty)sp);
            cout << (found ? "Студент знайдений.\n" : "Студент не знайдений.\n");
        }
    } while (choice != 0);

    return 0;
}
