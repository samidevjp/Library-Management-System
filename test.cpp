#include "Book.h"

#include <iostream>
#include <sstream>
#include <string>

// Separate test program for Assessment 3.
// It uses the existing Book class. More test cases will be added later.

const int TEST_BOOK_COUNT = 3;

// Reads one "Label: value" line from text printed by displayBookDetails().
std::string valueAfterLabel(const std::string& text, const std::string& label) {
    std::string prefix = label + ": ";
    std::size_t start = text.find(prefix);
    if (start == std::string::npos) {
        return "";
    }

    start += prefix.size();
    std::size_t end = text.find('\n', start);
    if (end == std::string::npos) {
        return text.substr(start);
    }
    return text.substr(start, end - start);
}

// displayBookDetails() writes to the screen. This keeps that text so the test
// can read Title, Author, ISBN, and Availability without changing Book.
std::string captureBookDetails(const Book& book) {
    std::ostringstream output;
    std::streambuf* original = std::cout.rdbuf(output.rdbuf());
    book.displayBookDetails();
    std::cout.rdbuf(original);
    return output.str();
}

// Prints one invalid-input check. PASS only when the value is rejected.
// Returns 1 when the invalid value is accepted or cannot be checked.
int showInvalidCheck(const std::string& label,
                     const std::string& input,
                     const std::string& actual,
                     bool rejected) {
    std::cout << label << std::endl;
    std::cout << "Input: " << input << std::endl;
    std::cout << "Expected: Rejected" << std::endl;
    std::cout << "Actual: " << actual << std::endl;

    if (rejected) {
        std::cout << "Result: PASS" << std::endl;
        std::cout << std::endl;
        return 0;
    }

    std::cout << "Result: FAIL" << std::endl;
    std::cout << std::endl;
    return 1;
}

// Prints the expected value, the value read from the book, and PASS or FAIL.
// Returns 1 when the values are different.
int showCheck(const std::string& attribute,
              const std::string& expected,
              const std::string& actual) {
    std::cout << attribute << std::endl;
    std::cout << "Expected: " << expected << std::endl;
    std::cout << "Actual: " << actual << std::endl;

    if (expected == actual) {
        std::cout << "Result: PASS" << std::endl;
        std::cout << std::endl;
        return 0;
    }

    std::cout << "Result: FAIL" << std::endl;
    std::cout << std::endl;
    return 1;
}

int main() {
    std::cout << "================================" << std::endl;
    std::cout << "   Library Management Tests" << std::endl;
    std::cout << "================================" << std::endl;
    std::cout << std::endl;
    std::cout << "Test 1: Correct Book Information Initialisation" << std::endl;
    std::cout << std::endl;

    int failedChecks = 0;

    // Book() sets availability to true before any details are stored.
    Book defaultBook;
    std::string defaultDetails = captureBookDetails(defaultBook);
    failedChecks += showCheck("Default availability", "Available",
                              valueAfterLabel(defaultDetails, "Availability"));

    // The same three books as before, stored out of ISBN order.
    Book books[TEST_BOOK_COUNT];
    const std::string titles[TEST_BOOK_COUNT] = {
        "The Hobbit", "1984", "To Kill a Mockingbird"
    };
    const std::string authors[TEST_BOOK_COUNT] = {
        "J.R.R. Tolkien", "George Orwell", "Harper Lee"
    };
    const std::string isbns[TEST_BOOK_COUNT] = {
        "9780547928227", "9780451524935", "9780061120084"
    };
    const std::string datesAdded[TEST_BOOK_COUNT] = {
        "2024-05-18", "2024-03-21", "2024-02-03"
    };

    for (int index = 0; index < TEST_BOOK_COUNT; ++index) {
        books[index].setBookDetails(titles[index], authors[index],
                                    isbns[index], datesAdded[index]);
    }

    // Show the books before sorting, including every stored attribute.
    std::cout << "Books before sorting:" << std::endl;
    for (int index = 0; index < TEST_BOOK_COUNT; ++index) {
        std::string details = captureBookDetails(books[index]);
        std::cout << std::endl;
        std::cout << "Book " << (index + 1) << std::endl;
        std::cout << "Title: " << valueAfterLabel(details, "Title") << std::endl;
        std::cout << "Author: " << valueAfterLabel(details, "Author") << std::endl;
        std::cout << "ISBN: " << books[index].getISBN() << std::endl;
        std::cout << "Availability: "
                  << valueAfterLabel(details, "Availability") << std::endl;
        // dateAdd is private and displayBookDetails() does not print it.
        std::cout << "DateAdd: not accessible" << std::endl;
    }

    std::cout << std::endl;
    std::cout << "Check stored information:" << std::endl;
    std::cout << std::endl;

    for (int index = 0; index < TEST_BOOK_COUNT; ++index) {
        std::string details = captureBookDetails(books[index]);
        std::cout << "Book " << (index + 1) << std::endl;

        failedChecks += showCheck("Title", titles[index],
                                  valueAfterLabel(details, "Title"));
        failedChecks += showCheck("Author", authors[index],
                                  valueAfterLabel(details, "Author"));
        failedChecks += showCheck("ISBN", isbns[index], books[index].getISBN());
        // setBookDetails() sets availability back to the class default, true.
        failedChecks += showCheck("Availability", "Available",
                                  valueAfterLabel(details, "Availability"));
        failedChecks += showCheck("DateAdd", datesAdded[index],
                                  "not accessible");
    }

    if (failedChecks == 0) {
        std::cout << "Test 1 result: PASS" << std::endl;
    } else {
        std::cout << "Test 1 result: FAIL" << std::endl;
    }

    // Keep the existing sorting demonstration after the initialisation test.
    Book::sortBookData(books, TEST_BOOK_COUNT);

    std::cout << std::endl;
    std::cout << "Books sorted by ISBN:" << std::endl;
    for (int index = 0; index < TEST_BOOK_COUNT; ++index) {
        std::cout << std::endl;
        std::cout << "Book " << (index + 1) << std::endl;
        books[index].displayBookDetails();
    }

    // Same three books, with one invalid attribute on each book.
    std::cout << std::endl;
    std::cout << "Test 2: Incorrect Book Information Initialisation" << std::endl;
    std::cout << std::endl;

    int test2Failures = 0;
    Book invalidBooks[TEST_BOOK_COUNT];
    for (int index = 0; index < TEST_BOOK_COUNT; ++index) {
        invalidBooks[index].setBookDetails(titles[index], authors[index],
                                           isbns[index], datesAdded[index]);
    }

    invalidBooks[0].setBookDetails("", authors[0], isbns[0], datesAdded[0]);
    invalidBooks[1].setBookDetails(titles[1], authors[1], "ABC123", datesAdded[1]);
    invalidBooks[2].setBookDetails(titles[2], authors[2], isbns[2], "2024-99-99");

    std::string storedTitle = valueAfterLabel(captureBookDetails(invalidBooks[0]), "Title");
    bool titleRejected = storedTitle != "";
    test2Failures += showInvalidCheck("Book 1 Title", "\"\"",
                                      titleRejected ? "Rejected" : "Accepted",
                                      titleRejected);

    bool isbnRejected = invalidBooks[1].getISBN() != "ABC123";
    test2Failures += showInvalidCheck("Book 2 ISBN", "ABC123",
                                      isbnRejected ? "Rejected" : "Accepted",
                                      isbnRejected);

    // dateAdd is private, so this test cannot see a rejected date.
    test2Failures += showInvalidCheck("Book 3 DateAdd", "2024-99-99",
                                      "not accessible", false);

    if (test2Failures == 0) {
        std::cout << "Test 2 result: PASS" << std::endl;
    } else {
        std::cout << "Test 2 result: FAIL" << std::endl;
    }

    if (failedChecks == 0 && test2Failures == 0) {
        return 0;
    }
    return 1;
}
