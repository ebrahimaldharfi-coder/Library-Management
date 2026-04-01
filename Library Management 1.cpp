#include <iostream>
#include <string>
using namespace std;

const int BOOK_PRICE = 20;
const int COST_PER_DAY = 2;

string return_word(string message) {
    string word;
    cout << message << endl;
    cin >> word;
    return word;
}

int return_number(string message) {
    int num;
    do {
        cout << message << endl;
        cin >> num;
    } while (num < 0);
    return num;
}

void Print_LibraryName() {
    cout << "\n========================================\n";
    cout << "          Welcome to Smart Library  \n";
    cout << "========================================\n\n";
}

void Print_ListOfSections() {
    cout << "\n+----------------------------+\n";
    cout << "|     Available Categories   |\n";
    cout << "+----------------------------+\n";
    cout << "|  1) Science                |\n";
    cout << "|  2) History                |\n";
    cout << "|  3) Literature             |\n";
    cout << "+----------------------------+\n";
}

string getBookName(int BookId) {
    switch (BookId) {
        case 101: return "Physics Basics";
        case 102: return "Chemistry Intro";
        case 201: return "World War II";
        case 202: return "Ancient Egypt";
        case 301: return "Shakespeare Works";
        case 302: return "Modern Novels";
        default : return "Unknown Book";
    }
}

void Print_BookList(int section) {
    cout << "\nBooks in this Section:\n";
    if (section == 1) {
        cout << "101 - " << getBookName(101) << endl;
        cout << "102 - " << getBookName(102) << endl;
    }
    else if (section == 2) {
        cout << "201 - " << getBookName(201) << endl;
        cout << "202 - " << getBookName(202) << endl;
    }
    else if (section == 3) {
        cout << "301 - " << getBookName(301) << endl;
        cout << "302 - " << getBookName(302) << endl;
    }
    else {
        cout << "\n Invalid Section." << endl;
    }
}

void processRequest(int bookId) {
    string opChoice = return_word("\nDo you want to (borrow / buy) this book? ");

    if (opChoice == "buy") {
        cout << "\nYou chose to buy \"" << getBookName(bookId)
             << "\" for " << BOOK_PRICE << " USD." << endl;

        string confirm = return_word("\nDo you want to confirm the operation? (yes/no): ");
        if (confirm == "yes")
            cout << "\n Operation confirmed\nThanks!" << endl;
        else
            cout << "\n Operation cancelled." << endl;
    }
    else if (opChoice == "borrow") {
        int days = return_number("\nEnter number of days to borrow: ");
        int price = days * COST_PER_DAY;

        cout << "\nYou chose to borrow \"" << getBookName(bookId)
             << "\" for " << days << " days." << endl;
        cout << "Total amount: " << price << " USD." << endl;

        string confirm = return_word("\nDo you want to confirm the borrowing? (yes/no): ");
        if (confirm == "yes")
            cout << "\n Borrowing confirmed\nEnjoy your book!" << endl;
        else
            cout << "\n Borrowing cancelled." << endl;
    }
    else {
        cout << "\n Invalid option." << endl;
    }
}

void runLibrarySystem() {
    Print_LibraryName();

    string choice = return_word("Do you want to (request / return) a book? ");

    if (choice == "request") {
        Print_ListOfSections();
        int section = return_number("Choose category (1-3): ");
        Print_BookList(section);

        int bookId = return_number("Enter book ID: ");
        processRequest(bookId);
    }
    else if (choice == "return") {
        int bookId = return_number("\nEnter the book ID you want to return: ");
        cout << "\nYou returned: " << getBookName(bookId) << endl;
        cout << "\n(your request has been accepted)\nThanks!" << endl;
    }
    else {
        cout << "\n Error: Invalid choice." << endl;
    }
}

int main() {
    runLibrarySystem();
    return 0;
}
