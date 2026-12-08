#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <stdio.h>
#include <io.h>
#include <string.h>
#include <iomanip>
#include <cmath>

using namespace std;

struct Info {
    char fio[100];
    char startDate[11];
    char endDate[11];
    double dailyAllowance;
    double transportationCompensation;
    double totalPayment;
};

struct Stack {
    int left;
    int right;
    Stack* next;
};


bool validateDate(const char* date);
bool validateDouble(double value);
int compareDates(const char* date1, const char* date2);
void printEmployee(const Info& emp);
int getNumRecords(FILE* f);
void swapRecords(FILE* f, int pos1, int pos2);

Stack* inStack(Stack* top, int left, int right);
Stack* outStack(Stack* top, int& left, int& right);


int create(FILE* f);
int view(FILE* f);
int add(FILE* f);
int edit(FILE* f);
int remove(FILE* f);
int linearSearch(FILE* f, const char* fio);
int binarySearch(FILE* f, double totalPayment);
void quickSortStartDate(FILE* f);
void selectionSortDailyAllowance(FILE* f);
void insertionSortFio(FILE* f);
int generateReport(FILE* f, bool saveToFile);
double calculateAverageDailyAllowance(FILE* f, const char* startDate, const char* endDate);
int findEmployeesWithLowDailyAllowance(FILE* f, double averageDailyAllowance);
int findEmployeesByEndDate(FILE* f, const char* endDate);

int main() {
    system("chcp 1251");
    system("cls");
    setlocale(LC_ALL, "ru");

    FILE* f = NULL;
    int choice;
    do {
        cout << "1. Создание" << endl
            << "2. Просмотр" << endl
            << "3. Добавление" << endl
            << "4. Редактирование" << endl
            << "5. Удаление" << endl
            << "6. Линейный поиск по ФИО" << endl
            << "7. Бинарный поиск по общей сумме выплат" << endl
            << "8. Быстрая сортировка по дате начала" << endl
            << "9. Сортировка выбором по сумме суточных" << endl
            << "10. Сортировка вставками по ФИО" << endl
            << "11. Создание отчета" << endl
            << "12. Статистика по сумме суточных" << endl
            << "13. Поиск по дате окончания командировки" << endl
            << "14. Выход" << endl
            << "Ваш выбор: ";
        cin >> choice;

        switch (choice) {
        case 1: create(f); break;
        case 2: view(f); break;
        case 3: add(f); break;
        case 4: edit(f); break;
        case 5: remove(f); break;
        case 6: {
            char searchFio[100];
            cout << "Введите ФИО для поиска: ";
            cin.ignore();
            cin.getline(searchFio, 100);
            linearSearch(f, searchFio);
            break;
        }
        case 7: {
            double searchTotalPayment;
            cout << "Введите общую сумму выплат для поиска: ";
            cin >> searchTotalPayment;
            binarySearch(f, searchTotalPayment);
            break;
        }
        case 8: quickSortStartDate(f); break;
        case 9: selectionSortDailyAllowance(f); break;
        case 10: insertionSortFio(f); break;
        case 11: {
            char choice;
            cout << "Сохранить отчет в файл? (y/n): ";
            cin >> choice;
            generateReport(f, (choice == 'y' || choice == 'Y'));
            break;
        }
        case 12: {
            char startPeriod[11], endPeriod[11];
            cout << "Введите начальную дату периода (ДД.ММ.ГГГГ): ";
            cin.ignore();
            cin.getline(startPeriod, 11);
            cout << "Введите конечную дату периода (ДД.ММ.ГГГГ): ";
            cin.getline(endPeriod, 11);
            double avg = calculateAverageDailyAllowance(f, startPeriod, endPeriod);
            cout << "Средняя сумма суточных: " << avg << endl;
            findEmployeesWithLowDailyAllowance(f, avg);
            break;
        }
        case 13: {
            char searchEndDate[11];
            cout << "Введите дату окончания командировки для поиска: ";
            cin.ignore();
            cin.getline(searchEndDate, 11);
            findEmployeesByEndDate(f, searchEndDate);
            break;
        }
        case 14: cout << "Выход из программы." << endl; break;
        default: cout << "Неверный выбор. Попробуйте снова." << endl;
        }
    } while (choice != 14);

    return 0;
}

bool validateDate(const char* date) {
    if (strlen(date) != 10) return false;
    for (int i = 0; i < 10; i++) {
        if ((i == 2 || i == 5) ? (date[i] != '.') : !isdigit(date[i]))
            return false;
    }
    return true;
}

bool validateDouble(double value) {
    return value >= 0;
}

int compareDates(const char* date1, const char* date2) {
    int d1, m1, y1, d2, m2, y2;
    sscanf(date1, "%d.%d.%d", &d1, &m1, &y1);
    sscanf(date2, "%d.%d.%d", &d2, &m2, &y2);
    if (y1 != y2) return y1 - y2;
    if (m1 != m2) return m1 - m2;
    return d1 - d2;
}

void printEmployee(const Info& emp) {
    cout << "ФИО: " << emp.fio << endl
        << "Дата начала: " << emp.startDate << endl
        << "Дата окончания: " << emp.endDate << endl
        << "Суточные: " << fixed << setprecision(2) << emp.dailyAllowance << endl
        << "Компенсация: " << emp.transportationCompensation << endl
        << "Общая сумма: " << emp.totalPayment << endl << endl;
}

int getNumRecords(FILE* f) {
    fseek(f, 0, SEEK_END);
    int size = ftell(f);
    rewind(f);
    return size / sizeof(Info);
}

void swapRecords(FILE* f, int pos1, int pos2) {
    const int REC_SIZE = sizeof(Info);
    Info rec1, rec2;

    fseek(f, pos1 * REC_SIZE, SEEK_SET);
    fread(&rec1, REC_SIZE, 1, f);

    fseek(f, pos2 * REC_SIZE, SEEK_SET);
    fread(&rec2, REC_SIZE, 1, f);

    fseek(f, pos1 * REC_SIZE, SEEK_SET);
    fwrite(&rec2, REC_SIZE, 1, f);

    fseek(f, pos2 * REC_SIZE, SEEK_SET);
    fwrite(&rec1, REC_SIZE, 1, f);
}

Stack* inStack(Stack* top, int left, int right) {
    Stack* new_node = new Stack;
    new_node->left = left;
    new_node->right = right;
    new_node->next = top;
    return new_node;
}

Stack* outStack(Stack* top, int& left, int& right) {
    Stack* temp = top;
    left = top->left;
    right = top->right;
    top = top->next;
    delete temp;
    return top;
}

int create(FILE* f) {
    fopen_s(&f, "data.bin", "wb");
    if (!f) {
        cout << "Ошибка создания файла!" << endl;
        return 0;
    }
    fclose(f);
    cout << "Файл успешно создан." << endl;
    return 1;
}

int view(FILE* f) {
    fopen_s(&f, "data.bin", "rb");
    if (!f) {
        cout << "Файл не существует!" << endl;
        return 0;
    }

    int numRecords = getNumRecords(f);
    if (numRecords == 0) {
        cout << "Файл пуст." << endl;
        fclose(f);
        return 1;
    }

    Info emp;
    cout << "Список сотрудников:" << endl;
    for (int i = 0; i < numRecords; i++) {
        fseek(f, i * sizeof(Info), SEEK_SET);
        fread(&emp, sizeof(Info), 1, f);
        printEmployee(emp);
    }

    fclose(f);
    return 1;
}

int add(FILE* f) {
    fopen_s(&f, "data.bin", "ab");
    if (!f) {
        cout << "Ошибка открытия файла!" << endl;
        return 0;
    }

    Info emp;
    cout << "Введите ФИО: ";
    cin.ignore();
    cin.getline(emp.fio, 100);

    do {
        cout << "Дата начала (ДД.ММ.ГГГГ): ";
        cin >> emp.startDate;
    } while (!validateDate(emp.startDate));

    do {
        cout << "Дата окончания (ДД.ММ.ГГГГ): ";
        cin >> emp.endDate;
    } while (!validateDate(emp.endDate));

    do {
        cout << "Суточные: ";
        cin >> emp.dailyAllowance;
    } while (!validateDouble(emp.dailyAllowance));

    do {
        cout << "Компенсация транспорта: ";
        cin >> emp.transportationCompensation;
    } while (!validateDouble(emp.transportationCompensation));

    emp.totalPayment = emp.dailyAllowance + emp.transportationCompensation;

    fwrite(&emp, sizeof(Info), 1, f);
    fclose(f);
    cout << "Запись добавлена!" << endl;
    return 1;
}

int edit(FILE* f) {
    fopen_s(&f, "data.bin", "r+b");
    if (!f) {
        cout << "Ошибка открытия файла!" << endl;
        return 0;
    }

    char searchFio[100];
    cout << "Введите ФИО для редактирования: ";
    cin.ignore();
    cin.getline(searchFio, 100);

    int numRecords = getNumRecords(f);
    bool found = false;

    for (int i = 0; i < numRecords; i++) {
        Info emp;
        fseek(f, i * sizeof(Info), SEEK_SET);
        fread(&emp, sizeof(Info), 1, f);

        if (strcmp(emp.fio, searchFio) == 0) {
            found = true;
            cout << "Текущие данные:" << endl;
            printEmployee(emp);

            cout << "Новые данные:" << endl;
            cout << "ФИО: ";
            cin.getline(emp.fio, 100);

            do {
                cout << "Дата начала (ДД.ММ.ГГГГ): ";
                cin >> emp.startDate;
            } while (!validateDate(emp.startDate));

            do {
                cout << "Дата окончания (ДД.ММ.ГГГГ): ";
                cin >> emp.endDate;
            } while (!validateDate(emp.endDate));

            do {
                cout << "Суточные: ";
                cin >> emp.dailyAllowance;
            } while (!validateDouble(emp.dailyAllowance));

            do {
                cout << "Компенсация транспорта: ";
                cin >> emp.transportationCompensation;
            } while (!validateDouble(emp.transportationCompensation));

            emp.totalPayment = emp.dailyAllowance + emp.transportationCompensation;

            fseek(f, i * sizeof(Info), SEEK_SET);
            fwrite(&emp, sizeof(Info), 1, f);
            break;
        }
    }

    fclose(f);
    if (!found) cout << "Запись не найдена!" << endl;
    return found ? 1 : 0;
}

int remove(FILE* f) {
    fopen_s(&f, "data.bin", "r+b");
    if (!f) {
        cout << "Ошибка открытия файла!" << endl;
        return 0;
    }

    char searchFio[100];
    cout << "Введите ФИО для удаления: ";
    cin.ignore();
    cin.getline(searchFio, 100);

    int numRecords = getNumRecords(f);
    int newSize = 0;
    bool found = false;

    for (int i = 0; i < numRecords; i++) {
        Info emp;
        fseek(f, i * sizeof(Info), SEEK_SET);
        fread(&emp, sizeof(Info), 1, f);

        if (strcmp(emp.fio, searchFio) != 0) {
            fseek(f, newSize * sizeof(Info), SEEK_SET);
            fwrite(&emp, sizeof(Info), 1, f);
            newSize++;
        }
        else {
            found = true;
        }
    }

    if (found) {
        _chsize(_fileno(f), newSize * sizeof(Info));
        cout << "Запись удалена!" << endl;
    }
    else {
        cout << "Запись не найдена!" << endl;
    }

    fclose(f);
    return 1;
}

int linearSearch(FILE* f, const char* fio) {
    fopen_s(&f, "data.bin", "rb");
    if (!f) return 0;

    int numRecords = getNumRecords(f);
    bool found = false;

    for (int i = 0; i < numRecords; i++) {
        Info emp;
        fseek(f, i * sizeof(Info), SEEK_SET);
        fread(&emp, sizeof(Info), 1, f);

        if (strcmp(emp.fio, fio) == 0) {
            cout << "Найдена запись:" << endl;
            printEmployee(emp);
            found = true;
            break;
        }
    }

    fclose(f);
    if (!found) cout << "Запись не найдена!" << endl;
    return found ? 1 : 0;
}

int binarySearch(FILE* f, double totalPayment) {
    fopen_s(&f, "data.bin", "rb");
    if (!f) return 0;

    int numRecords = getNumRecords(f);
    int left = 0, right = numRecords - 1;
    bool found = false;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        Info current;
        fseek(f, mid * sizeof(Info), SEEK_SET);
        fread(&current, sizeof(Info), 1, f);

        if (fabs(current.totalPayment - totalPayment) < 0.01) {
            cout << "Найдена запись:" << endl;
            printEmployee(current);
            found = true;
            break;
        }
        else if (current.totalPayment < totalPayment) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }

    fclose(f);
    if (!found) cout << "Записи с суммой " << totalPayment << " не найдены!" << endl;
    return found ? 1 : 0;
}

void quickSortStartDate(FILE* f) {
    const int REC_SIZE = sizeof(Info);
    fopen_s(&f, "data.bin", "rb+");
    if (!f) {
        cout << "Ошибка открытия файла" << endl;
        return;
    }

    Stack* stack = NULL;
    int left, right;

    fseek(f, 0, SEEK_END);
    int size = ftell(f) / REC_SIZE;
    rewind(f);

    if (size <= 1) {
        fclose(f);
        return;
    }

    stack = inStack(stack, 0, size - 1);

    while (stack) {
        stack = outStack(stack, left, right);
        int i = left;
        int j = right;

        Info pivot;
        fseek(f, (left + right) / 2 * REC_SIZE, SEEK_SET);
        fread(&pivot, REC_SIZE, 1, f);

        do {
            Info curr_i, curr_j;

            fseek(f, i * REC_SIZE, SEEK_SET);
            fread(&curr_i, REC_SIZE, 1, f);

            fseek(f, j * REC_SIZE, SEEK_SET);
            fread(&curr_j, REC_SIZE, 1, f);

            while (compareDates(curr_i.startDate, pivot.startDate) < 0) {
                i++;
                fseek(f, i * REC_SIZE, SEEK_SET);
                fread(&curr_i, REC_SIZE, 1, f);
            }

            while (compareDates(curr_j.startDate, pivot.startDate) > 0) {
                j--;
                fseek(f, j * REC_SIZE, SEEK_SET);
                fread(&curr_j, REC_SIZE, 1, f);
            }

            if (i <= j) {
                swapRecords(f, i, j);
                i++;
                j--;
            }
        } while (i <= j);

        if (left < j) stack = inStack(stack, left, j);
        if (i < right) stack = inStack(stack, i, right);
    }

    fclose(f);
    cout << "Быстрая сортировка по дате начала выполнена" << endl;
}

void selectionSortDailyAllowance(FILE* f) {
    const int REC_SIZE = sizeof(Info);
    fopen_s(&f, "data.bin", "rb+");
    if (!f) {
        cout << "Ошибка открытия файла" << endl;
        return;
    }

    fseek(f, 0, SEEK_END);
    int n = ftell(f) / REC_SIZE;
    rewind(f);

    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        Info min_val;
        fseek(f, i * REC_SIZE, SEEK_SET);
        fread(&min_val, REC_SIZE, 1, f);

        for (int j = i + 1; j < n; j++) {
            Info curr;
            fseek(f, j * REC_SIZE, SEEK_SET);
            fread(&curr, REC_SIZE, 1, f);

            if (curr.dailyAllowance < min_val.dailyAllowance) {
                min_idx = j;
                min_val = curr;
            }
        }

        if (min_idx != i) {
            swapRecords(f, i, min_idx);
        }
    }

    fclose(f);
    cout << "Сортировка выбором по суточным выполнена" << endl;
}

void insertionSortFio(FILE* f) {
    const int REC_SIZE = sizeof(Info);
    fopen_s(&f, "data.bin", "rb+");
    if (!f) {
        cout << "Ошибка открытия файла" << endl;
        return;
    }

    fseek(f, 0, SEEK_END);
    int n = ftell(f) / REC_SIZE;
    rewind(f);

    for (int i = 1; i < n; i++) {
        Info key;
        fseek(f, i * REC_SIZE, SEEK_SET);
        fread(&key, REC_SIZE, 1, f);

        int j = i - 1;
        Info curr;

        while (j >= 0) {
            fseek(f, j * REC_SIZE, SEEK_SET);
            fread(&curr, REC_SIZE, 1, f);

            if (strcmp(curr.fio, key.fio) > 0) {
                fseek(f, (j + 1) * REC_SIZE, SEEK_SET);
                fwrite(&curr, REC_SIZE, 1, f);
                j--;
            }
            else {
                break;
            }
        }

        fseek(f, (j + 1) * REC_SIZE, SEEK_SET);
        fwrite(&key, REC_SIZE, 1, f);
    }

    fclose(f);
    cout << "Сортировка вставками по ФИО выполнена" << endl;
}

int generateReport(FILE* f, bool saveToFile) {
    fopen_s(&f, "data.bin", "rb");
    if (!f) return 0;

    FILE* report = NULL;
    if (saveToFile) {
        fopen_s(&report, "report.txt", "w");
        if (!report) {
            fclose(f);
            return 0;
        }
    }

    int numRecords = getNumRecords(f);
    for (int i = 0; i < numRecords; i++) {
        Info emp;
        fseek(f, i * sizeof(Info), SEEK_SET);
        fread(&emp, sizeof(Info), 1, f);
        printEmployee(emp);
        if (report) {
            fprintf(report, "ФИО: %s\nДата начала: %s\nДата окончания: %s\n"
                "Суточные: %.2f\nКомпенсация: %.2f\nИтого: %.2f\n\n",
                emp.fio, emp.startDate, emp.endDate,
                emp.dailyAllowance, emp.transportationCompensation,
                emp.totalPayment);
        }
    }

    if (report) {
        fclose(report);
        cout << "Отчет сохранен в report.txt" << endl;
    }
    fclose(f);
    return 1;
}

double calculateAverageDailyAllowance(FILE* f, const char* startDate, const char* endDate) {
    fopen_s(&f, "data.bin", "rb");
    if (!f) return 0;

    int numRecords = getNumRecords(f);
    double sum = 0;
    int count = 0;

    for (int i = 0; i < numRecords; i++) {
        Info emp;
        fseek(f, i * sizeof(Info), SEEK_SET);
        fread(&emp, sizeof(Info), 1, f);
        if (compareDates(emp.startDate, startDate) >= 0 &&
            compareDates(emp.endDate, endDate) <= 0) {
            sum += emp.dailyAllowance;
            count++;
        }
    }

    fclose(f);
    return count > 0 ? sum / count : 0;
}

int findEmployeesWithLowDailyAllowance(FILE* f, double averageDailyAllowance) {
    fopen_s(&f, "data.bin", "rb");
    if (!f) return 0;

    int numRecords = getNumRecords(f);
    bool found = false;

    for (int i = 0; i < numRecords; i++) {
        Info emp;
        fseek(f, i * sizeof(Info), SEEK_SET);
        fread(&emp, sizeof(Info), 1, f);
        if (emp.dailyAllowance < averageDailyAllowance) {
            printEmployee(emp);
            found = true;
        }
    }

    fclose(f);
    if (!found) cout << "Сотрудники с суточными ниже среднего не найдены!" << endl;
    return found ? 1 : 0;
}

int findEmployeesByEndDate(FILE* f, const char* endDate) {
    fopen_s(&f, "data.bin", "rb");
    if (!f) return 0;

    int numRecords = getNumRecords(f);
    bool found = false;

    for (int i = 0; i < numRecords; i++) {
        Info emp;
        fseek(f, i * sizeof(Info), SEEK_SET);
        fread(&emp, sizeof(Info), 1, f);
        if (strcmp(emp.endDate, endDate) == 0) {
            printEmployee(emp);
            found = true;
        }
    }

    fclose(f);
    if (!found) cout << "Сотрудники с датой окончания " << endDate << " не найдены!" << endl;
    return found ? 1 : 0;
}