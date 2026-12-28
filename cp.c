
#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct TextEntry {
    char label[30];
    char content[200];
    int wordCount;
    int vowelCount;
    int consonantCount;
    int digitCount;
    int charCount;
};

int main() {
    struct TextEntry t[20];
    int n, i, j, max = 0;
    char ch;
    
    printf("Enter number of entries: ");
    scanf("%d", &n);
    getchar();

    if (n < 1 || n > 20) {
        printf("Invalid number of entries");
        return 0;
    }

    for (i = 0; i < n; i++) {
        printf("\nEnter label: ");
        fgets(t[i].label, 30, stdin);
        t[i].label[strcspn(t[i].label, "\n")] = '\0';

        printf("Enter text: ");
        fgets(t[i].content, 200, stdin);
        t[i].content[strcspn(t[i].content, "\n")] = '\0';

        t[i].wordCount = 0;
        t[i].vowelCount = 0;
        t[i].consonantCount = 0;
        t[i].digitCount = 0;
        t[i].charCount = strlen(t[i].content);

        for (j = 0; t[i].content[j] != '\0'; j++) {
            ch = tolower((unsigned char)t[i].content[j]);

            if (ch == 'a' || ch == 'e' || ch == 'i' ||
                ch == 'o' || ch == 'u') {
                t[i].vowelCount++;
            }
            else if (isalpha((unsigned char)ch)) {
                t[i].consonantCount++;
            }
            else if (isdigit((unsigned char)ch)) {
                t[i].digitCount++;
            }

            if (!isspace((unsigned char)ch) &&
                (j == 0 || isspace((unsigned char)t[i].content[j - 1]))) {
                t[i].wordCount++;
            }
        }

        if (i == 0 || t[i].wordCount > t[max].wordCount) {
            max = i;
        }
    }

    printf("\n--------- TEXT ANALYSIS SUMMARY ---------\n");

    printf("%-12s %-8s %-8s %-8s %-12s %-8s\n",
           "Label", "Chars", "Words", "Vowels", "Consonants", "Digits");

    for (i = 0; i < n; i++) {
        printf("%-12s %-8d %-8d %-8d %-12d %-8d\n",
               t[i].label,
               t[i].charCount,
               t[i].wordCount,
               t[i].vowelCount,
               t[i].consonantCount,
               t[i].digitCount);
    }

    printf("\nEntry with Highest Word Count:\n");
    printf("Label: %s\n", t[max].label);
    printf("Text: %s\n", t[max].content);
    printf("Word Count: %d\n", t[max].wordCount);

    return 0;
}
