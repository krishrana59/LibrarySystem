#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

class Book {
private:
    int id;
    string title;
    string author;
    bool available;

public:
    Book(int i, string t, string a, bool avail = true) {
        id = i;
        title = t;
        author = a;
        available = avail;
    }

    int getID() { return id; }
    string getTitle() { return title; }
    string getAuthor() { return author; }
    bool isAvailable() { return available; }
    void setAvailable(bool status) { available = status; }
};

class Library {
private:
    vector<Book> books;

public:
    void addBook(int id, string title, string author) {
        books.push_back(Book(id, title, author));
        cout << "Book added!\n";
    }

    void issueBook(int id, string user) {
        for (auto &book : books) {
            if (book.getID() == id) {
                if (book.isAvailable()) {
                    book.setAvailable(false);

                    // Save to file (simple)
                    ofstream fout("issued_books.txt", ios::app);
                    if (fout) {
                        fout << "Book ID: " << id << " | User: " << user << "\n";
                    }

                    cout << "Book issued!\n";
                } else {
                    cout << "Book already issued!\n";
                }
                return;
            }
        }
        cout << "Book not found!\n";
    }

    void displayBooks() {
        if (books.empty()) {
            cout << "No books in library.\n";
            return;
        }

        cout << "\n=== Library Books ===\n";
        for (auto &book : books) {
            cout << "ID: " << book.getID()
                 << " | Title: " << book.getTitle()
                 << " | Author: " << book.getAuthor()
                 << " | Status: " << (book.isAvailable() ? "Available" : "Issued")
                 << "\n";
        }
    }
};

int main() {
    Library lib;
    int choice, id;
    string title, author, user;

    while (true) {
        cout << "\n1. Add Book\n2. Issue Book\n3. Display Books\n4. Exit\nChoice: ";
        if (!(cin >> choice)) {
            cout << "Invalid input. Exiting.\n";
            break;
        }

        cin.ignore(); // clear leftover newline

        switch (choice) {
            case 1:
                cout << "Enter Book ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter Title: ";
                getline(cin, title);
                cout << "Enter Author: ";
                getline(cin, author);
                lib.addBook(id, title, author);
                break;

            case 2:
                cout << "Enter Book ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter User Name: ";
                getline(cin, user);
                lib.issueBook(id, user);
                break;

            case 3:
                lib.displayBooks();
                break;

            case 4:
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}
