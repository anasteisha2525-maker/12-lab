#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Структура студента
struct Student {
    char surname[50];
    int grades[5];
};

// Введення даних
void inputStudents(struct Student *students, int n) {
    int i, j;

    for(i = 0; i < n; i++) {

        getchar();

        printf("\nВведіть прізвище студента %d: ", i + 1);
        fgets(students[i].surname, sizeof(students[i].surname), stdin);

        students[i].surname[strcspn(students[i].surname, "\n")] = '\0';

        printf("Введіть 5 оцінок:\n");

        for(j = 0; j < 5; j++) {
            printf("Предмет %d: ", j + 1);
            scanf("%d", &students[i].grades[j]);
        }
    }
}

// Сортування за прізвищем
void sortStudents(struct Student *students, int n) {
    int i, j;
    struct Student temp;

    for(i = 0; i < n - 1; i++) {

        for(j = 0; j < n - i - 1; j++) {

            if(strcmp(students[j].surname,
                      students[j + 1].surname) > 0) {

                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    printf("\nМасив відсортовано!\n");
}

// Виведення таблиці
void printStudents(struct Student *students, int n) {
    int i, j;

    printf("\n====================================================================\n");
    printf("                         Список студентів\n");
    printf("====================================================================\n");

    printf("%-15s %-5s %-5s %-5s %-5s %-5s\n",
           "Прізвище",
           "П1", "П2", "П3", "П4", "П5");

    printf("--------------------------------------------------------------------\n");

    for(i = 0; i < n; i++) {

        printf("%-15s ", students[i].surname);

        for(j = 0; j < 5; j++) {
            printf("%-5d ", students[i].grades[j]);
        }

        printf("\n");
    }

    printf("====================================================================\n");
}

// Середній бал
void averageGrades(struct Student *students, int n) {
    int i, j;
    float average;

    printf("\nСередній бал по предметах:\n");

    for(j = 0; j < 5; j++) {

        average = 0;

        for(i = 0; i < n; i++) {
            average += students[i].grades[j];
        }

        average = average / n;

        printf("Предмет %d = %.2f\n", j + 1, average);
    }
}

// Запис у файл
void saveToFile(struct Student *students, int n) {

    FILE *file = fopen("students.txt", "w");

    int i, j;

    if(file == NULL) {
        printf("Помилка відкриття файлу!\n");
        return;
    }

    fprintf(file, "%d\n", n);

    for(i = 0; i < n; i++) {

        fprintf(file, "%s\n", students[i].surname);

        for(j = 0; j < 5; j++) {
            fprintf(file, "%d ", students[i].grades[j]);
        }

        fprintf(file, "\n");
    }

    fclose(file);

    printf("\nДані записані у файл students.txt\n");
}

// Читання з файлу
void loadFromFile(struct Student **students, int *n) {

    FILE *file = fopen("students.txt", "r");

    int i, j;

    if(file == NULL) {
        printf("Файл не знайдено!\n");
        return;
    }

    fscanf(file, "%d", n);

    *students = (struct Student*)malloc((*n) * sizeof(struct Student));

    if(*students == NULL) {
        printf("Помилка виділення пам'яті!\n");
        fclose(file);
        return;
    }

    getchar();

    for(i = 0; i < *n; i++) {

        fscanf(file, "%s", (*students)[i].surname);

        for(j = 0; j < 5; j++) {
            fscanf(file, "%d", &(*students)[i].grades[j]);
        }
    }

    fclose(file);

    printf("\nДані з файлу зчитано успішно!\n");
}

// Меню
void menu() {

    struct Student *students = NULL;

    int n = 0;
    int choice;

    do {

        printf("\n=========== МЕНЮ ===========\n");
        printf("1. Ввести дані\n");
        printf("2. Відсортувати студентів\n");
        printf("3. Вивести таблицю\n");
        printf("4. Середній бал\n");
        printf("5. Записати у файл\n");
        printf("6. Зчитати з файлу\n");
        printf("7. Вихід\n");

        printf("Ваш вибір: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:

                printf("Введіть кількість студентів: ");
                scanf("%d", &n);

                students = (struct Student*)malloc(n * sizeof(struct Student));

                if(students == NULL) {
                    printf("Помилка пам'яті!\n");
                    return;
                }

                inputStudents(students, n);

                break;

            case 2:

                if(students == NULL) {
                    printf("Немає даних!\n");
                }
                else {
                    sortStudents(students, n);
                }

                break;

            case 3:

                if(students == NULL) {
                    printf("Немає даних!\n");
                }
                else {
                    printStudents(students, n);
                }

                break;

            case 4:

                if(students == NULL) {
                    printf("Немає даних!\n");
                }
                else {
                    averageGrades(students, n);
                }

                break;

            case 5:

                if(students == NULL) {
                    printf("Немає даних для запису!\n");
                }
                else {
                    saveToFile(students, n);
                }

                break;

            case 6:

                loadFromFile(&students, &n);

                break;

            case 7:

                printf("Програма завершена.\n");

                break;

            default:

                printf("Неправильний вибір!\n");
        }

    } while(choice != 7);

    free(students);
}

// Головна функція
int main() {

    menu();

    return 0;
}