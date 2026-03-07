/* region.h */
/* Автор: Юранов Никита, группа 12 */

#ifndef REGION_H
#define REGION_H

/*
 * ИНТЕРФЕЙС МОДУЛЯ РАБОТЫ С ДАННЫМИ ОБ ОБЛАСТЯХ
 */

#include <stdio.h>

/* Константы */
#define MAX_REGIONS 10          /* Максимальное количество областей */
#define MAX_STRING 100          /* Максимальная длина строк */
#define POPULATION_THRESHOLD 1200000  /* 1.2 млн жителей (порог для фильтрации) */

/*
 * Структура для хранения информации об области
 */
typedef struct {
    char name[MAX_STRING];           /* Название области */
    char center[MAX_STRING];         /* Областной центр */
    int total_population;             /* Общая численность населения */
    int male_population;               /* Численность мужчин */
    int female_population;             /* Численность женщин */
    double area;                        /* Площадь территории (км²) */
    char governor[MAX_STRING];         /* Руководитель областной администрации */
} Region;

/*
 * ФУНКЦИИ ДЛЯ ВВОДА ДАННЫХ С КЛАВИАТУРЫ
 */

/*
 * Ввод информации об области с клавиатуры
 * Параметры: region - указатель на структуру для заполнения
 */
void input_region(Region *region);

/*
 * Создание массива областей (ввод с клавиатуры)
 * Параметры:
 *   regions - массив для заполнения
 *   count - указатель на переменную для сохранения количества
 */
void input_regions(Region regions[], int *count);

/*
 * ФУНКЦИИ ДЛЯ ВЫВОДА НА ЭКРАН
 */

/*
 * Вывод информации об одной области на экран
 * Параметры: region - структура для вывода
 *            index - номер области (для нумерации)
 */
void print_region(Region region, int index);

/*
 * Вывод всех данных об областях на экран
 * Параметры: regions - массив с данными
 *            count - количество записей
 */
void print_all_regions(Region regions[], int count);

/*
 * ФУНКЦИИ ДЛЯ ОБРАБОТКИ ДАННЫХ
 */

/*
 * Поиск областей с населением меньше порогового значения
 * Параметры:
 *   regions - исходный массив
 *   count - количество записей
 *   threshold - пороговое значение населения
 *   result - массив для сохранения результатов
 *   result_count - указатель для сохранения количества найденных
 */
void find_regions_by_population(Region regions[], int count, 
                                 int threshold, Region result[], 
                                 int *result_count);

/*
 * Вывод статистики по данным
 * Параметры: regions - массив с данными
 *            count - количество записей
 */
void print_statistics(Region regions[], int count);

/*
 * ФУНКЦИИ ДЛЯ РАБОТЫ С ФАЙЛАМИ (СОХРАНЕНИЕ РЕЗУЛЬТАТОВ)
 */

/*
 * Сохранение данных об областях в файл
 * Параметры:
 *   filename - имя файла для записи
 *   regions - массив с данными
 *   count - количество записей
 * Возвращает: 0 при успехе, -1 при ошибке
 */
int save_regions_to_file(const char filename[], Region regions[], int count);

/*
 * Загрузка данных об областях из файла
 * Параметры: 
 *   filename - имя файла для чтения
 *   regions - массив для загрузки данных
 *   count - указатель для сохранения количества загруженных записей
 * Возвращает: 0 при успехе, -1 при ошибке
 */
int load_regions_from_file(const char filename[], Region regions[], int *count);

/*
 * Безопасный ввод строки с удалением символа новой строки
 */
void safe_string_input(char buffer[], int size);

#endif /* REGION_H */
