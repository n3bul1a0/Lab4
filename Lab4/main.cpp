#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char name[50];
    int age;
};

int main(void)
{
    // инициализация при объявлении
    struct Student s1 = {"Anna", 19};

    // изменение полей через точку
    s1.age = 20;
    printf("%s, %d\n", s1.name, s1.age);

    // копирование структуры
    struct Student s2 = s1;
    strcpy(s2.name, "Maria");
    printf("%s, %d\n", s2.name, s2.age);

    // указатель на структуру, оператор ->
    struct Student *p = &s1;
    p->age = 21;
    printf("%s, %d\n", p->name, p->age);

    // структура в динамической памяти
    struct Student *s3 = (struct Student *)malloc(sizeof(struct Student));
    if (s3 == NULL)
        return 1;
    strcpy(s3->name, "Ivan");
    s3->age = 18;
    printf("%s, %d\n", s3->name, s3->age);
    free(s3);

    return 0;
}