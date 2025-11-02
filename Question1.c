#include <stdio.h>
int AddBook(int isbns[100] , char titles[100][50] , float prices[100] , int quantities[100] , int currentBook){
	int found, i, ISBN;
	do {
        found = 0;
        printf("\nEnter book's ISBN number: ");
        scanf("%d", &ISBN);

        for (i = 0; i < currentBook; i++) {
            if (isbns[i] == ISBN) {
                found = 1;
                printf("The ISBN entered already exists, please enter a new ISBN!\n");
                break;
            }
        }
    } while (found == 1);
	isbns[currentBook] = ISBN;
	printf("\nEnter book title: ");
	scanf(" %[^\n]",titles[currentBook]);
	
	printf("\nEnter book's price: ");
	scanf("%f",&prices[currentBook]);
	
	printf("\nEnter book's quantity: ");
	scanf("%d",&quantities[currentBook]);
	
	currentBook += 1;
	printf("The book details have successfully been added in the database.\n");
	return currentBook;
}

void POS(int isbns[100] , int quantities[100] , float prices[100] , int currentBook){
	int BookISBN;
	int CopiesSold;
	int i,found=0;
	float bill;
	printf("\nEnter book's ISBN number: ");
	scanf("%d",&BookISBN);
	printf("\nEnter number of copies sold: ");
	scanf("%d",&CopiesSold);
	
	for (i=0;i<currentBook;i++){
		if (isbns[i] == BookISBN){
			if (quantities[i] < CopiesSold){
				printf("There is not enough stock available for this book\n");
				printf("Please restock this book before making a sale\n");
				found = 1;
				break;
			}
			else{
				quantities[i] -= CopiesSold;
				bill = prices[i] * CopiesSold;
				printf("Total bill = $%.2f\n",bill);
				printf("Book quantity updated successfully\n");
				found = 1;
				break;
			}
		}
	}
	if (found==0){
		printf("The ISBN entered does not exist in the database. Book not found!\n");
	}
}

void LowStockReport(int isbns[100] , int quantities[100] , char titles[100][50], int currentBook){
	printf("\n--- Low Stock Report ---\n");
	int i,count=0;
	for (i=0;i<currentBook;i++){
		if (quantities[i] < 5){
			printf("Title: %-25s  ISBN: %-10d  Quantity: %d\n", titles[i], isbns[i], quantities[i]);
			count +=1;
		}
	}
	printf("Number of books whose stock is low = %d\n",count);
}
int main(){
	int isbns[100] = {0};
	char titles[100][50];
	float prices[100] = {0};
	int quantities[100] = {0};
	int currentBook = 0;
	int userChoice;
	do{
		printf("\nMain Menu:\n");
		printf("1 : Add New Book\n");
		printf("2 : Process a Sale\n");
		printf("3 : Generate Low-Stock Report\n");
		printf("4 : Exit Program\n");
		printf("Enter your choice: ");
		scanf("%d", &userChoice);
		switch(userChoice){
			case 1: currentBook = AddBook(isbns , titles , prices ,quantities , currentBook);
				break;
			case 2: POS(isbns , quantities , prices , currentBook);
				break;
			case 3: LowStockReport( isbns , quantities, titles , currentBook);
				break;
			case 4: printf("The program has exited successfully");
		}
	} while (userChoice!=4);
	
	
	return 0;
}
