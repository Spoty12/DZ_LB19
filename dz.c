
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

#define MAX 10

// Структура даты рождения
struct Date
{
    int day;
    int month;
    int year;
};

// Структура сотрудника
struct Employee
{
    char surname[30];
    char name[30];
    char patronymic[30];
    char position[30];
    double salary;
    struct Date birthDate;
};

// Функция записи массива структур в файл
void writeToFile(struct Employee employees[], int n)
{
    FILE* file = fopen("employees.txt", "w");

    if (file == NULL)
    {
        printf("Ошибка открытия файла!\n");
        return;
    }

    for (int i = 0; i < n; i++)
    {
        fprintf(file, "%s %s %s %s %.2f %d %d %d\n",
            employees[i].surname,
            employees[i].name,
            employees[i].patronymic,
            employees[i].position,
            employees[i].salary,
            employees[i].birthDate.day,
            employees[i].birthDate.month,
            employees[i].birthDate.year);
    }

    fclose(file);

    printf("\nДанные успешно записаны в файл employees.txt\n");
}

int main()
{
    setlocale(LC_ALL, "Russian");

    struct Employee employees[MAX];
    int n;

    printf("Введите количество сотрудников (от 5 до 10): ");
    scanf("%d", &n);

    if (n < 5 || n > 10)
    {
        printf("Ошибка! Количество должно быть от 5 до 10.\n");
        return 1;
    }

    // Ввод данных сотрудников
    for (int i = 0; i < n; i++)
    {
        printf("\n======= Сотрудник №%d =======\n", i + 1);

        printf("Фамилия: ");
        scanf("%29s", employees[i].surname);

        printf("Имя: ");
        scanf("%29s", employees[i].name);

        printf("Отчество: ");
        scanf("%29s", employees[i].patronymic);

        printf("Должность: ");
        scanf("%29s", employees[i].position);

        printf("Зарплата: ");
        scanf("%lf", &employees[i].salary);

        printf("Дата рождения (день месяц год): ");
        scanf("%d %d %d",
            &employees[i].birthDate.day,
            &employees[i].birthDate.month,
            &employees[i].birthDate.year);
    }

    // Запись данных в файл
    writeToFile(employees, n);

    return 0;
}
