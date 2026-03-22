#include<stdio.h>
#include<ctype.h>

int encrypt() {
    char text[500], ch;
    int key = 3;
    
    printf("Enter a message to encrypt: ");
    scanf("%s",text); 
    for (int i = 0; text[i] != '\0'; ++i) {
        ch = text[i];

        if (isalpha(ch)) {
            if (islower(ch)) {
                ch = (ch - 'a' + key) % 26 + 'a';
            }
  
            else if (isupper(ch)) {
                ch = (ch - 'A' + key) % 26 + 'A';
            }
        } else {
            printf("Invalid Message\n");
            return 1; 
        }

        text[i] = ch;  
    }

    printf("Encrypted message: %s \n", text);
    return 0;
}


int main() {
    
    printf("1. Encrypt a message\n");
    encrypt(); 
 
    return 0;
}

