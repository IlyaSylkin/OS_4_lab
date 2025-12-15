#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

typedef int (*PrimeCountFunc)(int, int); //псевдонима указатель на функцию
typedef int* (*SortFunc)(int*);

int main() {
    void* lib_handle = NULL; //Дескриптор загруж библиотеки
    PrimeCountFunc PrimeCount = NULL;
    SortFunc Sort = NULL;
    
    // Имена библиотек
    const char* libs[] = {
        "./libnaive_bubble.so",
        "./libsieve_quick.so"
    };
    int current_lib = 0; // тек библитек
    char* error;
    

    //Загружает дин библиотеку в память процесса, возвр "дескриптор"
    lib_handle = dlopen(libs[current_lib], RTLD_LAZY);
    if (!lib_handle) {
        fprintf(stderr, "Ошибка загрузки библиотеки: %s\n", dlerror());
        return 1;
    }
    
    // Получаем указатели на функции
    PrimeCount = (PrimeCountFunc)dlsym(lib_handle, "PrimeCount"); //Находит по имени
    Sort = (SortFunc)dlsym(lib_handle, "Sort");
    
    if ((error = dlerror()) != NULL) {
        fprintf(stderr, "Ошибка получения функций: %s\n", error);
        dlclose(lib_handle);
        return 1;
    }
    
    printf("Программа с динамической загрузкой библиотек\n");
    printf("Текущая реализация: %s\n", (current_lib == 0) ? 
           "Наивный алгоритм + Пузырьковая" : "Решето Эратосфена + Быстрая");
    printf("Команды:\n");
    printf("  0 - переключить реализацию\n");
    printf("  1 A B - подсчет простых чисел в диапазоне [A, B]\n");
    printf("  2 a1 a2 ... an 0 - сортировка массива (завершить массив 0)\n");
    printf("  exit - выход\n\n");
    
    char input[256];
    while (1) {
        printf("> ");
        if (!fgets(input, sizeof(input), stdin)) {
            break;
        }
        
        input[strcspn(input, "\n")] = 0; // замена конец строки
        
        if (strcmp(input, "exit") == 0) {
            break;
        }
        
        if (input[0] == '0') {
            dlclose(lib_handle);

            current_lib = (current_lib + 1) % 2;

            lib_handle = dlopen(libs[current_lib], RTLD_LAZY);
            if (!lib_handle) {
                fprintf(stderr, "Ошибка загрузки библиотеки: %s\n", dlerror());
                return 1;
            }
            
            // указатели на функции из нов библ
            PrimeCount = (PrimeCountFunc)dlsym(lib_handle, "PrimeCount");
            Sort = (SortFunc)dlsym(lib_handle, "Sort");
            
            if ((error = dlerror()) != NULL) {
                fprintf(stderr, "Ошибка получения функций: %s\n", error);
                dlclose(lib_handle);
                return 1;
            }
            
            printf("Переключено на реализацию: %s\n", 
                   (current_lib == 0) ? "Наивный алгоритм + Пузырьковая" : 
                   "Решето Эратосфена + Быстрая");
        }
        // PrimeCount
        else if (input[0] == '1') {
            int A, B;
            if (sscanf(input, "1 %d %d", &A, &B) == 2) {
                int result = PrimeCount(A, B);
                printf("PrimeCount(%d, %d) = %d\n", A, B, result);
            } else {
                printf("Ошибка: неверные аргументы. Используйте: 1 A B\n");
            }
        }
        // Sort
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
                printf("Ошибка: массив пуст\n");
            } else {
                // 0 в конец если его нет
                if (array[count-1] != 0) {
                    array[count] = 0;
                }
                
                printf("Исходный массив: ");
                for (int i = 0; i < count; i++) {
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
        }
    }
    
    if (lib_handle) {
        dlclose(lib_handle);
    }
    
    return 0;
}