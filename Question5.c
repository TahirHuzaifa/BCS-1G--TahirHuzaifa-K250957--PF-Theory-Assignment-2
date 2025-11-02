#include <stdio.h>
void Encode(char Message[30], int bit) {
    char reverse[30];
    int i=0,j,k=0,l;
    while (Message[i] != '\0'){
        i = i + 1;
    }
    for (j=i-1;j>=0;j--){
        reverse[k] = Message[j];
        reverse[k] = reverse[k]^bit;
        k+=1;
    }
    reverse[k] = '\0';
    printf("Encoded Message = %s\n",reverse);
}

void Decode(char Message[30], int bit){
    char reverse[30];
    int i=0,j,k=0,l;
    while (Message[i] != '\0'){
        i = i + 1;
    }
    for (j=i-1;j>=0;j--){
        Message[j] = Message[j]^bit;
        reverse[k] = Message[j];
        k+=1;
    }
    reverse[k] = '\0';
    printf("Decoded Message = %s\n",reverse);
}

int main() {
    char Message[30];
    int bit = 18; //because when you set 2nd and 5th bit you get 18 in decimal value.
    int choice;
    do{
        printf("\nENCRYPTION MENU\n");
        printf("---------------------\n");
        printf("1. Encode Message)\n");
        printf("2. Decode Message\n");
        printf("3. EXIT PROGRAM\n");
        printf("---------------------\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);
        printf("\n");

        switch (choice) {
            case 1:
                printf("Enter the message to Encode: ");
                scanf(" %[^\n]",Message);
                Encode(Message,bit);
                break;

            case 2:
                printf("Enter the message to Decode: ");
                scanf(" %[^\n]",Message);
                Decode(Message,bit);
                break;

            case 3:
                printf("Exiting program. Goodbye!\n");
                break;

            default:
                printf("Invalid choice. Please enter a number between 1 and 3.\n\n");
        }
    } while(choice!=3);

    return 0;
}
