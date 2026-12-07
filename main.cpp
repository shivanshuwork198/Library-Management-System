#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

class Book {
    int id;
    string title, author;
    bool issued;
public:
    Book(int i, string t, string a, bool status = false)
        : id(i), title(t), author(a), issued(status) {}
    int getId() const { return id; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    bool isIssued() const { return issued; }
    void issue() { issued = true; }
    void returnBook() { issued = false; }
    void display() const {
        cout << "Book ID: " << id << "\\nTitle: " << title
             << "\\nAuthor: " << author
             << "\\nStatus: " << (issued ? "Issued" : "Available") << "\\n";
    }
};

const string FILE_NAME = "books.txt";

vector<Book> loadBooks() {
    vector<Book> books;
    ifstream file(FILE_NAME);
    int id, status;
    string title, author;
    while (file >> id) {
        file.ignore(numeric_limits<streamsize>::max(), '|');
        getline(file, title, '|');
        getline(file, author, '|');
        if (file >> status) books.emplace_back(id, title, author, status == 1);
        file.ignore(numeric_limits<streamsize>::max(), '\\n');
    }
    return books;
}

void saveBooks(const vector<Book>& books) {
    ofstream file(FILE_NAME);
    for (const Book& b : books)
        file << b.getId() << '|' << b.getTitle() << '|'
             << b.getAuthor() << '|' << (b.isIssued() ? 1 : 0) << '\\n';
}

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\\n');
            return value;
        }
        cout << "Invalid input. Enter a whole number.\\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\\n');
    }
}

string readText(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

int findBook(const vector<Book>& books, int id) {
    for (int i = 0; i < static_cast<int>(books.size()); ++i)
        if (books[i].getId() == id) return i;
    return -1;
}

void addBook() {
    vector<Book> books = loadBooks();
    int id = readInt("Enter book ID: ");
    if (id <= 0 || findBook(books, id) != -1) {
        cout << "Invalid or duplicate book ID.\\n";
        return;
    }
    string title = readText("Enter book title: ");
    string author = readText("Enter author name: ");
    if (title.empty() || author.empty() ||
        title.find('|') != string::npos || author.find('|') != string::npos) {
        cout << "Title and author must be valid and cannot contain |.\\n";
        return;
    }
    books.emplace_back(id, title, author);
    saveBooks(books);
    cout << "Book added successfully.\\n";
}

void displayBooks() {
    vector<Book> books = loadBooks();
    if (books.empty()) {
        cout << "No books found.\\n";
        return;
    }
    cout << "\\n===== LIBRARY BOOKS =====\\n";
    for (const Book& b : books) {
        b.display();
        cout << "-------------------------\\n";
    }
}

void searchBooks() {
    vector<Book> books = loadBooks();
    string query = readText("Enter title or author to search: ");
    bool found = false;
    for (const Book& b : books) {
        if (b.getTitle().find(query) != string::npos ||
            b.getAuthor().find(query) != string::npos) {
            b.display();
            cout << "-------------------------\\n";
            found = true;
        }
    }
    if (!found) cout << "No matching books found.\\n";
}

void issueBook() {
    vector<Book> books = loadBooks();
    int index = findBook(books, readInt("Enter book ID to issue: "));
    if (index == -1) { cout << "Book not found.\\n"; return; }
    if (books[index].isIssued()) { cout << "Book is already issued.\\n"; return; }
    books[index].issue();
    saveBooks(books);
    cout << "Book issued successfully.\\n";
}

void returnBook() {
    vector<Book> books = loadBooks();
    int index = findBook(books, readInt("Enter book ID to return: "));
    if (index == -1) { cout << "Book not found.\\n"; return; }
    if (!books[index].isIssued()) { cout << "Book is already available.\\n"; return; }
    books[index].returnBook();
    saveBooks(books);
    cout << "Book returned successfully.\\n";
}

int main() {
    int choice;
    do {
        cout << "\\n================================\\n"
             << "       LIBRARY MANAGEMENT SYSTEM\\n"
             << "================================\\n"
             << "1. Add New Book\\n"
             << "2. Display All Books\\n"
             << "3. Search by Title or Author\\n"
             << "4. Issue Book\\n"
             << "5. Return Book\\n"
             << "0. Exit\\n";
        choice = readInt("Enter your choice: ");
        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBooks(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 0: cout << "Thank you for using the library system.\\n"; break;
            default: cout << "Invalid choice. Try again.\\n";
        }
    } while (choice != 0);
    return 0;
}
