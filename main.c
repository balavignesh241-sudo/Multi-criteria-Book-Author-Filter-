#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct {
    char title[50];
    char author[35];
    char genre[20];
    int year;
    float rating;
} BookDetail;

BookDetail books[MAX_BOOKS];
int bookCount = 0;

void readLine(const char *message, char text[], int size) {
    printf("%s", message);
    if (fgets(text, size, stdin) != NULL) {
        text[strcspn(text, "\n")] = '\0';
    }
}

int readInt(const char *message) {
    char line[100];
    int number;

    while (1) {
        readLine(message, line, sizeof(line));
        if (sscanf(line, "%d", &number) == 1) {
            return number;
        }
        printf("Please enter a whole number.\n");
    }
}

float readFloat(const char *message) {
    char line[100];
    float number;

    while (1) {
        readLine(message, line, sizeof(line));
        if (sscanf(line, "%f", &number) == 1) {
            return number;
        }
        printf("Please enter a number.\n");
    }
}

void addBook(void) {
    BookDetail book;

    if (bookCount >= MAX_BOOKS) {
        printf("The collection is full.\n");
        return;
    }

    readLine("Title: ", book.title, sizeof(book.title));
    readLine("Author: ", book.author, sizeof(book.author));
    readLine("Genre: ", book.genre, sizeof(book.genre));

    do {
        book.year = readInt("Publication year (1000-2026): ");
        if (book.year < 1000 || book.year > 2026) {
            printf("Year must be between 1000 and 2026.\n");
        }
    } while (book.year < 1000 || book.year > 2026);

    do {
        book.rating = readFloat("Rating (0-5): ");
        if (book.rating < 0.0f || book.rating > 5.0f) {
            printf("Rating must be between 0 and 5.\n");
        }
    } while (book.rating < 0.0f || book.rating > 5.0f);

    books[bookCount] = book;
    bookCount++;
    printf("Book added.\n");
}

void printBook(BookDetail book) {
    printf("%-25s | %-20s | %-15s | %4d | %.1f\n",
           book.title, book.author, book.genre, book.year, book.rating);
}

void printHeading(void) {
    printf("%-25s | %-20s | %-15s | Year | Rating\n",
           "Title", "Author", "Genre");
    printf("--------------------------------------------------------------------------\n");
}

void listBooks(void) {
    int i;

    if (bookCount == 0) {
        printf("There are no books in the collection.\n");
        return;
    }

    printHeading();
    for (i = 0; i < bookCount; i++) {
        printBook(books[i]);
    }
}

void filterBooks(void) {
    char genre[20];
    char author[35];
    float minimumRating;
    int firstYear;
    int lastYear;
    int i;
    int matches = 0;

    if (bookCount == 0) {
        printf("There are no books to filter.\n");
        return;
    }

    printf("Leave genre or author blank to ignore that condition.\n");
    readLine("Genre: ", genre, sizeof(genre));
    readLine("Author: ", author, sizeof(author));

    do {
        minimumRating = readFloat("Minimum rating (0-5, or -1 to ignore): ");
        if ((minimumRating < 0.0f && minimumRating != -1.0f) || minimumRating > 5.0f) {
            printf("Enter -1, or a rating from 0 to 5.\n");
        }
    } while ((minimumRating < 0.0f && minimumRating != -1.0f) || minimumRating > 5.0f);

    firstYear = readInt("First year (1000-2026, or 0 to ignore): ");
    if (firstYear != 0) {
        while (firstYear < 1000 || firstYear > 2026) {
            printf("Enter a year from 1000 to 2026, or 0 to ignore.\n");
            firstYear = readInt("First year: ");
        }
        lastYear = readInt("Last year (1000-2026): ");
        while (lastYear < firstYear || lastYear > 2026) {
            printf("Last year must be from the first year to 2026.\n");
            lastYear = readInt("Last year: ");
        }
    } else {
        lastYear = 0;
    }

    for (i = 0; i < bookCount; i++) {
        int matchesGenre = genre[0] == '\0' || strcmp(books[i].genre, genre) == 0;
        int matchesAuthor = author[0] == '\0' || strcmp(books[i].author, author) == 0;
        int matchesRating = minimumRating == -1.0f || books[i].rating >= minimumRating;
        int matchesYear = firstYear == 0 ||
                          (books[i].year >= firstYear && books[i].year <= lastYear);

        if (matchesGenre && matchesAuthor && matchesRating && matchesYear) {
            if (matches == 0) {
                printHeading();
            }
            printBook(books[i]);
            matches++;
        }
    }

    if (matches == 0) {
        printf("No books matched those conditions.\n");
    }
}

void countBooks(void) {
    char choice[10];
    char searchText[50];
    int i;
    int count = 0;

    readLine("Count by genre or author? (g/a): ", choice, sizeof(choice));
    if (choice[0] == 'g' || choice[0] == 'G') {
        readLine("Genre to count: ", searchText, sizeof(searchText));
        for (i = 0; i < bookCount; i++) {
            if (strcmp(books[i].genre, searchText) == 0) {
                count++;
            }
        }
    } else if (choice[0] == 'a' || choice[0] == 'A') {
        readLine("Author to count: ", searchText, sizeof(searchText));
        for (i = 0; i < bookCount; i++) {
            if (strcmp(books[i].author, searchText) == 0) {
                count++;
            }
        }
    } else {
        printf("Please choose g for genre or a for author.\n");
        return;
    }

    printf("Matching books: %d\n", count);
}

void sortBooks(void) {
    char choice[10];
    int i;
    int j;

    if (bookCount < 2) {
        printf("Add at least two books before sorting.\n");
        return;
    }

    readLine("Sort by rating or year? (r/y): ", choice, sizeof(choice));
    if (choice[0] != 'r' && choice[0] != 'R' &&
        choice[0] != 'y' && choice[0] != 'Y') {
        printf("Please choose r for rating or y for year.\n");
        return;
    }

    for (i = 0; i < bookCount - 1; i++) {
        for (j = 0; j < bookCount - 1 - i; j++) {
            int shouldSwap;

            if (choice[0] == 'r' || choice[0] == 'R') {
                shouldSwap = books[j].rating < books[j + 1].rating;
            } else {
                shouldSwap = books[j].year < books[j + 1].year;
            }

            if (shouldSwap) {
                BookDetail temporary = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temporary;
            }
        }
    }

    printf("Books sorted from highest rating or newest year to lowest.\n");
    listBooks();
}

int main(void) {
    int choice;

    do {
        printf("\nBook Collection\n");
        printf("1. Add a book\n");
        printf("2. List all books\n");
        printf("3. Filter books\n");
        printf("4. Count by genre or author\n");
        printf("5. Sort books\n");
        printf("0. Exit\n");

        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                listBooks();
                break;
            case 3:
                filterBooks();
                break;
            case 4:
                countBooks();
                break;
            case 5:
                sortBooks();
                break;
            case 0:
                printf("Goodbye!\n");
                break;
            default:
                printf("Please choose a valid menu option.\n");
        }
    } while (choice != 0);

    return 0;
}