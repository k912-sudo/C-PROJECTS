#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Book {
    string title;
    bool borrowed = false;
};

int main() {
    vector<Book> books;
    int choice;

    while (true) {
        cout << "\n=== Simple Library ===\n";
        cout << "1. Add Book  2. List Books  3. Borrow  4. Return  0. Exit\nChoice: ";
        cin >> choice;

        if (choice == 0) break;

        if (choice == 1) {
            Book b;
            cin.ignore();
            cout << "Book title: ";
            getline(cin, b.title);
            books.push_back(b);
            cout << "Added!\n";
        } else if (choice == 2) {
            if (books.empty()) cout << "No books yet.\n";
            for (size_t i = 0; i < books.size(); i++) {
                cout << i + 1 << ". " << books[i].title
                     << " [" << (books[i].borrowed ? "Borrowed" : "Available") << "]\n";
            }
        } else if (choice == 3 || choice == 4) {
            int id;
            cout << "Enter book number: ";
            cin >> id;
            if (id < 1 || id > (int)books.size()) {
                cout << "Invalid book number.\n";
            } else {
                books[id - 1].borrowed = (choice == 3);
                cout << (choice == 3 ? "Book borrowed!\n" : "Book returned!\n");
            }
        }
    }

    return 0;
}