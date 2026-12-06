#include "Book.h"

#include <iostream>

// Separate test program for Assessment 3.
// It uses the existing Book class. Individual test cases will be added later.

const int TEST_BOOK_COUNT = 3;

int main() {
    std::cout << "================================" << std::endl;
    std::cout << "   Library Management Tests" << std::endl;
    std::cout << "================================" << std::endl;
    std::cout << std::endl;
    std::cout << "Test application is ready." << std::endl;
    std::cout << "Individual test cases are not implemented yet." << std::endl;

    // Sample books are stored out of ISBN order so the existing sort can run.
    Book books[TEST_BOOK_COUNT];
    books[0].setBookDetails("The Hobbit", "J.R.R. Tolkien",
                            "9780547928227", "2024-05-18");
    books[1].setBookDetails("1984", "George Orwell",
                            "9780451524935", "2024-03-21");
    books[2].setBookDetails("To Kill a Mockingbird", "Harper Lee",
                            "9780061120084", "2024-02-03");

    Book::sortBookData(books, TEST_BOOK_COUNT);

    std::cout << std::endl;
    std::cout << "Books sorted by ISBN:" << std::endl;
    for (int index = 0; index < TEST_BOOK_COUNT; ++index) {
        std::cout << std::endl;
        std::cout << "Book " << (index + 1) << std::endl;
        books[index].displayBookDetails();
    }

    return 0;
}
