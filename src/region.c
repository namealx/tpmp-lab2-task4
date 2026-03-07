/* region.c */
/* Автор: Юранов Никита, группа 12 */

/*
 * СЕРВЕР: РЕАЛИЗАЦИЯ ФУНКЦИЙ ДЛЯ РАБОТЫ С ОБЛАСТЯМИ
 */

#include "../include/region.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

/*
 * ПРИВАТНЫЕ ФУНКЦИИ
 */

/*
 * Безопасный ввод строки с удалением символа новой строки
 */
void safe_string_input(char buffer[], int size)
{
    fgets(buffer, size, stdin);
    /* Удаляем \n в конце строки */
    buffer[strcspn(buffer, "\n")] = '\0';
}

/*
 * Безопасный ввод целого числа
 */
static int safe_int_input(const char prompt[])
{
    int value;
    char buffer[20];
    
    printf("%s", prompt);
    safe_string_input(buffer, sizeof(buffer));
    value = atoi(buffer);
    
    return value;
}

/*
 * Безопасный ввод числа с плавающей точкой
 */
static double safe_double_input(const char prompt[])
{
    double value;
    char buffer[20];
    
    printf("%s", prompt);
    safe_string_input(buffer, sizeof(buffer));
    value = atof(buffer);
    
    return value;
}

/*
 * ПУБЛИЧНЫЕ ФУНКЦИИ - ВВОД С КЛАВИАТУРЫ
 */

/*
 * Ввод информации об одной области с клавиатуры
 */
void input_region(Region *region)
{
    printf("\n--- Ввод данных об области ---\n");
    
    printf("Название области: ");
    safe_string_input(region->name, MAX_STRING);
    
    printf("Областной центр: ");
    safe_string_input(region->center, MAX_STRING);
    
    region->total_population = safe_int_input("Население всего: ");
    region->male_population = safe_int_input("Население (мужчины): ");
    region->female_population = safe_int_input("Население (женщины): ");
    
    /* Проверка суммы населения */
    if (region->male_population + region->female_population != region->total_population)
    {
        printf("ВНИМАНИЕ: Сумма мужчин и женщин (%d) не равна общему населению (%d)\n",
               region->male_population + region->female_population,
               region->total_population);
        printf("Будет использовано общее население = %d\n", 
               region->male_population + region->female_population);
        region->total_population = region->male_population + region->female_population;
    }
    
    region->area = safe_double_input("Площадь территории (км²): ");
    
    printf("Руководитель областной администрации: ");
    safe_string_input(region->governor, MAX_STRING);
}

/*
 * Создание массива областей (ввод с клавиатуры)
 */
void input_regions(Region regions[], int *count)
{
    int i;
    int num_regions;
    char buffer[MAX_STRING];
    
    printf("\n=== ВВОД ДАННЫХ ОБ ОБЛАСТЯХ ===\n");
    printf("Введите количество областей (макс. %d): ", MAX_REGIONS);
    safe_string_input(buffer, sizeof(buffer));
    num_regions = atoi(buffer);
    
    /* Проверка на максимальное количество */
    if (num_regions > MAX_REGIONS)
    {
        printf("Количество областей ограничено %d\n", MAX_REGIONS);
        num_regions = MAX_REGIONS;
    }
    
    /* Ввод данных для каждой области */
    for (i = 0; i < num_regions; i++)
    {
        printf("\n--- Область %d из %d ---", i + 1, num_regions);
        input_region(&regions[i]);
    }
    
    *count = num_regions;
    printf("\nДобавлено %d областей\n", *count);
}

/*
 * ПУБЛИЧНЫЕ ФУНКЦИИ - ВЫВОД НА ЭКРАН
 */

/*
 * Вывод информации об одной области на экран
 */
void print_region(Region region, int index)
{
    printf("----------------------------------------------------------\n");
    printf("Область %d: %s\n", index, region.name);
    printf("  Областной центр: %s\n", region.center);
    printf("  Население: %d (мужчины: %d, женщины: %d)\n", 
           region.total_population, region.male_population, region.female_population);
    printf("  Площадь: %.2f км²\n", region.area);
    printf("  Руководитель: %s\n", region.governor);
}

/*
 * Вывод всех данных об областях на экран в виде таблицы
 */
void print_all_regions(Region regions[], int count)
{
    int i;
    
    if (count == 0)
    {
        printf("\nНет данных для отображения\n");
        return;
    }
    
    printf("\n=== ДАННЫЕ ОБ ОБЛАСТЯХ ===\n");
    printf("----------------------------------------------------------\n");
    printf("%-3s %-15s %-15s %15s %10s %10s %10s %-20s\n",
           "№", "Область", "Центр", "Население", "Мужчины", "Женщины", 
           "Площадь", "Руководитель");
    printf("----------------------------------------------------------\n");
    
    for (i = 0; i < count; i++)
    {
        printf("%-3d %-15s %-15s %15d %10d %10d %10.2f %-20s\n",
               i + 1,
               regions[i].name,
               regions[i].center,
               regions[i].total_population,
               regions[i].male_population,
               regions[i].female_population,
               regions[i].area,
               regions[i].governor);
    }
    printf("----------------------------------------------------------\n");
    printf("Всего областей: %d\n", count);
}

/*
 * ПУБЛИЧНЫЕ ФУНКЦИИ - ОБРАБОТКА ДАННЫХ
 */

/*
 * Поиск областей с населением меньше порога
 */
void find_regions_by_population(Region regions[], int count, 
                                 int threshold, Region result[], 
                                 int *result_count)
{
    int i;
    int j = 0;
    
    for (i = 0; i < count; i++)
    {
        if (regions[i].total_population < threshold)
        {
            result[j] = regions[i];
            j++;
        }
    }
    
    *result_count = j;
}

/*
 * Вывод статистики по данным
 */
void print_statistics(Region regions[], int count)
{
    int i;
    int total_population = 0;
    int total_male = 0;
    int total_female = 0;
    double total_area = 0;
    
    if (count == 0)
    {
        printf("\nНет данных для статистики\n");
        return;
    }
    
    /* Суммируем все показатели */
    for (i = 0; i < count; i++)
    {
        total_population += regions[i].total_population;
        total_male += regions[i].male_population;
        total_female += regions[i].female_population;
        total_area += regions[i].area;
    }
    
    printf("\n=== СТАТИСТИКА ===\n");
    printf("Всего областей: %d\n", count);
    printf("Общее население: %d (%.2f млн)\n", 
           total_population, total_population / 1000000.0);
    printf("Мужчин: %d (%.1f%%)\n", 
           total_male, (double)total_male / total_population * 100);
    printf("Женщин: %d (%.1f%%)\n", 
           total_female, (double)total_female / total_population * 100);
    printf("Общая площадь: %.2f тыс. км²\n", total_area / 1000);
    printf("Средняя плотность населения: %.1f чел/км²\n", 
           (double)total_population / total_area);
}

/*
 * ПУБЛИЧНЫЕ ФУНКЦИИ - РАБОТА С ФАЙЛАМИ (СОХРАНЕНИЕ)
 */

/*
 * Сохранение данных в файл
 */
int save_regions_to_file(const char filename[], Region regions[], int count)
{
    FILE *file;
    int i;
    
    file = fopen(filename, "w");
    if (file == NULL)
    {
        printf("Ошибка: не удается создать файл %s\n", filename);
        return -1;
    }
    
    /* Записываем заголовок */
    fprintf(file, "Область,Областной центр,Население всего,Мужчины,Женщины,Площадь,Руководитель\n");
    
    /* Записываем данные */
    for (i = 0; i < count; i++)
    {
        fprintf(file, "%s,%s,%d,%d,%d,%.2f,%s\n",
                regions[i].name,
                regions[i].center,
                regions[i].total_population,
                regions[i].male_population,
                regions[i].female_population,
                regions[i].area,
                regions[i].governor);
    }
    
    fclose(file);
    printf("Сохранено %d записей в файл %s\n", count, filename);
    return 0;
}

/*
 * Загрузка данных из файла
 */
int load_regions_from_file(const char filename[], Region regions[], int *count)
{
    FILE *file;
    int i = 0;
    char buffer[512];
    
    file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("Ошибка: не удается открыть файл %s\n", filename);
        return -1;
    }
    
    /* Пропускаем заголовок */
    fgets(buffer, sizeof(buffer), file);
    
    /* Читаем данные */
    while (i < MAX_REGIONS && 
           fscanf(file, "%[^,],%[^,],%d,%d,%d,%lf,%[^\n]\n",
                  regions[i].name,
                  regions[i].center,
                  &regions[i].total_population,
                  &regions[i].male_population,
                  &regions[i].female_population,
                  &regions[i].area,
                  regions[i].governor) == 7)
    {
        i++;
    }
    
    fclose(file);
    *count = i;
    
    printf("Загружено %d записей из файла %s\n", *count, filename);
    return 0;
}
