#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Структура студента
struct Student {
    char surname[50];
    int grades[5];
};
void inputStudents(struct Student *students, int n) {
    int i, j;

    for(i = 0; i < n; i++) {
        printf("\nСтудент %d\n", i + 1);

        getchar();

        printf("Введіть прізвище: ");
        fgets(students[i].surname, sizeof(students[i].surname), stdin);

        // Видалення Enter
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
}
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
// Середній бал по кожному предмету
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

void menu() {
    struct Student *students = NULL;
    int n;
    int choice;

    do {
        printf("\n========== МЕНЮ ==========\n");
        printf("1. Створити масив студентів\n");
        printf("2. Відсортувати за прізвищем\n");
        printf("3. Вивести таблицю\n");
        printf("4. Середній бал по предметах\n");
        printf("5. Вихід\n");

        printf("Ваш вибір: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:

                printf("Введіть кількість студентів: ");
                scanf("%d", &n);

                // Динамічна пам'ять
                students = (struct Student*)malloc(n * sizeof(struct Student));

                if(students == NULL) {
                    printf("Помилка виділення пам'яті!\n");
                    return;
                }

                inputStudents(students, n);
                break;

            case 2:

                if(students == NULL) {
                    printf("Спочатку введіть дані!\n");
                }
                else {
                    sortStudents(students, n);
                    printf("Масив відсортовано!\n");
                }

                break;

            case 3:

                if(students == NULL) {
                    printf("Немає даних для виведення!\n");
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

                printf("Програма завершена.\n");
                break;

            default:

                printf("Неправильний вибір!\n");
        }

    } while(choice != 5);

    free(students);
}

int main() {

    menu();

    return 0;
}