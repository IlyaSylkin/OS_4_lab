#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contract.h"

int main() {
    char input[256];
    printf("Программа со статической линковкой\n");
    printf("Команды:\n");
    printf("  0 - информация о реализации\n");
    printf("  1 A B - подсчет простых чисел в диапазоне [A, B]\n");
    printf("  2 a1 a2 ... an 0 - сортировка массива (0 в конце обязательно!)\n");
    printf("  exit - выход\n\n");
    
    while (1) {
        printf("> ");
        if (!fgets(input, sizeof(input), stdin)) {
            break;
        }
        
        input[strcspn(input, "\n")] = 0;
        
        if (strcmp(input, "exit") == 0) {
            break;
        }
        
        if (input[0] == '0') {
            printf("Эта программа статически слинкована с одной реализацией.\n");
            printf("Переключение реализаций недоступно.\n");
            printf("Для использования другой реализации запустите другую программу.\n");
        }
        else if (input[0] == '1') {
            int A, B;
            if (sscanf(input, "1 %d %d", &A, &B) == 2) {
                int result = PrimeCount(A, B);
                printf("PrimeCount(%d, %d) = %d\n", A, B, result);
            } else {
                printf("Ошибка: неверные аргументы. Используйте: 1 A B\n");
            }
        }
        else if (input[0] == '2') {
            int array[100];
            int count = 0;
            char* token = strtok(input + 1, " ");

            while (token != NULL && count < 99) {
                int num = atoi(token);
                if (num == 0 && strcmp(token, "0") == 0) {
                    array[count] = 0;
                    break;
                }
                array[count++] = num;
                token = strtok(NULL, " ");
            }
            
            if (count == 0) {
                printf("Ошибка: массив пуст или неверный формат\n");
                printf("Пример: 2 5 3 8 1 4 0\n");
            } else {
                //0 в конец если его нет
                if (array[count-1] != 0) {
                    array[count] = 0;
                    count++;
                }
                
                printf("Исходный массив: ");
                for (int i = 0; i < count-1; i++) { // count-1 чтобы не показывать завершающий 0
                    printf("%d ", array[i]);
                }
                printf("\n");

                int* sorted = Sort(array);
                
                printf("Отсортированный массив: ");
                int i = 0;
                while (sorted[i] != 0 && i < count) {
                    printf("%d ", sorted[i]);
                    i++;
                }
                printf("\n");
            }
        }
        else {
            printf("Неизвестная команда\n");
            printf("Доступные команды: 0, 1 A B, 2 a1 a2 ... an 0, exit\n");
        }
    }
    
    return 0;
}