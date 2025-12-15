#define _CRTS_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <cstdlib>

using namespace std;

enum Specialty { KN, INF, ME, FI };

struct Student {
    char surname[50];
    int course;
    Specialty spec;
    int phys;
    int math;
    int inform;
};

// для таблиці
const int wNo = 4;
const int wName = 15;
const int wCrs = 6;
const int wSpec = 14;
const int wGrd = 5;

int GetFileCount(const char* fname) {
    ifstream f(fname, ios::binary);
    if (!f) return 0;
    f.seekg(0, ios::end);
    int size = f.tellg();
    f.close();
    return size / sizeof(Student);
}

// порівняння двох студентів
// спец. - інф. -> прізвище (А-Я)
int CompareStudents(const Student& s1, const Student& s2) {
    // спец
    if (s1.spec > s2.spec) return 1;
    if (s1.spec < s2.spec) return -1;

    // інф
    if (s1.inform > s2.inform) return 1;
    if (s1.inform < s2.inform) return -1;

    // прізвище
    return strcmp(s1.surname, s2.surname);
}

// читання студента за індексом (прямий доступ)
Student ReadAtIndex(const char* fname, int index) {
    Student s;
    ifstream f(fname, ios::binary);
    f.seekg(index * sizeof(Student));
    f.read((char*)&s, sizeof(Student));
    f.close();
    return s;
}

void DrawBorder() {
    cout << "+" << setfill('-')
        << setw(wNo) << "" << "+" << setw(wName) << "" << "+"
        << setw(wCrs) << "" << "+" << setw(wSpec) << "" << "+"
        << setw(wGrd) << "" << "+" << setw(wGrd) << "" << "+" << setw(wGrd) << "" << "+"
        << setfill(' ') << endl;
}

void DrawHeader() {
    DrawBorder();
    cout << "| " << left << setw(wNo - 2) << "No" << " | "
        << left << setw(wName - 2) << "Прізвище" << " | "
        << left << setw(wCrs - 2) << "Курс" << " | "
        << left << setw(wSpec - 2) << "Спец." << " | "
        << left << setw(wGrd - 2) << "Фіз" << " | "
        << left << setw(wGrd - 2) << "Мат" << " | "
        << left << setw(wGrd - 2) << "Інф" << " |" << endl;
    DrawBorder();
}

void PrintStudentRow(const Student& s, int num) {
    const char* specStr[] = { "Комп. Науки", "Інформатика", "Мат. і Екон.", "Фіз. і Інф." };
    cout << "| " << right << setw(wNo - 2) << num << " | "
        << left << setw(wName - 2) << s.surname << " | "
        << right << setw(wCrs - 2) << s.course << " | "
        << left << setw(wSpec - 2) << specStr[s.spec] << " | "
        << right << setw(wGrd - 2) << s.phys << " | "
        << right << setw(wGrd - 2) << s.math << " | "
        << right << setw(wGrd - 2) << s.inform << " |" << endl;
}

void PrintTable(const char* fname) {
    ifstream fin(fname, ios::binary);
    if (!fin) { cout << "Файл не знайдено або він порожній.\n"; return; }

    DrawHeader();
    Student s;
    int i = 1;
    while (fin.read((char*)&s, sizeof(Student))) {
        PrintStudentRow(s, i++);
        DrawBorder();
    }
    fin.close();
}

// виведення через індексний файл
void PrintByIndex(const char* fname, const char* idxname) {
    ifstream fData(fname, ios::binary);
    ifstream fIdx(idxname, ios::binary);
    if (!fData || !fIdx) { cout << "Помилка відкриття файлів (можливо, індексний файл ще не створено).\n"; return; }

    cout << "\n--- Виведення через індексний файл ---\n";
    DrawHeader();
    int index;
    int i = 1;
    while (fIdx.read((char*)&index, sizeof(int))) {
        Student s;
        fData.seekg(index * sizeof(Student));
        fData.read((char*)&s, sizeof(Student));

        PrintStudentRow(s, i++);
        DrawBorder();
    }
    fData.close();
    fIdx.close();
}

void CreateFile(const char* fname) {
    ofstream fout(fname, ios::binary | ios::app);
    char ch;
    do {
        Student s;
        cout << "\nПрізвище: "; cin >> s.surname;
        cout << "Курс (1-6): "; cin >> s.course;
        cout << "Спеціальність (0-КН, 1-ІНФ, 2-МЕ, 3-ФІ): ";
        int sp; cin >> sp;
        if (sp < 0 || sp > 3) sp = 0; // dumbproof 
        s.spec = (Specialty)sp;

        cout << "Оцінки (Фізика Математика Інформатика): ";
        cin >> s.phys >> s.math >> s.inform;

        fout.write((char*)&s, sizeof(Student));
        cout << "Продовжити додавання? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    fout.close();
}

// фізичне (сортування бульбашкою у файлі)
void PhysicalSort(const char* fname) {
    fstream f(fname, ios::binary | ios::in | ios::out);
    if (!f) { cout << "Помилка відкриття файлу.\n"; return; }

    f.seekg(0, ios::end);
    int n = f.tellg() / sizeof(Student);

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            Student s1, s2;

            f.seekg(j * sizeof(Student));
            f.read((char*)&s1, sizeof(Student));
            f.read((char*)&s2, sizeof(Student));

            if (CompareStudents(s1, s2) > 0) {
                f.seekp(j * sizeof(Student));
                f.write((char*)&s2, sizeof(Student));
                f.write((char*)&s1, sizeof(Student));
            }
        }
    }
    f.close();
    cout << "Фізичне сортування завершено.\n";
}

// індексне
void IndexSort(const char* fname, const char* idxname) {
    int n = GetFileCount(fname);
    if (n == 0) { cout << "Файл даних порожній.\n"; return; }

    // початковий файл з індексами
    ofstream fIdxOut(idxname, ios::binary);
    for (int i = 0; i < n; i++) fIdxOut.write((char*)&i, sizeof(int));
    fIdxOut.close();

    // сортування
    fstream fIdx(idxname, ios::binary | ios::in | ios::out);

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            int idx1, idx2;

            fIdx.seekg(j * sizeof(int));
            fIdx.read((char*)&idx1, sizeof(int));
            fIdx.read((char*)&idx2, sizeof(int));

            // читаємо реальні дані для порівняння
            Student s1 = ReadAtIndex(fname, idx1);
            Student s2 = ReadAtIndex(fname, idx2);

            if (CompareStudents(s1, s2) > 0) {
                // міняємо місцями тільки індекси
                fIdx.seekp(j * sizeof(int));
                fIdx.write((char*)&idx2, sizeof(int));
                fIdx.write((char*)&idx1, sizeof(int));
            }
        }
    }
    fIdx.close();
    cout << "Індексне сортування завершено. Створено файл " << idxname << endl;
}

// бінарний
void BinarySearch(const char* fname) {
    ifstream f(fname, ios::binary);
    if (!f) { cout << "Файл не відкрито.\n"; return; }

    Student target;
    cout << "\n--- Бінарний пошук (Файл має бути фізично відсортований!) ---\n";
    cout << "Введіть Спеціальність для пошуку (0-КН, 1-ІНФ, 2-МЕ, 3-ФІ): ";
    int sp; cin >> sp; target.spec = (Specialty)sp;
    cout << "Введіть Оцінку з Інформатики: "; cin >> target.inform;
    cout << "Введіть Прізвище: "; cin >> target.surname;

    f.seekg(0, ios::end);
    int n = f.tellg() / sizeof(Student);

    int L = 0, R = n - 1;
    int foundIndex = -1;

    while (L <= R) {
        int mid = L + (R - L) / 2;
        Student s;

        f.seekg(mid * sizeof(Student));
        f.read((char*)&s, sizeof(Student));

        int res = CompareStudents(s, target);

        if (res == 0) {
            foundIndex = mid;
            break;
        }

        if (res < 0) L = mid + 1;
        else R = mid - 1;
    }

    f.close();

    if (foundIndex != -1) {
        cout << "\nСтудента знайдено на позиції " << foundIndex + 1 << ":\n";
        Student s = ReadAtIndex(fname, foundIndex);
        DrawHeader();
        PrintStudentRow(s, foundIndex + 1);
        DrawBorder();
    }
    else {
        cout << "\nСтудента не знайдено.\n";
    }
}

int main() {
    // вмикаємо кирилицю (Windows-1251)
    system("chcp 1251 > nul");

    char fname[50], idxname[50];
    cout << "Введіть ім'я файлу даних (напр. data.bin): "; cin >> fname;
    strcpy_s(idxname, sizeof(fname), fname);
    strcat_s(idxname, sizeof(fname), ".idx"); // ім'я індексного файлу

    int op;
    do {
        cout << "\n1. Додати дані\n";
        cout << "2. Друкувати файл (як є)\n";
        cout << "3. Фізичне сортування\n";
        cout << "4. Індексне сортування\n";
        cout << "5. Друкувати через індексний файл\n";
        cout << "6. Бінарний пошук (потребує фіз. сортування)\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір > ";
        cin >> op;

        switch (op) {
        case 1: CreateFile(fname); break;
        case 2: PrintTable(fname); break;
        case 3: PhysicalSort(fname); break;
        case 4: IndexSort(fname, idxname); break;
        case 5: PrintByIndex(fname, idxname); break;
        case 6: BinarySearch(fname); break;
        case 0: break;
        default: cout << "Невірний вибір!\n";
        }
    } while (op != 0);

    return 0;
}