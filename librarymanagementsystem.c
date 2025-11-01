#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a book
typedef struct {
    int bookID;
    char title[100];
    char author[100];
    int pubYear;
    char availability[10];
} Book;

Book library[100];  // Array to store book records temporarily
int bookCount = 0;  // Number of books in the library

// Function prototypes
int isBookIDUnique(int bookID);
void addBook();
void searchBook();
void updateBook();
void deleteBook();
void displayBooks();
void loadBooks();
void saveBooks();

int main() {
    loadBooks();  // Load books from file
    int choice;
    do {
        printf("\nWelcome to the Library Management System\n");
        printf("1. Add a Book\n");
        printf("2. Search for a Book\n");
        printf("3. Update Book Details\n");
        printf("4. Delete a Book\n");
        printf("5. Display All Books\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        // Handle user's choice
        switch (choice) {
            case 1: addBook(); break;
            case 2: searchBook(); break;
            case 3: updateBook(); break;
            case 4: deleteBook(); break;
            case 5: displayBooks(); break;
            case 6: saveBooks(); printf("Exiting the system. Goodbye!\n"); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
    return 0;
}

// Function to check if a Book ID already exists
int isBookIDUnique(int bookID) {
    for (int i = 0; i < bookCount; i++) {
        if (library[i].bookID == bookID) {
            return 0; // Book ID is not unique
        }
    }
    return 1; // Book ID is unique
}

// Function to add a new book to the library
void addBook() {
    Book newBook;
    printf("Enter Book ID: ");
    scanf("%d", &newBook.bookID);
    
    // Check for unique Book ID
    if (!isBookIDUnique(newBook.bookID)) {
        printf("Error: Book ID already exists. Please enter a unique Book ID.\n");
        return;
    }

    getchar();  // To consume the newline character left by scanf
    printf("Enter Title of the book: ");
    fgets(newBook.title, sizeof(newBook.title), stdin);
    newBook.title[strcspn(newBook.title, "\n")] = '\0';  // Remove the newline character
    printf("Enter Author of the book: ");
    fgets(newBook.author, sizeof(newBook.author), stdin);
    newBook.author[strcspn(newBook.author, "\n")] = '\0';  // Remove the newline character
    printf("Enter Publication Year: ");
    scanf("%d", &newBook.pubYear);
    getchar();  // To consume the newline character
    printf("Enter Availability (Available/Issued): ");
    fgets(newBook.availability, sizeof(newBook.availability), stdin);
    newBook.availability[strcspn(newBook.availability, "\n")] = '\0';  // Remove the newline character
    
    library[bookCount++] = newBook;  // Add new book to the library array
    printf("Book added successfully.\n");
}

// Function to search for a book by title or author
void searchBook() {
    char keyword[100];
    printf("Enter Title or Author to search: ");
    getchar();  // To consume the newline character left by previous input
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';  // Remove the newline character
    
    int found = 0;
    // Search for books matching the keyword
    for (int i = 0; i < bookCount; i++) {
        if (strstr(library[i].title, keyword) != NULL || strstr(library[i].author, keyword) != NULL) {
            printf("\nBook ID: %d\nTitle: %s\nAuthor: %s\nPublication Year: %d\nAvailability: %s\n",
                   library[i].bookID, library[i].title, library[i].author, library[i].pubYear, library[i].availability);
            found = 1;
        }
    }
    if (!found) {
        printf("No book found with the given title or author.\n");
    }
}

// Function to update the availability status of a book
void updateBook() {
    int id;
    printf("Enter Book ID to update: ");
    scanf("%d", &id);
    
    int found = 0;
    // Search for the book by ID and update its availability
    for (int i = 0; i < bookCount; i++) {
        if (library[i].bookID == id) {
            printf("Enter new Availability (Available/Issued): ");
            getchar();  // To consume the newline character left by scanf
            fgets(library[i].availability, sizeof(library[i].availability), stdin);
            library[i].availability[strcspn(library[i].availability, "\n")] = '\0';  // Remove the newline character
            found = 1;
            printf("Book details updated successfully.\n");
            break;
        }
    }
    if (!found) {
        printf("Book with the given ID not found.\n");
    }
}

// Function to delete a book from the library
void deleteBook() {
    int id;
    printf("Enter Book ID to delete: ");
    scanf("%d", &id);
    
    int found = 0;
    // Search for the book by ID and delete it
    for (int i = 0; i < bookCount; i++) {
        if (library[i].bookID == id) {
            for (int j = i; j < bookCount - 1; j++) {
                library[j] = library[j + 1];
            }
            bookCount--;
            found = 1;
            printf("Book deleted successfully.\n");
            break;
        }
    }
    if (!found) {
        printf("Book with the given ID not found.\n");
    }
}

// Function to display all books in the library
void displayBooks() {
    if (bookCount == 0) {
        printf("No books in the library.\n");
    } else {
        for (int i = 0; i < bookCount; i++) {
            printf("\nBook ID: %d\nTitle: %s\nAuthor: %s\nPublication Year: %d\nAvailability: %s\n",
                   library[i].bookID, library[i].title, library[i].author, library[i].pubYear, library[i].availability);
        }
    }
}

// Function to load books from a file
void loadBooks() {
    FILE *file = fopen("library.dat", "rb");
    if (file == NULL) {
        return;  // No existing file, so nothing to load
    }
    fread(&bookCount, sizeof(int), 1, file);
    fread(library, sizeof(Book), bookCount, file);
    fclose(file);
}

// Function to save books to a file
void saveBooks() {
    FILE *file = fopen("library.dat", "wb");
    if (file == NULL) {
        printf("Error saving books.\n");
        return;
    }
    fwrite(&bookCount, sizeof(int), 1, file);
    fwrite(library, sizeof(Book), bookCount, file);
    fclose(file);
}
