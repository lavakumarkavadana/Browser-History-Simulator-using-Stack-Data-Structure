#include <stdio.h>
#include <string.h>

#define MAX 100
#define URL_LEN 50

// Stack structure
typedef struct {
    char urls[MAX][URL_LEN];
    int top;
} Stack;

// Initialize stack
void init(Stack *s) {
    s->top = -1;
}

// Push URL
void push(Stack *s, char *url) {
    if (s->top < MAX - 1) {
        strcpy(s->urls[++s->top], url);
    }
}

// Pop URL
char* pop(Stack *s) {
    if (s->top >= 0)
        return s->urls[s->top--];
    return NULL;
}

// Check empty
int isEmpty(Stack *s) {
    return s->top == -1;
}

int main() {
    Stack backStack, forwardStack;
    init(&backStack);
    init(&forwardStack);

    char currentPage[URL_LEN] = "home";
    int choice;
    char newPage[URL_LEN];

    while (1) {
        printf("\n\n=== Browser History System ===\n");
        printf("Current Page: %s\n", currentPage);
        printf("1. Visit new page\n");
        printf("2. Back\n");
        printf("3. Forward\n");
        printf("4. Exit\n");
        printf("Choose option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter URL: ");
                scanf("%s", newPage);

                push(&backStack, currentPage);
                strcpy(currentPage, newPage);

                init(&forwardStack); // clear forward history
                break;

            case 2:
                if (!isEmpty(&backStack)) {
                    push(&forwardStack, currentPage);
                    strcpy(currentPage, pop(&backStack));
                } else {
                    printf("No pages in BACK history!\n");
                }
                break;

            case 3:
                if (!isEmpty(&forwardStack)) {
                    push(&backStack, currentPage);
                    strcpy(currentPage, pop(&forwardStack));
                } else {
                    printf("No pages in FORWARD history!\n");
                }
                break;

            case 4:
                return 0;

            default:
                printf("Invalid option\n");
        }
    }

    return 0;
}