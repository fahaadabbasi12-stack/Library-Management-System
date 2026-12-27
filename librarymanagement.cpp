
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <limits>
#include <algorithm>
#include <cctype>

using namespace std;

class Book {
private:
    int ID;
    string title;
    string author;
    float price;
    bool isAvailable;

public:
    // Default Constructor
    Book() {
        ID = 0;
        title = "Unknown";
        author = "Unknown";
        price = 0.0;
        isAvailable = true;
    }

    // Parameterized Constructor
    Book(int id, string t, string a, float p, bool available) {
        ID = id;
        title = t;
        author = a;
        price = p;
        isAvailable = available;
    }

    // Getter Functions
    int getID() const {
        return ID;
    }

    string getTitle() const {
        return title;
    }

    string getAuthor() const {
        return author;
    }

    float getPrice() const {
        return price;
    }

    bool getAvailability() const {
        return isAvailable;
    }

    // Setter Functions
    void setTitle(string t) {
        title = t;
    }

    void setAuthor(string a) {
        author = a;
    }

    void setPrice(float p) {
        price = p;
    }

    void setAvailability(bool available) {
        isAvailable = available;
    }

    // Display Book Information
    void displayBook() const {
        cout << "\nBook ID: " << ID;
        cout << "\nTitle: " << title;
        cout << "\nAuthor: " << author;
        cout << "\nPrice: " << price;
        cout << "\nStatus: "
             << (isAvailable ? "Available" : "Issued");
        cout << "\n--------------------------\n";
    }
};

// Global Book Vector
vector<Book> books;

// Function to find book by ID
int findBook(int id) {
    for (int i = 0; i < books.size(); i++) {
        if (books[i].getID() == id) {
            return i;
        }
    }
    return -1;
}

// Input validation functions
int readInt(string message) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input! Enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

float readPrice(string message) {
    float value;

    while (true) {
        cout << message;

        if (cin >> value && value >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid price! Enter a non-negative number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(string message) {
    string value;

    while (true) {
        cout << message;
        getline(cin, value);

        if (!value.empty() && value.find('|') == string::npos) {
            return value;
        }

        cout << "Input cannot be empty or contain |. Try again.\n";
    }
}

// Save Books to File
void saveBooks() {
    ofstream file("books.txt");

    if (!file) {
        cout << "Error saving file!\n";
        return;
    }

    for (const Book &b : books) {
        file << b.getID() << "|"
             << b.getTitle() << "|"
             << b.getAuthor() << "|"
             << b.getPrice() << "|"
             << b.getAvailability() << "\n";
    }

    file.close();
}

// Load Books from File
void loadBooks() {
    ifstream file("books.txt");

    if (!file) {
        return;
    }

    books.clear();

    string line;

    while (getline(file, line)) {
        stringstream ss(line);

        string id, title, author, price, availability;

        if (getline(ss, id, '|') &&
            getline(ss, title, '|') &&
            getline(ss, author, '|') &&
            getline(ss, price, '|') &&
            getline(ss, availability)) {

            try {
                int bookID = stoi(id);
                float bookPrice = stof(price);
                bool available = (availability == "1");

                if (bookPrice >= 0 && findBook(bookID) == -1) {
                    books.push_back(
                        Book(bookID, title, author, bookPrice, available)
                    );
                }
            }
            catch (...) {
                continue;
            }
        }
    }

    file.close();
}

// Add Book
void addBook() {
    int id = readInt("Enter Book ID: ");

    if (id <= 0) {
        cout << "Book ID must be positive!\n";
        return;
    }

    if (findBook(id) != -1) {
        cout << "Book ID already exists!\n";
        return;
    }

    string title = readText("Enter Book Title: ");
    string author = readText("Enter Author Name: ");
    float price = readPrice("Enter Book Price: ");

    Book newBook(id, title, author, price, true);

    books.push_back(newBook);

    saveBooks();

    cout << "\nBook added successfully!\n";
}

// View All Books
void viewBooks() {
    if (books.empty()) {
        cout << "\nNo books available!\n";
        return;
    }

    cout << "\n===== ALL BOOKS =====\n";

    for (const Book &b : books) {
        b.displayBook();
    }
}

// Search Book
void searchBook() {
    cout << "\n1. Search by ID";
    cout << "\n2. Search by Title";
    cout << "\n3. Search by Author\n";

    int choice = readInt("Enter choice: ");

    bool found = false;

    if (choice == 1) {
        int id = readInt("Enter Book ID: ");
        int index = findBook(id);

        if (index != -1) {
            books[index].displayBook();
            found = true;
        }
    }
    else if (choice == 2 || choice == 3) {
        string keyword = readText("Enter search text: ");

        transform(keyword.begin(), keyword.end(),
                  keyword.begin(),
                  [](unsigned char c) { return tolower(c); });

        for (const Book &b : books) {
            string value = (choice == 2)
                           ? b.getTitle()
                           : b.getAuthor();

            transform(value.begin(), value.end(),
                      value.begin(),
                      [](unsigned char c) { return tolower(c); });

            if (value.find(keyword) != string::npos) {
                b.displayBook();
                found = true;
            }
        }
    }
    else {
        cout << "Invalid choice!\n";
        return;
    }

    if (!found) {
        cout << "\nBook not found!\n";
    }
}

// Update Book
void updateBook() {
    int id = readInt("Enter Book ID to update: ");

    int index = findBook(id);

    if (index == -1) {
        cout << "Book not found!\n";
        return;
    }

    cout << "\nEnter new information:\n";

    string title = readText("Enter New Title: ");
    string author = readText("Enter New Author: ");
    float price = readPrice("Enter New Price: ");

    books[index].setTitle(title);
    books[index].setAuthor(author);
    books[index].setPrice(price);

    saveBooks();

    cout << "\nBook updated successfully!\n";
}

// Delete Book
void deleteBook() {
    int id = readInt("Enter Book ID to delete: ");

    int index = findBook(id);

    if (index == -1) {
        cout << "Book not found!\n";
        return;
    }

    books.erase(books.begin() + index);

    saveBooks();

    cout << "\nBook deleted successfully!\n";
}

// Issue Book
void issueBook() {
    int id = readInt("Enter Book ID to issue: ");

    int index = findBook(id);

    if (index == -1) {
        cout << "Book not found!\n";
        return;
    }

    if (!books[index].getAvailability()) {
        cout << "Book is already issued!\n";
        return;
    }

    books[index].setAvailability(false);

    saveBooks();

    cout << "\nBook issued successfully!\n";
}

// Return Book
void returnBook() {
    int id = readInt("Enter Book ID to return: ");

    int index = findBook(id);

    if (index == -1) {
        cout << "Book not found!\n";
        return;
    }

    if (books[index].getAvailability()) {
        cout << "This book is already available!\n";
        return;
    }

    books[index].setAvailability(true);

    saveBooks();

    cout << "\nBook returned successfully!\n";
}

// Main Function
int main() {

    loadBooks();

    int choice;

    do {
        cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add Book\n";
        cout << "2. View Books\n";
        cout << "3. Search Book\n";
        cout << "4. Update Book Information\n";
        cout << "5. Delete Book\n";
        cout << "6. Issue Book\n";
        cout << "7. Return Book\n";
        cout << "8. Save Books\n";
        cout << "9. Exit\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {

            case 1:
                addBook();
                break;

            case 2:
                viewBooks();
                break;

            case 3:
                searchBook();
                break;

            case 4:
                updateBook();
                break;

            case 5:
                deleteBook();
                break;

            case 6:
                issueBook();
                break;

            case 7:
                returnBook();
                break;

            case 8:
                saveBooks();
                cout << "Books saved successfully!\n";
                break;

            case 9:
                saveBooks();
                cout << "\nThank you for using Library Management System!\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 9);

    return 0;
}
