#include <stdio.h>

int main() {
    char text[200];

    printf("Enter text: ");
    gets(text);

    printf("Encrypted text: ");

    // Print even positions
    for (int i = 0; text[i] != '\0'; i += 2)
        printf("%c", text[i]);

    // Print odd positions
    for (int i = 1; text[i] != '\0'; i += 2)
        printf("%c", text[i]);

    printf("\n");

    return 0;
}