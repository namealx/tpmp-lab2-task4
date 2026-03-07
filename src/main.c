/* main.c */
/* Автор: Юранов Никита, группа 12 */

/*
 * КЛИЕНТ: ГЛАВНАЯ ПРОГРАММА
 * 
 * Работа с данными об областях:
 * - Ввод данных с клавиатуры
 * - Вывод на экран
 * - Фильтрация по населению (< 1.2 млн)
 * - Сохранение в файл
 * - Загрузка из файла
 */

#include "../include/region.h"
#include <stdlib.h>

int main(void)
{
    Region regions[MAX_REGIONS];
    Region filtered_regions[MAX_REGIONS];
    int count = 0;
    int filtered_count = 0;
    int choice;
    char buffer[10];
    char filename[MAX_STRING];
    
    printf("========================================\n");
    printf("Лабораторная работа 2, задание 4\n");
    printf("Вариант 23\n");
    printf("Автор: Юранов Никита, группа 12\n");
    printf("========================================\n");
    
    while (1)
    {
        printf("\nМЕНЮ:\n");
        printf("1. Ввод данных об областях (с клавиатуры)\n");
        printf("2. Вывести все данные на экран\n");
        printf("3. Найти области с населением < 1.2 млн\n");
        printf("4. Сохранить данные в файл\n");
        printf("5. Загрузить данные из файла\n");
        printf("6. Показать статистику\n");
        printf("7. Выход\n");
        printf("Выберите действие (1-7): ");
        
        fgets(buffer, sizeof(buffer), stdin);
        choice = atoi(buffer);
        
        switch (choice)
        {
            case 1:
                input_regions(regions, &count);
                break;
                
            case 2:
                print_all_regions(regions, count);
                break;
                
            case 3:
                if (count == 0)
                {
                    printf("\nНет данных. Сначала введите данные (пункт 1).\n");
                    break;
                }
                
                find_regions_by_population(regions, count, POPULATION_THRESHOLD, 
                                           filtered_regions, &filtered_count);
                
                printf("\nОБЛАСТИ С НАСЕЛЕНИЕМ < 1.2 МЛН\n");
                printf("Порог: %d (%.2f млн)\n", 
                       POPULATION_THRESHOLD, POPULATION_THRESHOLD / 1000000.0);
                
                if (filtered_count > 0)
                {
                    print_all_regions(filtered_regions, filtered_count);
                    
                    printf("\nСохранить результаты в файл? (y/n): ");
                    fgets(buffer, sizeof(buffer), stdin);
                    if (buffer[0] == 'y' || buffer[0] == 'Y')
                    {
                        printf("Введите имя файла для сохранения: ");
                        safe_string_input(filename, MAX_STRING);
                        save_regions_to_file(filename, filtered_regions, filtered_count);
                    }
                }
                else
                {
                    printf("Области с населением меньше 1.2 млн не найдены\n");
                }
                break;
                
            case 4:
                if (count == 0)
                {
                    printf("\nНет данных для сохранения. Сначала введите данные.\n");
                    break;
                }
                
                printf("Введите имя файла для сохранения: ");
                safe_string_input(filename, MAX_STRING);
                save_regions_to_file(filename, regions, count);
                break;
                
            case 5:
                printf("Введите имя файла для загрузки: ");
                safe_string_input(filename, MAX_STRING);
                load_regions_from_file(filename, regions, &count);
                break;
                
            case 6:
                print_statistics(regions, count);
                break;
                
            case 7:
                printf("\nПрограмма завершена.\n");
                return 0;
                
            default:
                printf("\nНеверный выбор. Пожалуйста, введите 1-7.\n");
        }
    }
    
    return 0;
}
