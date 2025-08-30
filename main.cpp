#include <iostream>
using namespace std;

const int MAX_BOOKS = 50;
const int MAX_USERS = 20;
const int MAX_BORROWED = 10;

// ===== Book Class =====
class Book {
private:
    string title, author, isbn;
    bool available;
public:
    Book() {
        title = ""; author = ""; isbn = ""; available = true;
    }
    Book(string t, string a, string i) {
        title = t; author = a; isbn = i; available = true;
    }

    string getTitle() { return title; }
    string getAuthor() { return author; }
    string getISBN() { return isbn; }
    bool isAvailable() { return available; }

    void setAvailable(bool status) { available = status; }

    void display() {
        cout << "Title: " << title
             << " | Author: " << author
             << " | ISBN: " << isbn
             << " | Status: " << (available ? "Available" : "Borrowed") << endl;
    }
};

// ===== LibraryUser Class =====
class LibraryUser {
private:
    string userID, name;
    string borrowedBooks[MAX_BORROWED];
    int borrowedCount;
public:
    LibraryUser() {
        userID = ""; name = ""; borrowedCount = 0;
    }
    LibraryUser(string id, string n) {
        userID = id; name = n; borrowedCount = 0;
    }

    string getID() { return userID; }
    string getName() { return name; }

    void borrowBook(string isbn) {
        if (borrowedCount < MAX_BORROWED) {
            borrowedBooks[borrowedCount++] = isbn;
        }
    }
    void returnBook(string isbn) {
        for (int i = 0; i < borrowedCount; i++) {
            if (borrowedBooks[i] == isbn) {
                for (int j = i; j < borrowedCount - 1; j++) {
                    borrowedBooks[j] = borrowedBooks[j+1];
                }
                borrowedCount--;
                break;
            }
        }
    }
    void displayBorrowed() {
        cout << name << " borrowed: ";
        if (borrowedCount == 0) cout << "None";
        else {
            for (int i = 0; i < borrowedCount; i++)
                cout << borrowedBooks[i] << " ";
        }
        cout << endl;
    }
};

// ===== Library Class =====
class Library {
private:
    Book books[MAX_BOOKS];
    int bookCount;
    LibraryUser users[MAX_USERS];
    int userCount;
public:
    Library() {
        bookCount = 0;
        userCount = 0;
    }

    void addBook(string t, string a, string i) {
        if (bookCount < MAX_BOOKS) {
            books[bookCount++] = Book(t,a,i);
            cout << "Book added successfully!\n";
        }
    }
    void removeBook(string isbn) {
        for (int i = 0; i < bookCount; i++) {
            if (books[i].getISBN() == isbn) {
                for (int j = i; j < bookCount - 1; j++) {
                    books[j] = books[j+1];
                }
                bookCount--;
                cout << "Book removed!\n";
                return;
            }
        }
        cout << "Book not found!\n";
    }
    void displayAllBooks() {
        for (int i = 0; i < bookCount; i++)
            books[i].display();
    }
    void registerUser(string id, string n) {
        if (userCount < MAX_USERS) {
            users[userCount++] = LibraryUser(id,n);
            cout << "User registered!\n";
        }
    }
    void removeUser(string id) {
        for (int i = 0; i < userCount; i++) {
            if (users[i].getID() == id) {
                for (int j = i; j < userCount - 1; j++) {
                    users[j] = users[j+1];
                }
                userCount--;
                cout << "User removed!\n";
                return;
            }
        }
        cout << "User not found!\n";
    }
    void displayAllUsers() {
        for (int i = 0; i < userCount; i++) {
            cout << "ID: " << users[i].getID()
                 << " | Name: " << users[i].getName() << endl;
            users[i].displayBorrowed();
        }
    }
    void borrowBook(string isbn, string userID) {
        for (int i = 0; i < bookCount; i++) {
            if (books[i].getISBN() == isbn && books[i].isAvailable()) {
                for (int j = 0; j < userCount; j++) {
                    if (users[j].getID() == userID) {
                        users[j].borrowBook(isbn);
                        books[i].setAvailable(false);
                        cout << users[j].getName() << " borrowed " << books[i].getTitle() << endl;
                        return;
                    }
                }
            }
        }
        cout << "Borrow failed!\n";
    }
    void returnBook(string isbn, string userID) {
        for (int j = 0; j < userCount; j++) {
            if (users[j].getID() == userID) {
                users[j].returnBook(isbn);
                for (int i = 0; i < bookCount; i++) {
                    if (books[i].getISBN() == isbn) {
                        books[i].setAvailable(true);
                    }
                }
                cout << users[j].getName() << " returned book with ISBN " << isbn << endl;
                return;
            }
        }
        cout << "Return failed!\n";
    }
};

// ===== Main Program with Menu =====
int main() {
    Library lib;
    int choice;
    do {
        cout << "\n=== Library Management System ===\n";
        cout << "1. Add Book\n2. Remove Book\n3. Display All Books\n";
        cout << "4. Register User\n5. Remove User\n6. Display All Users\n";
        cout << "7. Borrow Book\n8. Return Book\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string t,a,i;
            cout << "Enter title: "; cin.ignore(); getline(cin,t);
            cout << "Enter author: "; getline(cin,a);
            cout << "Enter ISBN: "; getline(cin,i);
            lib.addBook(t,a,i);
        }
        else if (choice == 2) {
            string i;
            cout << "Enter ISBN to remove: "; cin >> i;
            lib.removeBook(i);
        }
        else if (choice == 3) {
            lib.displayAllBooks();
        }
        else if (choice == 4) {
            string id,n;
            cout << "Enter User ID: "; cin >> id;
            cin.ignore();
            cout << "Enter Name: "; getline(cin,n);
            lib.registerUser(id,n);
        }
        else if (choice == 5) {
            string id;
            cout << "Enter User ID to remove: "; cin >> id;
            lib.removeUser(id);
        }
        else if (choice == 6) {
            lib.displayAllUsers();
        }
        else if (choice == 7) {
            string isbn,id;
            cout << "Enter ISBN: "; cin >> isbn;
            cout << "Enter User ID: "; cin >> id;
            lib.borrowBook(isbn,id);
        }
        else if (choice == 8) {
            string isbn,id;
            cout << "Enter ISBN: "; cin >> isbn;
            cout << "Enter User ID: "; cin >> id;
            lib.returnBook(isbn,id);
        }
    } while (choice != 0);

    return 0;
}
