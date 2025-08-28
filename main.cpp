#include <iostream>
#include <string>
using namespace std;

// Node for storing book info (Linked List)
struct Book {
    int id;
    string title;
    string author;
    bool issued;
    Book* next;
    
    Book(int i, string t, string a) {
        id = i;
        title = t;
        author = a;
        issued = false;
        next = nullptr;
    }
};

class Library {
private:
    Book* head; // Head of linked list

public:
    Library() {
        head = nullptr;
    }

    // Add new book
    void addBook(int id, string title, string author) {
        Book* newBook = new Book(id, title, author);
        if (!head) {
            head = newBook;
        } else {
            Book* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = newBook;
        }
        cout << "Book added successfully!\n";
    }

    // Search book by ID
    Book* searchBook(int id) {
        Book* temp = head;
        while (temp) {
            if (temp->id == id) return temp;
            temp = temp->next;
        }
        return nullptr;
    }

    // Issue book
    void issueBook(int id) {
        Book* b = searchBook(id);
        if (b) {
            if (!b->issued) {
                b->issued = true;
                cout << "Book issued successfully!\n";
            } else {
                cout << "Book is already issued!\n";
            }
        } else {
            cout << "Book not found!\n";
        }
    }

    // Return book
    void returnBook(int id) {
        Book* b = searchBook(id);
        if (b) {
            if (b->issued) {
                b->issued = false;
                cout << "Book returned successfully!\n";
            } else {
                cout << "Book was not issued!\n";
            }
        } else {
            cout << "Book not found!\n";
        }
    }

    // Display all books
    void displayBooks() {
        Book* temp = head;
        if (!temp) {
            cout << "No books in library.\n";
            return;
        }
        cout << "\nBooks in Library:\n";
        while (temp) {
            cout << "ID: " << temp->id
                 << " | Title: " << temp->title
                 << " | Author: " << temp->author
                 << " | Status: " << (temp->issued ? "Issued" : "Available") 
                 << endl;
            temp = temp->next;
        }
    }
};

// Main Program
int main() {
    Library lib;
    int choice, id;
    string title, author;

    do {
        cout << "\n--- Library Management System ---\n";
        cout << "1. Add Book\n2. Issue Book\n3. Return Book\n4. Display Books\n5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "Enter Book ID: "; cin >> id; cin.ignore();
                cout << "Enter Book Title: "; getline(cin, title);
                cout << "Enter Author Name: "; getline(cin, author);
                lib.addBook(id, title, author);
                break;
            case 2:
                cout << "Enter Book ID to issue: "; cin >> id;
                lib.issueBook(id);
                break;
            case 3:
                cout << "Enter Book ID to return: "; cin >> id;
                lib.returnBook(id);
                break;
            case 4:
                lib.displayBooks();
                break;
            case 5:
                cout << "Exiting system...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}
