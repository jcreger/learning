#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int num;
    struct node *next;
} node_s;

int main(void) {
    system("clear");
    printf("Hello World!\n");

    node_s n1, n2, n3;

    node_s *head = &n3;

    n3.next = &n2;
    n2.next = &n1;
    n1.next = NULL;

    n3.num = 3;
    n2.num = 2;
    n1.num = 1;

    while (head != NULL) {
        printf("%d\n", head->num);
        head = head->next;
    }

    return 0;
}
