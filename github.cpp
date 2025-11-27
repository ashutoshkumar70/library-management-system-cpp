#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;
const int MAX_BOOKS = 100;
class Book {
protected:
    int bookID;
    char title[100];
    bool isIssued;

public:
    Book() {
        bookID = 0;
        strcpy(title, "N/A");
        isIssued = false;
    }

    void inputBook() {
        cout << "\nEnter Book ID: ";
        cin >> bookID;
        cin.ignore();
        cout << "Enter Book Title: ";
        cin.getline(title, 100);
        isIssued = false;
    }

    void displayBook() const {
        cout << "Book ID: " << bookID << ", Title: " << title << ", Status: " << (isIssued ? "Issued" : "Available") << endl;
    }

    int getID() const { return bookID; }
    const char* getTitle() const { return title; }
    bool getIssuedStatus() const { return isIssued; }

    void issueBook() { isIssued = true; }
    void returnBook() { isIssued = false; }
};

class Person {
protected:
    int id;
    char name[50];

public:
    virtual void input() {
        cout << "\nEnter ID: ";
        cin >> id;
        cin.ignore();
        cout << "Enter Name: ";
        cin.getline(name, 50);
    }

    virtual void display() const {
        cout << "ID: " << id << ", Name: " << name;
    }

    int getID() const { return id; }
    const char* getName() const { return name; }

    virtual const char* getType() const = 0;
};

class Student : public Person {
public:
    const char* getType() const override {
        return "Student";
    }
};

class Teacher : public Person {
public:
    const char* getType() const override {
        return "Teacher";
    }
};

class Library {
    Book books[MAX_BOOKS];
    int bookCount;

public:
    Library() {
        bookCount = 0;
    }

    void addBook() {
        if (bookCount < MAX_BOOKS) {
            books[bookCount].inputBook();
            bookCount++;
            cout << "Book added successfully.\n";
        } else {
            cout << "Library is full.\n";
        }
    }

    void displayAllBooks() const {
        for (int i = 0; i < bookCount; ++i) {
            books[i].displayBook();
        }
    }

    Book* searchBookByID(int id) {
        for (int i = 0; i < bookCount; ++i) {
            if (books[i].getID() == id) return &books[i];
        }
        return nullptr;
    }

    void issueBook(Person* person) {
        int bookID;
        cout << "\nEnter Book ID to issue: ";
        cin >> bookID;

        Book* book = searchBookByID(bookID);
        if (book && !book->getIssuedStatus()) {
            book->issueBook();
            saveRecord(person->getID(), person->getName(), person->getType(), book->getID(), book->getTitle());
            cout << "Book issued successfully.\n";
        } else {
            cout << "Book not found or already issued.\n";
        }
    }

    void returnBook() {
        int bookID;
        cout << "\nEnter Book ID to return: ";
        cin >> bookID;

        Book* book = searchBookByID(bookID);
        if (book && book->getIssuedStatus()) {
            book->returnBook();
            cout << "Book returned successfully.\n";
        } else {
            cout << "Book not found or not issued.\n";
        }
    }

    void saveRecord(int userID, const char* userName, const char* userType, int bookID, const char* bookTitle) {
        ofstream file("issue_records.txt", ios::app);
        if (file) {
            file << "UserType: " << userType << ", UserID: " << userID << ", Name: " << userName
                 << ", BookID: " << bookID << ", Title: " << bookTitle << "\n";
            file.close();
        } else {
            cout << "Error saving issue record.\n";
        }
    }

    void showIssueRecords() {
        ifstream file("issue_records.txt");
        string line;
        cout << "\n--- Issue Records ---\n";
        while (getline(file, line)) {
            cout << line << "\n";
        }
        file.close();
    }
};

void menu() {
    cout << "\n--- Library Management System ---\n";
    cout << "1. Add Book\n";
    cout << "2. Display All Books\n";
    cout << "3. Issue Book to Student\n";
    cout << "4. Issue Book to Teacher\n";
    cout << "5. Return Book\n";
    cout << "6. Show Issue Records\n";
    cout << "7. Exit\n";
    cout << "Enter your choice: ";
}

int main() {
    Library lib;
    int choice;

    do {
        menu();
        cin >> choice;
        switch (choice) {
            case 1:
                lib.addBook();
                break;
            case 2:
                lib.displayAllBooks();
                break;
            case 3: {
                Student s;
                s.input();
                lib.issueBook(&s);
                break;
            }
            case 4: {
                Teacher t;
                t.input();
                lib.issueBook(&t);
                break;
            }
            case 5:
                lib.returnBook();
                break;
            case 6:
                lib.showIssueRecords();
                break;
            case 7:
                cout << "Exiting system. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 7);

    return 0;
}