#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <limits>
#include <map>
using namespace std;

// Constants
const int EXIT = 0;

struct Book {
    int id;
    string title;
    string author;
    string genre;
    string description;
    bool issued; // false = available, true = issued
    string issuedTo;
    string issuedDate;
    string addedDate;
    
    // Constructor
    Book(int id = 0, string title = "", string author = "", string genre = "Other", 
         string description = "", bool issued = false, string issuedTo = "", 
         string issuedDate = "", string addedDate = "")
        : id(id), title(title), author(author), genre(genre), description(description),
          issued(issued), issuedTo(issuedTo), issuedDate(issuedDate), addedDate(addedDate) {}
};

vector<Book> library;
const string DATA_FILE = "library_data.txt";

// Utility functions
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

string getCurrentDateTime() {
    time_t now = time(0);
    char* dt = ctime(&now);
    string result(dt);
    result.pop_back(); // Remove newline
    return result;
}

void printHeader(const string& title) {
    cout << "\n" << string(60, '=') << endl;
    cout << "  " << title << endl;
    cout << string(60, '=') << endl;
}

void printSeparator() {
    cout << string(60, '-') << endl;
}

// File operations
void saveToFile() {
    ofstream file(DATA_FILE);
    if (file.is_open()) {
        file << library.size() << endl;
        for (const auto& book : library) {
            file << book.id << "|" << book.title << "|" << book.author << "|" 
                 << book.genre << "|" << book.description << "|" << book.issued 
                 << "|" << book.issuedTo << "|" << book.issuedDate << "|" << book.addedDate << endl;
        }
        file.close();
    }
}

void loadFromFile() {
    ifstream file(DATA_FILE);
    if (file.is_open()) {
        int size;
        file >> size;
        file.ignore();
        
        library.clear();
        for (int i = 0; i < size; i++) {
            Book book;
            string line;
            getline(file, line);
            
            size_t pos = 0;
            string delimiter = "|";
            vector<string> tokens;
            
            while ((pos = line.find(delimiter)) != string::npos) {
                tokens.push_back(line.substr(0, pos));
                line.erase(0, pos + delimiter.length());
            }
            tokens.push_back(line);
            
            if (tokens.size() >= 9) {
                book.id = stoi(tokens[0]);
                book.title = tokens[1];
                book.author = tokens[2];
                book.genre = tokens[3];
                book.description = tokens[4];
                book.issued = (tokens[5] == "1");
                book.issuedTo = tokens[6];
                book.issuedDate = tokens[7];
                book.addedDate = tokens[8];
                library.push_back(book);
            }
        }
        file.close();
    }
}

// Input validation
bool isValidId(int id) {
    return id > 0;
}

bool isDuplicateId(int id) {
    return any_of(library.begin(), library.end(), 
                  [id](const Book& book) { return book.id == id; });
}

string getValidInput(const string& prompt, bool allowEmpty = false) {
    string input;
    do {
        cout << prompt;
        getline(cin, input);
        if (allowEmpty || !input.empty()) {
            break;
        }
        cout << "❌ This field cannot be empty. Please try again.\n";
    } while (true);
    return input;
}

int getValidId(const string& prompt) {
    int id;
    while (true) {
        cout << prompt;
        if (cin >> id && isValidId(id)) {
            cin.ignore();
            return id;
        }
        cout << "❌ Invalid ID. Please enter a positive number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Add book
void addBook() {
    printHeader("ADD NEW BOOK");
    
    int id = getValidId("Enter Book ID: ");
    
    // Check for duplicate ID
    if (isDuplicateId(id)) {
        cout << "❌ Error: Book ID already exists!\n";
        pauseScreen();
        return;
    }
    
    string title = getValidInput("Enter Title: ");
    string author = getValidInput("Enter Author: ");
    string genre = getValidInput("Enter Genre (or press Enter for 'Other'): ", true);
    if (genre.empty()) genre = "Other";
    
    string description = getValidInput("Enter Description (optional): ", true);
    
    Book newBook(id, title, author, genre, description, false, "", "", getCurrentDateTime());
    library.push_back(newBook);
    saveToFile();
    
    cout << "\n✅ Book added successfully!\n";
    cout << "📖 " << title << " by " << author << " (ID: " << id << ")\n";
    pauseScreen();
}

// Search by ID
void searchByID() {
    printHeader("SEARCH BY ID");
    int id = getValidId("Enter Book ID: ");
    
    auto it = find_if(library.begin(), library.end(), 
                      [id](const Book& book) { return book.id == id; });
    
    if (it != library.end()) {
        cout << "\n✅ Book Found!\n";
        printSeparator();
        cout << "📖 ID: " << it->id << endl;
        cout << "📚 Title: " << it->title << endl;
        cout << "✍️  Author: " << it->author << endl;
        cout << "🏷️  Genre: " << it->genre << endl;
        if (!it->description.empty()) {
            cout << "📝 Description: " << it->description << endl;
        }
        cout << "📊 Status: " << (it->issued ? "Issued" : "Available") << endl;
        if (it->issued) {
            cout << "👤 Issued to: " << it->issuedTo << endl;
            cout << "📅 Issued on: " << it->issuedDate << endl;
        }
        cout << "📅 Added on: " << it->addedDate << endl;
    } else {
        cout << "\n❌ Book not found!\n";
    }
    pauseScreen();
}

// Search by Title
void searchByTitle() {
    printHeader("SEARCH BY TITLE");
    string title = getValidInput("Enter Title (or part of title): ");
    
    vector<Book> results;
    for (const auto& book : library) {
        if (book.title.find(title) != string::npos) {
            results.push_back(book);
        }
    }
    
    if (results.empty()) {
        cout << "\n❌ No books found with that title!\n";
    } else {
        cout << "\n✅ Found " << results.size() << " book(s):\n";
        printSeparator();
        for (const auto& book : results) {
            cout << "📖 ID: " << setw(5) << book.id 
                 << " | " << setw(25) << book.title.substr(0, 25)
                 << " | " << setw(20) << book.author.substr(0, 20)
                 << " | " << setw(10) << book.genre
                 << " | " << (book.issued ? "Issued" : "Available") << endl;
        }
    }
    pauseScreen();
}

// Search by Author
void searchByAuthor() {
    printHeader("SEARCH BY AUTHOR");
    string author = getValidInput("Enter Author name (or part of name): ");
    
    vector<Book> results;
    for (const auto& book : library) {
        if (book.author.find(author) != string::npos) {
            results.push_back(book);
        }
    }
    
    if (results.empty()) {
        cout << "\n❌ No books found by that author!\n";
    } else {
        cout << "\n✅ Found " << results.size() << " book(s):\n";
        printSeparator();
        for (const auto& book : results) {
            cout << "📖 ID: " << setw(5) << book.id 
                 << " | " << setw(25) << book.title.substr(0, 25)
                 << " | " << setw(20) << book.author.substr(0, 20)
                 << " | " << setw(10) << book.genre
                 << " | " << (book.issued ? "Issued" : "Available") << endl;
        }
    }
    pauseScreen();
}

// Display all books
void displayBooks() {
    printHeader("LIBRARY BOOKS");
    
    if (library.empty()) {
        cout << "📚 No books in library.\n";
        pauseScreen();
        return;
    }
    
    cout << "📊 Total Books: " << library.size() << endl;
    printSeparator();
    cout << setw(5) << "ID" << " | " << setw(25) << "Title" 
         << " | " << setw(20) << "Author" << " | " << setw(12) << "Genre" 
         << " | " << setw(10) << "Status" << " | " << setw(15) << "Issued To" << endl;
    printSeparator();
    
    for (const auto& book : library) {
        cout << setw(5) << book.id 
             << " | " << setw(25) << book.title.substr(0, 25)
             << " | " << setw(20) << book.author.substr(0, 20)
             << " | " << setw(12) << book.genre
             << " | " << setw(10) << (book.issued ? "Issued" : "Available")
             << " | " << setw(15) << (book.issued ? book.issuedTo.substr(0, 15) : "N/A") << endl;
    }
    pauseScreen();
}

// Display statistics
void displayStats() {
    printHeader("LIBRARY STATISTICS");
    
    int totalBooks = library.size();
    int availableBooks = 0;
    int issuedBooks = 0;
    
    for (const auto& book : library) {
        if (book.issued) {
            issuedBooks++;
        } else {
            availableBooks++;
        }
    }
    
    cout << "📊 Total Books: " << totalBooks << endl;
    cout << "📖 Available: " << availableBooks << endl;
    cout << "📤 Issued: " << issuedBooks << endl;
    cout << "📈 Available Rate: " << fixed << setprecision(1) 
         << (totalBooks > 0 ? (double)availableBooks/totalBooks*100 : 0) << "%" << endl;
    
    // Genre statistics
    map<string, int> genreCount;
    for (const auto& book : library) {
        genreCount[book.genre]++;
    }
    
    if (!genreCount.empty()) {
        cout << "\n📚 Books by Genre:\n";
        for (const auto& pair : genreCount) {
            cout << "   " << pair.first << ": " << pair.second << " books\n";
        }
    }
    
    pauseScreen();
}

// Issue a book
void issueBook() {
    printHeader("ISSUE BOOK");
    int id = getValidId("Enter Book ID to issue: ");
    
    auto it = find_if(library.begin(), library.end(), 
                      [id](const Book& book) { return book.id == id; });
    
    if (it != library.end()) {
        if (!it->issued) {
            string borrower = getValidInput("Enter borrower name: ");
            it->issued = true;
            it->issuedTo = borrower;
            it->issuedDate = getCurrentDateTime();
            saveToFile();
            cout << "\n✅ Book issued successfully to " << borrower << "!\n";
            cout << "📖 " << it->title << " by " << it->author << endl;
        } else {
            cout << "\n❌ Book is already issued to " << it->issuedTo << "!\n";
            cout << "📅 Issued on: " << it->issuedDate << endl;
        }
    } else {
        cout << "\n❌ Book not found!\n";
    }
    pauseScreen();
}

// Return a book
void returnBook() {
    printHeader("RETURN BOOK");
    int id = getValidId("Enter Book ID to return: ");
    
    auto it = find_if(library.begin(), library.end(), 
                      [id](const Book& book) { return book.id == id; });
    
    if (it != library.end()) {
        if (it->issued) {
            cout << "\n📖 Book: " << it->title << " by " << it->author << endl;
            cout << "👤 Currently issued to: " << it->issuedTo << endl;
            cout << "📅 Issued on: " << it->issuedDate << endl;
            
            string confirm = getValidInput("\nConfirm return? (y/n): ");
            if (confirm == "y" || confirm == "Y") {
                it->issued = false;
                it->issuedTo = "";
                it->issuedDate = "";
                saveToFile();
                cout << "\n✅ Book returned successfully!\n";
            } else {
                cout << "\n❌ Return cancelled.\n";
            }
        } else {
            cout << "\n❌ Book was not issued!\n";
        }
    } else {
        cout << "\n❌ Book not found!\n";
    }
    pauseScreen();
}

// Edit a book
void editBook() {
    printHeader("EDIT BOOK");
    int id = getValidId("Enter Book ID to edit: ");
    
    auto it = find_if(library.begin(), library.end(), 
                      [id](const Book& book) { return book.id == id; });
    
    if (it != library.end()) {
        cout << "\n📖 Current details:\n";
        printSeparator();
        cout << "Title: " << it->title << endl;
        cout << "Author: " << it->author << endl;
        cout << "Genre: " << it->genre << endl;
        cout << "Description: " << it->description << endl;
        
        cout << "\nEnter new details (press Enter to keep current):\n";
        
        string newTitle = getValidInput("New title: ", true);
        if (!newTitle.empty()) it->title = newTitle;
        
        string newAuthor = getValidInput("New author: ", true);
        if (!newAuthor.empty()) it->author = newAuthor;
        
        string newGenre = getValidInput("New genre: ", true);
        if (!newGenre.empty()) it->genre = newGenre;
        
        string newDesc = getValidInput("New description: ", true);
        if (!newDesc.empty()) it->description = newDesc;
        
        saveToFile();
        cout << "\n✅ Book updated successfully!\n";
    } else {
        cout << "\n❌ Book not found!\n";
    }
    pauseScreen();
}

// Delete a book
void deleteBook() {
    printHeader("DELETE BOOK");
    int id = getValidId("Enter Book ID to delete: ");
    
    auto it = find_if(library.begin(), library.end(), 
                      [id](const Book& book) { return book.id == id; });
    
    if (it != library.end()) {
        cout << "\n📖 Book: " << it->title << " by " << it->author << endl;
        if (it->issued) {
            cout << "⚠️  Warning: This book is currently issued to " << it->issuedTo << "!\n";
        }
        
        string confirm = getValidInput("\nAre you sure you want to delete this book? (y/n): ");
        if (confirm == "y" || confirm == "Y") {
            library.erase(it);
            saveToFile();
            cout << "\n✅ Book deleted successfully!\n";
        } else {
            cout << "\n❌ Deletion cancelled.\n";
        }
    } else {
        cout << "\n❌ Book not found!\n";
    }
    pauseScreen();
}

int main() {
    // Load data from file on startup
    loadFromFile();
    
    int choice;
    do {
        clearScreen();
        cout << "╔══════════════════════════════════════════════════════════════╗" << endl;
        cout << "║                    📚 LIBRARY MANAGEMENT SYSTEM 📚            ║" << endl;
        cout << "╠══════════════════════════════════════════════════════════════╣" << endl;
        cout << "║  Total Books: " << setw(8) << library.size() << "                                           ║" << endl;
        cout << "╠══════════════════════════════════════════════════════════════╣" << endl;
        cout << "║  1. 📖 Add New Book                                        ║" << endl;
        cout << "║  2. 🔍 Search by ID                                        ║" << endl;
        cout << "║  3. 🔍 Search by Title                                     ║" << endl;
        cout << "║  4. 🔍 Search by Author                                    ║" << endl;
        cout << "║  5. 📋 Display All Books                                   ║" << endl;
        cout << "║  6. 📊 View Statistics                                     ║" << endl;
        cout << "║  7. 📤 Issue Book                                          ║" << endl;
        cout << "║  8. 📥 Return Book                                         ║" << endl;
        cout << "║  9. ✏️  Edit Book                                           ║" << endl;
        cout << "║ 10. 🗑️  Delete Book                                         ║" << endl;
        cout << "║ 11. 🌐 Open Web Interface                                  ║" << endl;
        cout << "║  0. 🚪 Exit                                                ║" << endl;
        cout << "╚══════════════════════════════════════════════════════════════╝" << endl;
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addBook(); break;
            case 2: searchByID(); break;
            case 3: searchByTitle(); break;
            case 4: searchByAuthor(); break;
            case 5: displayBooks(); break;
            case 6: displayStats(); break;
            case 7: issueBook(); break;
            case 8: returnBook(); break;
            case 9: editBook(); break;
            case 10: deleteBook(); break;
            case 11: {
                cout << "\n🌐 Opening web interface...\n";
                cout << "Please open 'library_web.html' in your web browser.\n";
                cout << "The web interface provides a modern GUI for the library system.\n";
                pauseScreen();
                break;
            }
            case 0: {
                cout << "\n💾 Saving data...\n";
                saveToFile();
                cout << "👋 Thank you for using Library Management System!\n";
                cout << "Goodbye! 👋\n";
                break;
            }
            default: {
                cout << "\n❌ Invalid choice! Please try again.\n";
                pauseScreen();
            }
        }
    } while (choice != EXIT);

    return 0;
}
