#ifndef BOOK_H
#define BOOK_H

#include <string>

// Represents one book in the library.
class Book {
private:
    std::string title;
    std::string author;
    std::string ISBN;
    bool availability;
    std::string dateAdd;

    // Input validation functions.
    static bool isValidISBN(const std::string& isbn);
    static bool isValidDate(const std::string& date);

public:
    Book();

    // Stores book details only when the information is valid.
    void setBookDetails(const std::string& bookTitle,
                        const std::string& bookAuthor,
                        const std::string& bookISBN,
                        const std::string& bookDateAdd);

    // Prints all book details.
    void displayBookDetails() const;

    bool borrowBook();

    bool returnBook();

    // Sorts books by ISBN in ascending order.
    static void sortBookData(Book books[], int count);

    std::string getISBN() const;

    // Returns the stored date.
    std::string getDateAdd() const;
};

#endif