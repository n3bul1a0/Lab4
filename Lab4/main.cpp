#include <stdio.h>
#include <stdlib.h>

// struct point {
//     int x;
//     int y;
//     struct point *next;
// };

// int main()
// {
//     struct point *el_a = (struct point *)malloc(sizeof(struct point));
//     struct point *el_b = (struct point *)malloc(sizeof(struct point));
//     struct point *el_c = (struct point *)malloc(sizeof(struct point));
//     el_a->x = 1; el_a->y = 2;
//     el_b->x = 4; el_b->y = 5;
//     el_c->x = 3; el_c->y = 6;
//     el_a->next = el_b;
//     el_b->next = el_c;
//     el_c->next = NULL;
//
//     struct point *head = el_a;
//     struct point *ptrIx = head;
//     while (ptrIx) {
//         printf("point(%d,%d)\n", ptrIx->x, ptrIx->y);
//         ptrIx = ptrIx->next;
//     }
//     free(el_a); free(el_b); free(el_c);
//     return 0;
// }

// void addToHead1(struct point *list, int x, int y)
// {
//     struct point *PtrIx = (struct point *)malloc(sizeof(struct point));
//     if (PtrIx) {
//         PtrIx->x = x;
//         PtrIx->y = y;
//         PtrIx->next = list;
//         list = PtrIx;
//     }
// }
//
// struct point * addToHead2(struct point *list, int x, int y)
// {
//     struct point *PtrIx = (struct point *)malloc(sizeof(struct point));
//     if (PtrIx) {
//         PtrIx->x = x;
//         PtrIx->y = y;
//         PtrIx->next = list;
//         list = PtrIx;
//         return PtrIx;
//     }
//     return NULL;
// }
//
// bool addToHead3(struct point **list, int x, int y)
// {
//     struct point *PtrIx = (struct point *)malloc(sizeof(struct point));
//     if (PtrIx) {
//         PtrIx->x = x;
//         PtrIx->y = y;
//         PtrIx->next = *list;
//         *list = PtrIx;
//         return true;
//     }
//     return false;
// }
//
// struct point * addToHead4(struct point **list, int x, int y)
// {
//     struct point *PtrIx = (struct point *)malloc(sizeof(struct point));
//     if (PtrIx) {
//         PtrIx->x = x;
//         PtrIx->y = y;
//         PtrIx->next = *list;
//         *list = PtrIx;
//         return PtrIx;
//     }
//     return NULL;
// }
//
// int main()
// {
//     struct point *head = NULL;
//     addToHead1(head, 1, 1);
//     printf("after 1: %s\n", head ? "not empty" : "empty");
//     head = addToHead2(head, 2, 2);
//     addToHead3(&head, 3, 3);
//     addToHead4(&head, 4, 4);
//     for (struct point *p = head; p; p = p->next)
//         printf("point(%d,%d)\n", p->x, p->y);
//     return 0;
// }

// struct point *addToTail(struct point **list, int x, int y)
// {
//     struct point *PtrIx = (struct point *)malloc(sizeof(struct point));
//     if (PtrIx) {
//         PtrIx->x = x;
//         PtrIx->y = y;
//         PtrIx->next = NULL;
//         if (*list == NULL)
//             *list = PtrIx;
//         else {
//             struct point *current = *list;
//             for (; current->next; current = current->next);
//             current->next = PtrIx;
//         }
//     }
//     return PtrIx;
// }
//
// int main()
// {
//     struct point *head = NULL;
//     for (int ix = 0; ix < 10; ix++)
//         addToTail(&head, ix, ix);
//     for (struct point *p = head; p; p = p->next)
//         printf("point(%d,%d)\n", p->x, p->y);
//     return 0;
// }

// int main()
// {
//     struct point c = {2, 2, NULL};
//     struct point b = {1, 1, &c};
//     struct point a = {0, 0, &b};
//     struct point *head = &a;
//     int xx = 2, yy = 2;
//
//     struct point *current = head;
//     while (current && (current->x != xx || current->y != yy))
//         current = current->next;
//
//     struct point added = {7, 7, NULL};
//     if (current) {
//         added.next = current->next;
//         current->next = &added;
//     }
//     for (struct point *p = head; p; p = p->next)
//         printf("point(%d,%d)\n", p->x, p->y);
//     return 0;
// }

struct Node {
    int value;
    struct Node *next;
};

void addToHead(struct Node **head, int value)
{
    struct Node *p = (struct Node *)malloc(sizeof(struct Node));
    if (p == NULL)
        return;
    p->value = value;
    p->next = *head;
    *head = p;
}

void addToTail(struct Node **head, int value)
{
    if (*head == NULL) {
        addToHead(head, value);
        return;
    }
    struct Node *current = *head;
    while (current->next)
        current = current->next;
    addToHead(&current->next, value);
}

// добавление перед элементом со значением x
void addBefore(struct Node **head, int x, int value)
{
    if (*head == NULL)
        return;
    if ((*head)->value == x) {
        addToHead(head, value);
        return;
    }
    struct Node *current = *head;
    while (current->next && current->next->value != x)
        current = current->next;
    if (current->next)
        addToHead(&current->next, value);
}

void printList(struct Node *head)
{
    while (head) {
        printf("%d ", head->value);
        head = head->next;
    }
    printf("\n");
}

int main(void)
{
    struct Node *head = NULL;

    addToHead(&head, 20);
    addToHead(&head, 10);
    addToTail(&head, 40);
    printList(head);            // 10 20 40

    addBefore(&head, 40, 30);
    printList(head);            // 10 20 30 40

    while (head) {
        struct Node *tmp = head;
        head = head->next;
        free(tmp);
    }
    return 0;
}

//Функция с void и struct point *list не работает, потому что в неё передаётся
//копия указателя. Внутри функции мы меняем эту копию, а head в main остаётся старым
//Ещё память под новый элемент теряется, потому что мы не можем её освободить
//Остальные три работаю
//Та, что возвращает struct point * и принимает struct point *list, работает, только если написать head = addToHead(head, x, y)
//Но если память не выделится, она вернёт NULL, и мы потеряем список
//Больше всего возможностей у функции struct point * с **list

//Сначала надо проверить, что current не NULL, и только потом смотреть на x и y
//Если первое условие в && ложное, остальное уже не проверяется
//А если сделать наоборот и дойти до конца списка мы обратимся к полю через NULL, и программа скорее всего упадёт

//Да, добавится правильно
