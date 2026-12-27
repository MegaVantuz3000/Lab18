#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <windows.h>

const char* days_of_week[] = {
    "Воскресенье", "Понедельник", "Вторник", "Среда",
    "Четверг", "Пятница", "Суббота"
};

const char* months[] = {
    "января", "февраля", "марта", "апреля", "мая", "июня",
    "июля", "августа", "сентября", "октября", "ноября", "декабря"
};

const char* roman_months[] = {
    "I", "II", "III", "IV", "V", "VI",
    "VII", "VIII", "IX", "X", "XI", "XII"
};

// задание 1
struct point {
    float x;
    float y;
    char name;
};

typedef struct point Point;

void put_point(Point z) {
    printf("point %c (%.1f, %.1f)", z.name, z.x, z.y);
}

float dist(Point z, Point w) {
    float dx = z.x - w.x;
    float dy = z.y - w.y;
    return sqrt(dx * dx + dy * dy);
}

Point midpoint(Point z, Point w) {
    Point mid;
    mid.x = (z.x + w.x) / 2;
    mid.y = (z.y + w.y) / 2;
    mid.name = 'M';
    return mid;
}

int quadrant(Point p) {
    if (p.x > 0 && p.y > 0) return 1;
    else if (p.x < 0 && p.y > 0) return 2;
    else if (p.x < 0 && p.y < 0) return 3;
    else if (p.x > 0 && p.y < 0) return 4;
    else return 0;
}

void task1() {
    Point a, b;

    printf("Задание 1\n\n");

    a.name = 'A';
    printf("Введите координаты точки A (x y): ");
    scanf("%f %f", &a.x, &a.y);

    b.name = 'B';
    printf("Введите координаты точки B (x y): ");
    scanf("%f %f", &b.x, &b.y);

    printf("\nТочка A: ");
    put_point(a);
    printf("\nТочка B: ");
    put_point(b);

    printf("\n\nРасстояние между точками A и B: %.2f\n", dist(a, b));

    Point mid = midpoint(a, b);
    printf("Середина отрезка AB: ");
    put_point(mid);
    printf("\n");

    int q = quadrant(a);
    if (q == 0) printf("Точка A на оси координат\n");
    else printf("Точка A в %d четверти\n", q);

    q = quadrant(b);
    if (q == 0) printf("Точка B на оси координат\n");
    else printf("Точка B в %d четверти\n", q);
}

void task2() {
    printf("\n\nЗадание 2\n\n");

    struct tm* mytime;
    time_t t;

    t = time(NULL);
    mytime = localtime(&t);

    printf("Московское время %02d:%02d:%02d\n",
        mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
    printf("Дата: %02d.%02d.%d\n",
        mytime->tm_mday, mytime->tm_mon + 1, mytime->tm_year + 1900);
}

void task2_2() {
    printf("\n\nЗадание 2.2\n\n");

    struct tm* mytime;
    time_t t;

    t = time(NULL);
    mytime = localtime(&t);

    int year = mytime->tm_year + 1900;
    int month = mytime->tm_mon + 1;
    int day = mytime->tm_mday;
    int hour = mytime->tm_hour;
    int min = mytime->tm_min;
    int sec = mytime->tm_sec;
    int wday = mytime->tm_wday;
    int yday = mytime->tm_yday;

    printf("1. День недели: %s\n", days_of_week[wday]);
    printf("2. Дата: %d/%d/%d\n", day, month, year);
    printf("3. %d %s\n", day, months[month - 1]);
    printf("4. Сегодня %d-й день %d года\n", yday + 1, year);

    int days_to_sunday = (7 - wday) % 7;
    if (days_to_sunday == 0) days_to_sunday = 7;
    printf("5. До воскресенья %d дней и %d часов\n",
        days_to_sunday, 24 - hour);

    int passed_min = (hour * 60 + min) - (8 * 60 + 30);
    if (passed_min > 0)
        printf("6. С первой пары прошло %d часов %d минут\n",
            passed_min / 60, passed_min % 60);
    else
        printf("6. Первая пара еще не началась\n");

    printf("7. До Нового года осталось %d месяцев и %d дней\n",
        12 - month, 31 - day);
    printf("8. До конца часа %d минут и %d секунд\n", 59 - min, 59 - sec);
    printf("9. До конца месяца %d дней, до конца года %d месяцев\n",
        30 - day, 12 - month);
    printf("10. %s %d\n", roman_months[month - 1], year);

    const char* season;
    if (month >= 3 && month <= 5) season = "весна";
    else if (month >= 6 && month <= 8) season = "лето";
    else if (month >= 9 && month <= 11) season = "осень";
    else season = "зима";
    printf("11. %s, '%d год\n", season, year % 100);

    int day_of_season;
    const char* season_name;
    if (month == 12) {
        season_name = "зимы";
        day_of_season = day;
    }
    else if (month == 1) {
        season_name = "зимы";
        day_of_season = 31 + day;
    }
    else if (month == 2) {
        season_name = "зимы";
        day_of_season = 31 + 31 + day;
    }
    else if (month == 9) {
        season_name = "осени";
        day_of_season = day;
    }
    else if (month == 10) {
        season_name = "осени";
        day_of_season = 30 + day;
    }
    else if (month == 11) {
        season_name = "осени";
        day_of_season = 30 + 31 + day;
    }
    else {
        season_name = "другого сезона";
        day_of_season = yday + 1;
    }
    printf("12. Идет %d-й день %s\n", day_of_season, season_name);
}

// задание 2.3
void print_centered(const char* text)
{
    int len = strlen(text);
    int width = 80;
    int padding = (width - len) / 2;
    int i;

    if (padding < 0) padding = 0;

    for (i = 0; i < padding; i++)
        printf(" ");

    printf("%s", text);

    int right_padding = width - padding - len;
    for (i = 0; i < right_padding; i++)
        printf(" ");

    printf("\n");
}

void print_border()
{
    int i;
    for (i = 0; i < 80; i++)
        printf(" ");
    printf("\n");
}

void task2_3()
{
    printf("\n\nЗадание 2.3\n\n");

    char buffer[100];

    struct tm* mytime;
    time_t t;
    t = time(NULL);
    mytime = localtime(&t);

    print_border();

    sprintf(buffer, "Текущее время и дата");
    print_centered(buffer);

    sprintf(buffer, "%02d:%02d:%02d  %02d.%02d.%d",
        mytime->tm_hour, mytime->tm_min, mytime->tm_sec,
        mytime->tm_mday, mytime->tm_mon + 1, mytime->tm_year + 1900);
    print_centered(buffer);

    sprintf(buffer, "День недели: %s", days_of_week[mytime->tm_wday]);
    print_centered(buffer);

    int month = mytime->tm_mon + 1;
    const char* season;
    if (month >= 3 && month <= 5) season = "Весна";
    else if (month >= 6 && month <= 8) season = "Лето";
    else if (month >= 9 && month <= 11) season = "Осень";
    else season = "Зима";

    sprintf(buffer, "Время года: %s", season);
    print_centered(buffer);

    print_border();
}

// дз вар 7
struct Train {
    int number;
    int arrival_hour;
    int arrival_min;
    int departure_hour;
    int departure_min;
    char direction[50];
    float distance;
};

typedef struct Train Train;

void input_train(Train* t)
{
    printf("Номер поезда: ");
    scanf("%d", &t->number);
    printf("Время прибытия (часы минуты): ");
    scanf("%d %d", &t->arrival_hour, &t->arrival_min);
    printf("Время отбытия (часы минуты): ");
    scanf("%d %d", &t->departure_hour, &t->departure_min);
    printf("Направление: ");
    scanf("%s", t->direction);
    printf("Расстояние (км): ");
    scanf("%f", &t->distance);
    printf("\n");
}

void print_train(Train t)
{
    printf("Поезд №%d: %s, %.0f км, прибытие %02d:%02d, отбытие %02d:%02d\n",
        t.number, t.direction, t.distance,
        t.arrival_hour, t.arrival_min, t.departure_hour, t.departure_min);
}

float travel_time_hours(Train t)
{
    int diff_min = (t.departure_hour * 60 + t.departure_min)
        - (t.arrival_hour * 60 + t.arrival_min);
    if (diff_min < 0)
        diff_min += 24 * 60;
    return (float)diff_min / 60.0;
}

float average_speed(Train t)
{
    float time = travel_time_hours(t);
    if (time <= 0) return 0;
    return t.distance / time;
}

void task_homework()
{
    Train trains[10];
    int n, i;

    printf("\n\nДз. Вариант 7 - Поезд\n\n");

    printf("Введите количество поездов (5-10): ");
    scanf("%d", &n);
    if (n < 1) n = 1;
    if (n > 10) n = 10;

    for (i = 0; i < n; i++)
    {
        printf("--- Поезд %d ---\n", i + 1);
        input_train(&trains[i]);
    }

    printf("\nВсе поезда и их средняя скорость:\n");
    printf("--------------------------------------------------\n");
    for (i = 0; i < n; i++)
    {
        print_train(trains[i]);
        printf("   Время в пути: %.2f ч, средняя скорость: %.1f км/ч\n",
            travel_time_hours(trains[i]), average_speed(trains[i]));
    }
    printf("--------------------------------------------------\n");

    int max_idx = 0;
    for (i = 1; i < n; i++)
    {
        if (average_speed(trains[i]) > average_speed(trains[max_idx]))
            max_idx = i;
    }
    printf("\nПоезд с максимальной средней скоростью:\n");
    print_train(trains[max_idx]);
    printf("Средняя скорость: %.1f км/ч\n", average_speed(trains[max_idx]));

    char dir[50];
    int found = 0;
    printf("\nВведите направление для поиска: ");
    scanf("%s", dir);
    printf("Поезда в направлении '%s':\n", dir);
    for (i = 0; i < n; i++)
    {
        if (strcmp(trains[i].direction, dir) == 0)
        {
            print_train(trains[i]);
            found = 1;
        }
    }
    if (!found) printf("Не найдено.\n");
}

int main()
{
    system("chcp 1251 > nul");
    setlocale(LC_ALL, "rus");

    task1();
    task2();
    task2_2();
    task2_3();
    task_homework();

    return 0;
}