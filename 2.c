#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

struct student {
    char famil[20];
    char name[20];
    char facult[20];
    int Nomzach;
};

void zadanie1(void) {
    printf("\n=========== ЗАДАНИЕ 1 (Стек) ===========\n");
    int stack[100];
    int top = 0;

    int n;
    printf("Введите количество элементов для добавления в стек: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > 100) {
        printf("Некорректное число!\n");
        return;
    }

    srand((unsigned int)time(NULL));
    for (int i = 0; i < n; i++) {
        stack[top] = 10 + rand() % 90;
        top++;
    }

    printf("Элементы в стеке: ");
    for (int i = 0; i < top; i++) {
        printf("%d ", stack[i]);
    }
    printf("\n");

    int min = stack[0];
    int max = stack[0];
    for (int i = 1; i < top; i++) {
        if (stack[i] < min) min = stack[i];
        if (stack[i] > max) max = stack[i];
    }

    printf("Максимум: %d, Минимум: %d\n", max, min);
    printf("Разница (max - min): %d\n", max - min);

    if (top > 0) {
        top--;
        printf("Извлечен верхний элемент: %d\n", stack[top]);
    }
}

void zadanie2(void) {
    printf("\n=========== ЗАДАНИЕ 2 (Очередь) ===========\n");
    int queue[100];
    int size = 0;

    int n;
    printf("Введите количество элементов очереди: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > 100) {
        printf("Некорректное число!\n");
        return;
    }

    srand((unsigned int)time(NULL));
    int sum = 0;
    for (int i = 0; i < n; i++) {
        queue[size] = 10 + rand() % 90;
        sum += queue[size];
        size++;
    }

    printf("Элементы очереди: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", queue[i]);
    }
    printf("\n");

    printf("Количество элементов: %d\n", size);
    printf("Среднее арифметическое: %.2f\n", (float)sum / size);

    if (size > 0) {
        printf("Удален первый элемент: %d\n", queue[0]);
        for (int i = 0; i < size - 1; i++) {
            queue[i] = queue[i + 1];
        }
        size--;
    }
}

void zadanie3(void) {
    printf("\n=========== ЗАДАНИЕ 3 (Файлы) ===========\n");

    struct student stud[4] = {
        {"Иванов", "Иван", "ВТ", 1001},
        {"Иванова", "Анна", "ИВТ", 1002},
        {"Петров", "Петр", "ФИИТ", 1003},
        {"Сидоров", "Алексей", "ВТ", 1004}
    };

    FILE* f_out = fopen("students.txt", "w");
    if (f_out == NULL) {
        printf("Ошибка открытия файла на запись!\n");
        return;
    }

    for (int i = 0; i < 4; i++) {
        fprintf(f_out, "%s %s %s %d\n", stud[i].famil, stud[i].name, stud[i].facult, stud[i].Nomzach);
    }
    fclose(f_out);
    printf("Данные успешно записаны в файл 'students.txt'\n");

    FILE* f_in = fopen("students.txt", "r");
    if (f_in == NULL) {
        printf("Ошибка открытия файла на чтение!\n");
        return;
    }

    struct student read_stud[10];
    int count = 0;
    while (fscanf(f_in, "%s %s %s %d", read_stud[count].famil, read_stud[count].name, read_stud[count].facult, &read_stud[count].Nomzach) == 4) {
        count++;
    }
    fclose(f_in);

    printf("\nСчитано из файла (%d записей):\n", count);
    for (int i = 0; i < count; i++) {
        printf("%d) %s %s | Факультет: %s | Зачетка: %d\n",
            i + 1, read_stud[i].famil, read_stud[i].name, read_stud[i].facult, read_stud[i].Nomzach);
    }
}

void zadanie4(void) {
    printf("\n=========== ЗАДАНИЕ 4 (Поиск и отчет) ===========\n");

    FILE* f_in = fopen("students.txt", "r");
    if (f_in == NULL) {
        printf("Сначала запустите Задание 3, чтобы создать файл со студентами!\n");
        return;
    }

    struct student list[20];
    int count = 0;
    while (fscanf(f_in, "%s %s %s %d", list[count].famil, list[count].name, list[count].facult, &list[count].Nomzach) == 4) {
        count++;
    }
    fclose(f_in);

    char search_str[20];
    printf("Введите подстроку для поиска: ");
    scanf("%19s", search_str);

    FILE* f_report = fopen("report.txt", "w");
    if (f_report == NULL) {
        printf("Ошибка создания файла отчета!\n");
        return;
    }

    int found = 0;
    for (int i = 0; i < count; i++) {
        char num_str[20];
        sprintf(num_str, "%d", list[i].Nomzach);

        if (strstr(list[i].famil, search_str) ||
            strstr(list[i].name, search_str) ||
            strstr(list[i].facult, search_str) ||
            strstr(num_str, search_str)) {

            found++;
            printf("Найден: %s %s, %s, %d\n", list[i].famil, list[i].name, list[i].facult, list[i].Nomzach);
            fprintf(f_report, "%s %s %s %d\n", list[i].famil, list[i].name, list[i].facult, list[i].Nomzach);
        }
    }
    fclose(f_report);

    if (found == 0) {
        printf("Студенты не найдены.\n");
    }
    else {
        printf("Результаты поиска (%d записей) записаны в файл 'report.txt'\n", found);
    }
}

int main(void) {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    int choice;
    do {
        printf("\n=====================================\n");
        printf("        ЛАБОРАТОРНАЯ РАБОТА № 2      \n");
        printf("=====================================\n");
        printf("1. Задание 1 (Стек на массиве)\n");
        printf("2. Задание 2 (Очередь на массиве)\n");
        printf("3. Задание 3 (Запись/чтение из файла)\n");
        printf("4. Задание 4 (Поиск и сохранение отчета)\n");
        printf("0. Выход\n");
        printf("Выберите пункт меню: ");

        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
        case 1: zadanie1(); break;
        case 2: zadanie2(); break;
        case 3: zadanie3(); break;
        case 4: zadanie4(); break;
        case 0: printf("\nВыход из программы.\n"); break;
        default: printf("\nНеверный пункт!\n");
        }
    } while (choice != 0);

    return 0;
}