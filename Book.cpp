#include "Book.h"

#include <iostream>

Book::Book() : availability(true) {
}

// Checks whether the ISBN contains exactly 13 digits.
bool Book::isValidISBN(const std::string& isbn) {
    if (isbn.length() != 13) {
        return false;
    }

    for (char character : isbn) {
        if (character < '0' || character > '9') {
            return false;
        }
    }

    return true;
}

// Checks whether the date is valid in YYYY-MM-DD format.
bool Book::isValidDate(const std::string& date) {
    if (date.length() != 10) {
        return false;
    }

    if (date[4] != '-' || date[7] != '-') {
        return false;
    }

    for (int index = 0; index < 10; ++index) {
        if (index == 4 || index == 7) {
            continue;
        }

        if (date[index] < '0' || date[index] > '9') {
            return false;
        }
    }

    int year = std::stoi(date.substr(0, 4));
    int month = std::stoi(date.substr(5, 2));
    int day = std::stoi(date.substr(8, 2));

    if (year < 1 || month < 1 || month > 12) {
        return false;
    }

    int daysInMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    // Check for a leap year.
    if (year % 400 == 0 ||
        (year % 4 == 0 && year % 100 != 0)) {
        daysInMonth[1] = 29;
    }

    return day >= 1 && day <= daysInMonth[month - 1];
}

void Book::setBookDetails(const std::string& bookTitle,
                          const std::string& bookAuthor,
                          const std::string& bookISBN,
                          const std::string& bookDateAdd) {

    // Reject empty titles.
    if (bookTitle.find_first_not_of(" \t\r\n") == std::string::npos) {
        std::cout << "Error: Title cannot be empty." << std::endl;
        return;
    }

    // Reject empty author names.
    if (bookAuthor.find_first_not_of(" \t\r\n") == std::string::npos) {
        std::cout << "Error: Author cannot be empty." << std::endl;
        return;
    }

    // Reject invalid ISBNs.
    if (!isValidISBN(bookISBN)) {
        std::cout << "Error: Invalid ISBN." << std::endl;
        return;
    }

    // Reject invalid dates.
    if (!isValidDate(bookDateAdd)) {
        std::cout << "Error: Invalid date." << std::endl;
        return;
    }

    // Store details only after all validation checks pass.
    title = bookTitle;
    author = bookAuthor;
    ISBN = bookISBN;
    dateAdd = bookDateAdd;
    availability = true;
}

void Book::displayBookDetails() const {
    std::cout << "Title: " << title << std::endl;
    std::cout << "Author: " << author << std::endl;
    std::cout << "ISBN: " << ISBN << std::endl;
    std::cout << "Availability: "
              << (availability ? "Available" : "Borrowed")
              << std::endl;
    std::cout << "DateAdd: " << dateAdd << std::endl;
}

bool Book::borrowBook() {
    if (availability) {
        availability = false;
        return true;
    }
    return false;
}

bool Book::returnBook() {
    if (!availability) {
        availability = true;
        return true;
    }
    return false;
}

void Book::sortBookData(Book books[], int count) {
    // Bubble sort in ascending ISBN order.
    for (int pass = 0; pass < count - 1; ++pass) {
        for (int index = 0; index < count - 1 - pass; ++index) {
            if (books[index].ISBN > books[index + 1].ISBN) {
                Book temp = books[index];
                books[index] = books[index + 1];
                books[index + 1] = temp;
            }
        }
    }
}

std::string Book::getISBN() const {
    return ISBN;
}

std::string Book::getDateAdd() const {
    return dateAdd;
}