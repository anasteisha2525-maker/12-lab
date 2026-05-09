#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 3
// Структура для зберігання даних про елемент
struct Element {
    int atomicNumber;
    char name[30];
    int massNumber;
    int halfLife;
};

void inputElements(struct Element *elements, int n) {
    int i;

    for(i = 0; i < n; i++) {
        printf("\nЕлемент %d\n", i + 1);

        printf("Атомний номер: ");
        scanf("%d", &elements[i].atomicNumber);

        getchar();

        printf("Назва: ");
        fgets(elements[i].name, sizeof(elements[i].name), stdin);

        // Видалення символу Enter
        elements[i].name[strcspn(elements[i].name, "\n")] = '\0';

        printf("Масове число: ");
        scanf("%d", &elements[i].massNumber);

        printf("Період піврозпаду (років): ");
        scanf("%d", &elements[i].halfLife);
    }
}
// Сортування за атомним номером
void sortElements(struct Element *elements, int n) {
    int i, j;
    struct Element temp;

    for(i = 0; i < n - 1; i++) {
        for(j = 0; j < n - i - 1; j++) {
            if(elements[j].atomicNumber > elements[j + 1].atomicNumber) {
                temp = elements[j];
                elements[j] = elements[j + 1];
                elements[j + 1] = temp;
            }
        }
    }
}

// Виведення таблиці
void printTable(struct Element *elements, int n) {
    int i;

    printf("\n===============================================================\n");
    printf("                 Штучно отримані елементи\n");
    printf("===============================================================\n");

    printf("%-15s %-15s %-15s %-25s\n",
           "Атомний номер",
           "Назва",
           "Масове число",
           "Період піврозпаду");

    printf("---------------------------------------------------------------\n");

    for(i = 0; i < n; i++) {
        printf("%-15d %-15s %-15d %-25d\n",
               elements[i].atomicNumber,
               elements[i].name,
               elements[i].massNumber,
               elements[i].halfLife);
    }

    printf("===============================================================\n");
}

void menu() {
    struct Element elements[N];
    int choice;

    do {
        printf("\n========== МЕНЮ ==========\n");
        printf("1. Ввести дані\n");
        printf("2. Відсортувати дані\n");
        printf("3. Вивести таблицю\n");
        printf("4. Вихід\n");
        printf("Ваш вибір: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                inputElements(elements, N);
                break;

            case 2:
                sortElements(elements, N);
                printf("\nДані відсортовано!\n");
                break;

            case 3:
                printTable(elements, N);
                break;

            case 4:
                printf("\nПрограма завершена.\n");
                break;

            default:
                printf("\nНеправильний вибір!\n");
        }

    } while(choice != 4);
}

int main() {
    menu();
    return 0;
}