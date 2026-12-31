#include <stdio.h>
#include <string.h>

int main(void) {
    char input[100];

    if (scanf("%99s", input) == 1) {
        if (strcmp(input, "喵喵") == 0) {
            printf("小猫\n");
        } else if (strcmp(input, "汪汪") == 0) {
            printf("小狗\n");
        }
    }

    return 0;
}
