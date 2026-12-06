#include "Book.h"

#include <iostream>
#include <sstream>
#include <string>

// Test application for ICT0008 Assessment 3.
const int TEST_BOOK_COUNT = 3;

// Reads one "Label: value" line from displayBookDetails().
std::string valueAfterLabel(const std::string& text,
                            const std::string& label) {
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

// Captures the output of displayBookDetails().
std::string captureBookDetails(const Book& book) {
    std::ostringstream output;
    std::streambuf* original = std::cout.rdbuf(output.rdbuf());

    book.displayBookDetails();

    std::cout.rdbuf(original);
    return output.str();
}

// Checks whether the stored value matches the expected value.
int showCheck(const std::string& attribute,
              const std::string& expected,
              const std::string& actual) {

    std::cout << attribute << std::endl;
    std::cout << "Expected: " << expected << std::endl;
    std::cout << "Actual: " << actual << std::endl;

    if (expected == actual) {
        std::cout << "Result: PASS\n" << std::endl;
        return 0;
    }

    std::cout << "Result: FAIL\n" << std::endl;
    return 1;
}

// Checks whether invalid information is rejected.
int showInvalidCheck(const std::string& label,
                     const std::string& input,
                     const std::string& actual,
                     bool rejected) {

    std::cout << label << std::endl;
    std::cout << "Input: " << input << std::endl;
    std::cout << "Expected: Rejected" << std::endl;
    std::cout << "Actual: " << actual << std::endl;

    if (rejected) {
        std::cout << "Result: PASS\n" << std::endl;
        return 0;
    }

    std::cout << "Result: FAIL\n" << std::endl;
    return 1;
}

// Displays the ISBN order of a book array.
void printISBNOrder(Book books[], int count) {
    for (int index = 0; index < count; ++index) {
        std::cout << books[index].getISBN();

        if (index < count - 1) {
            std::cout << ", ";
        }
    }

    std::cout << std::endl;
}

// Runs a sorting test using the existing sorting function.
int runSortingTest(const std::string& testName,
                   Book books[],
                   int count,
                   const std::string expected[]) {

    std::cout << testName << std::endl;

    std::cout << "Before:   ";
    printISBNOrder(books, count);

    Book::sortBookData(books, count);

    std::cout << "After:    ";
    printISBNOrder(books, count);

    std::cout << "Expected: ";
    for (int index = 0; index < count; ++index) {
        std::cout << expected[index];

        if (index < count - 1) {
            std::cout << ", ";
        }
    }
    std::cout << std::endl;

    bool passed = true;

    for (int index = 0; index < count; ++index) {
        if (books[index].getISBN() != expected[index]) {
            passed = false;
        }
    }

    std::cout << "Result: "
              << (passed ? "PASS" : "FAIL")
              << std::endl << std::endl;

    return passed ? 0 : 1;
}

int main() {

    std::cout << "================================" << std::endl;
    std::cout << "   Library Management Tests" << std::endl;
    std::cout << "================================" << std::endl;
    std::cout << std::endl;

    // ========================================
    // Test 1: Correct Book Information
    // ========================================

    std::cout << "Test 1: Correct Book Information Initialisation"
              << std::endl << std::endl;

    int failedChecks = 0;

    Book defaultBook;
    std::string defaultDetails = captureBookDetails(defaultBook);

    failedChecks += showCheck(
        "Default availability",
        "Available",
        valueAfterLabel(defaultDetails, "Availability")
    );

    Book books[TEST_BOOK_COUNT];

    const std::string titles[TEST_BOOK_COUNT] = {
        "The Hobbit",
        "1984",
        "To Kill a Mockingbird"
    };

    const std::string authors[TEST_BOOK_COUNT] = {
        "J.R.R. Tolkien",
        "George Orwell",
        "Harper Lee"
    };

    const std::string isbns[TEST_BOOK_COUNT] = {
        "9780547928227",
        "9780451524935",
        "9780061120084"
    };

    const std::string datesAdded[TEST_BOOK_COUNT] = {
        "2024-05-18",
        "2024-03-21",
        "2024-02-03"
    };

    for (int index = 0; index < TEST_BOOK_COUNT; ++index) {
        books[index].setBookDetails(
            titles[index],
            authors[index],
            isbns[index],
            datesAdded[index]
        );
    }

    std::cout << "Books before sorting:" << std::endl;

    for (int index = 0; index < TEST_BOOK_COUNT; ++index) {

        std::string details = captureBookDetails(books[index]);

        std::cout << std::endl;
        std::cout << "Book " << (index + 1) << std::endl;

        std::cout << "Title: "
                  << valueAfterLabel(details, "Title") << std::endl;

        std::cout << "Author: "
                  << valueAfterLabel(details, "Author") << std::endl;

        std::cout << "ISBN: "
                  << books[index].getISBN() << std::endl;

        std::cout << "Availability: "
                  << valueAfterLabel(details, "Availability")
                  << std::endl;

        // DateAdd cannot currently be accessed.
        std::cout << "DateAdd: not accessible" << std::endl;
    }

    std::cout << "\nCheck stored information:\n" << std::endl;

    for (int index = 0; index < TEST_BOOK_COUNT; ++index) {

        std::string details = captureBookDetails(books[index]);

        std::cout << "Book " << (index + 1) << std::endl;

        failedChecks += showCheck(
            "Title", titles[index],
            valueAfterLabel(details, "Title")
        );

        failedChecks += showCheck(
            "Author", authors[index],
            valueAfterLabel(details, "Author")
        );

        failedChecks += showCheck(
            "ISBN", isbns[index],
            books[index].getISBN()
        );

        failedChecks += showCheck(
            "Availability", "Available",
            valueAfterLabel(details, "Availability")
        );

        failedChecks += showCheck(
            "DateAdd", datesAdded[index],
            "not accessible"
        );
    }

    std::cout << "Test 1 result: "
              << (failedChecks == 0 ? "PASS" : "FAIL")
              << std::endl << std::endl;


    // ========================================
    // Test 2: Incorrect Book Information
    // ========================================

    std::cout << "Test 2: Incorrect Book Information Initialisation"
              << std::endl << std::endl;

    int test2Failures = 0;

    Book invalidBooks[TEST_BOOK_COUNT];

    for (int index = 0; index < TEST_BOOK_COUNT; ++index) {
        invalidBooks[index].setBookDetails(
            titles[index],
            authors[index],
            isbns[index],
            datesAdded[index]
        );
    }

    // Book 1: Empty title.
    invalidBooks[0].setBookDetails(
        "", authors[0], isbns[0], datesAdded[0]
    );

    // Book 2: Invalid ISBN.
    invalidBooks[1].setBookDetails(
        titles[1], authors[1], "ABC123", datesAdded[1]
    );

    // Book 3: Invalid date.
    invalidBooks[2].setBookDetails(
        titles[2], authors[2], isbns[2], "2024-99-99"
    );

    std::string storedTitle = valueAfterLabel(
        captureBookDetails(invalidBooks[0]), "Title"
    );

    bool titleRejected = storedTitle != "";

    test2Failures += showInvalidCheck(
        "Book 1 Title",
        "\"\"",
        titleRejected ? "Rejected" : "Accepted",
        titleRejected
    );

    bool isbnRejected = invalidBooks[1].getISBN() != "ABC123";

    test2Failures += showInvalidCheck(
        "Book 2 ISBN",
        "ABC123",
        isbnRejected ? "Rejected" : "Accepted",
        isbnRejected
    );

    test2Failures += showInvalidCheck(
        "Book 3 DateAdd",
        "2024-99-99",
        "not accessible",
        false
    );

    std::cout << "Test 2 result: "
              << (test2Failures == 0 ? "PASS" : "FAIL")
              << std::endl << std::endl;


    // ========================================
    // Test 3: Sorting Test
    // ========================================

    std::cout << "================================" << std::endl;
    std::cout << "Test 3: Sorting Test" << std::endl;
    std::cout << "================================" << std::endl;
    std::cout << std::endl;

    int test3Failures = 0;

    // Expected ISBN order after sorting.
    const std::string expectedOrder[TEST_BOOK_COUNT] = {
        "9780061120084",
        "9780451524935",
        "9780547928227"
    };

    // Array 1: Ascending order.
    Book ascendingBooks[TEST_BOOK_COUNT] = {
        books[2],
        books[1],
        books[0]
    };

    // Array 2: Descending order.
    Book descendingBooks[TEST_BOOK_COUNT] = {
        books[0],
        books[1],
        books[2]
    };

    // Array 3: Mixed order.
    Book mixedBooks[TEST_BOOK_COUNT] = {
        books[1],
        books[0],
        books[2]
    };

    test3Failures += runSortingTest(
        "Ascending Order",
        ascendingBooks,
        TEST_BOOK_COUNT,
        expectedOrder
    );

    test3Failures += runSortingTest(
        "Descending Order",
        descendingBooks,
        TEST_BOOK_COUNT,
        expectedOrder
    );

    test3Failures += runSortingTest(
        "Mixed Order",
        mixedBooks,
        TEST_BOOK_COUNT,
        expectedOrder
    );

    std::cout << "Test 3 result: "
              << (test3Failures == 0 ? "PASS" : "FAIL")
              << std::endl << std::endl;


    // ========================================
    // Overall Test Summary
    // ========================================

    std::cout << "================================" << std::endl;
    std::cout << "Overall Test Summary" << std::endl;
    std::cout << "================================" << std::endl;

    std::cout << "Test 1 - Correct Initialisation: "
              << (failedChecks == 0 ? "PASS" : "FAIL")
              << std::endl;

    std::cout << "Test 2 - Incorrect Initialisation: "
              << (test2Failures == 0 ? "PASS" : "FAIL")
              << std::endl;

    std::cout << "Test 3 - Sorting: "
              << (test3Failures == 0 ? "PASS" : "FAIL")
              << std::endl;

    if (failedChecks == 0 &&
        test2Failures == 0 &&
        test3Failures == 0) {
        return 0;
    }

    return 1;
}