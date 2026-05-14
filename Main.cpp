#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

struct Book
{
    int id{0};
    std::string title;
    std::string author;
    std::string genre;
    int total_copies{0};
    int available_copies{0};
    int selling_price{0};
    int renting_price{0};
    int bought_price{0};
};

struct User
{
    int id{0};
    std::string fname;
    std::string lname;
    int bought_amount{0};
    int borrowed_amount{0};
};

// Utility Functions
int getIntInput(const std::string &prompt);
std::string getStringInput(const std::string &prompt);
bool isEmpty(const std::string &filename);
int promptUser();
std::string trim(std::string s);

// Parsing Functions (Array-based, no vectors)
Book parseLineForBook(const std::string &line);
User parseLineForUser(const std::string &line);

// File Initialization
void headerForBooks(const std::string &filename);
void headerForUser(const std::string &filename);

// Administrator Functions
void addBook(const std::string &filename);                         // Auto-sorts by Title
void updateBookRecordbyadministrator(const std::string &filename); // Internal search
void deleteRecord(const std::string &filename, int bookID);        // Uses ID
void sortBook(const std::string &filename, int type);              // Bubble Sort (Title/Genre)

// User & Shared Functions
int loginUser(const std::string &filenameuser);               // Returns User ID
void displayAll(const std::string &filename);                 // Formatted table
void displayBookForUser(const Book &book);                    // Formatted single row
int searchBook(const std::string &filename, std::string key); // Returns ID
void recommendBooks(const std::string &filename);
bool check_subscription(const std::string &userFile, int userID);
void updateBookRecordbyUser(const std::string &filename, int bookID, int changeType);

// Workflows
void runAsAdministrator(const std::string &filename);
void runAsUser(const std::string &filename, const std::string &filenameuser);

int main()
{
    std::cout << "========BOOK STORE MANAGEMENT SYSTEM========" << std::endl;
    const std::string filename = "book.txt";
    const std::string filenameuser = "users.txt";

    if (isEmpty(filename))
        headerForBooks(filename);
    if (isEmpty(filenameuser))
        headerForUser(filenameuser);

    while (true)
    {
        int role = promptUser();
        if (role == 1)
            runAsAdministrator(filename);
        else if (role == 2)
            runAsUser(filename, filenameuser);
        else
            break;
    }
    return 0;
}

int promptUser()
{
    int choice = 0;
    while (true)
    {
        std::cout << "1. Enter as Administrator\n";
        std::cout << "2. Enter as User\n";
        std::cout << "3. Exit\n";
        choice = getIntInput("Choice: ");
        if (choice >= 1 && choice <= 3)
            break;
        std::cout << "Invalid choice. Try again.\n";
    }
    return choice;
}

int getIntInput(const std::string &prompt)
{
    int value;
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> value && value > 0)
        {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "Invalid input! Enter a valid number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string getStringInput(const std::string &prompt)
{
    std::string input;
    std::cout << prompt;
    std::getline(std::cin, input);
    // preserve input but trim whitespace; do not force uppercase for better display
    return trim(input);
}

bool isEmpty(const std::string &filename)
{
    std::ifstream file(filename);
    return !file || file.peek() == std::ifstream::traits_type::eof();
}

void headerForBooks(const std::string &filename)
{
    std::ofstream f(filename);
    f << std::left
      << std::setw(6) << "ID"
      << std::setw(25) << "TITLE"
      << std::setw(20) << "AUTHOR"
      << std::setw(18) << "GENRE"
      << std::setw(8) << "TOTAL"
      << std::setw(10) << "AVAIL"
      << std::setw(8) << "SELL"
      << std::setw(8) << "RENT"
      << std::setw(8) << "BOUGHT"
      << '\n';

    f << std::left
      << std::setw(6) << 1001 << std::setw(25) << "To Kill a Mockingbird"
      << std::setw(20) << "Harper Lee" << std::setw(18) << "Fiction"
      << std::setw(8) << 120 << std::setw(10) << 120
      << std::setw(8) << 450 << std::setw(8) << 50 << std::setw(8) << 300 << '\n';

    f << std::setw(6) << 1002 << std::setw(25) << "1984"
      << std::setw(20) << "George Orwell" << std::setw(18) << "Science Fiction"
      << std::setw(8) << 150 << std::setw(10) << 150
      << std::setw(8) << 500 << std::setw(8) << 60 << std::setw(8) << 400 << '\n';

    f << std::setw(6) << 1003 << std::setw(25) << "The Hobbit"
      << std::setw(20) << "J.R.R. Tolkien" << std::setw(18) << "Fantasy"
      << std::setw(8) << 200 << std::setw(10) << 200
      << std::setw(8) << 600 << std::setw(8) << 70 << std::setw(8) << 500 << '\n';

    f << std::setw(6) << 1004 << std::setw(25) << "Atomic Habits"
      << std::setw(20) << "James Clear" << std::setw(18) << "Self-Help"
      << std::setw(8) << 180 << std::setw(10) << 180
      << std::setw(8) << 550 << std::setw(8) << 65 << std::setw(8) << 420 << '\n';

    f << std::setw(6) << 1005 << std::setw(25) << "Sapiens"
      << std::setw(20) << "Yuval Noah Harari" << std::setw(18) << "History"
      << std::setw(8) << 140 << std::setw(10) << 140
      << std::setw(8) << 650 << std::setw(8) << 80 << std::setw(8) << 380 << '\n';

    f << std::setw(6) << 1006 << std::setw(25) << "Dune"
      << std::setw(20) << "Frank Herbert" << std::setw(18) << "Science Fiction"
      << std::setw(8) << 160 << std::setw(10) << 160
      << std::setw(8) << 580 << std::setw(8) << 75 << std::setw(8) << 410 << '\n';

    f << std::setw(6) << 1007 << std::setw(25) << "Harry Potter Stone"
      << std::setw(20) << "J.K. Rowling" << std::setw(18) << "Fantasy"
      << std::setw(8) << 300 << std::setw(10) << 300
      << std::setw(8) << 700 << std::setw(8) << 90 << std::setw(8) << 650 << '\n';

    f << std::setw(6) << 1008 << std::setw(25) << "The Alchemist"
      << std::setw(20) << "Paulo Coelho" << std::setw(18) << "Fiction"
      << std::setw(8) << 220 << std::setw(10) << 220
      << std::setw(8) << 480 << std::setw(8) << 55 << std::setw(8) << 360 << '\n';

    f << std::setw(6) << 1009 << std::setw(25) << "Rich Dad Poor Dad"
      << std::setw(20) << "Robert Kiyosaki" << std::setw(18) << "Self-Help"
      << std::setw(8) << 190 << std::setw(10) << 190
      << std::setw(8) << 520 << std::setw(8) << 60 << std::setw(8) << 430 << '\n';

    f << std::setw(6) << 1010 << std::setw(25) << "The Great Gatsby"
      << std::setw(20) << "F. Scott Fitzgerald" << std::setw(18) << "Fiction"
      << std::setw(8) << 130 << std::setw(10) << 130
      << std::setw(8) << 460 << std::setw(8) << 50 << std::setw(8) << 290 << '\n';

    f << std::setw(6) << 1011 << std::setw(25) << "Thinking Fast Slow"
      << std::setw(20) << "Daniel Kahneman" << std::setw(18) << "Self-Help"
      << std::setw(8) << 110 << std::setw(10) << 110
      << std::setw(8) << 600 << std::setw(8) << 70 << std::setw(8) << 310 << '\n';

    f << std::setw(6) << 1012 << std::setw(25) << "Foundation"
      << std::setw(20) << "Isaac Asimov" << std::setw(18) << "Science Fiction"
      << std::setw(8) << 170 << std::setw(10) << 170
      << std::setw(8) << 590 << std::setw(8) << 75 << std::setw(8) << 390 << '\n';

    f << std::setw(6) << 1013 << std::setw(25) << "Lord of the Rings"
      << std::setw(20) << "J.R.R. Tolkien" << std::setw(18) << "Fantasy"
      << std::setw(8) << 250 << std::setw(10) << 250
      << std::setw(8) << 750 << std::setw(8) << 95 << std::setw(8) << 600 << '\n';

    f << std::setw(6) << 1014 << std::setw(25) << "Guns Germs Steel"
      << std::setw(20) << "Jared Diamond" << std::setw(18) << "History"
      << std::setw(8) << 100 << std::setw(10) << 100
      << std::setw(8) << 620 << std::setw(8) << 85 << std::setw(8) << 280 << '\n';

    f << std::setw(6) << 1015 << std::setw(25) << "Brief History of Time"
      << std::setw(20) << "Stephen Hawking" << std::setw(18) << "Science Fiction"
      << std::setw(8) << 140 << std::setw(10) << 140
      << std::setw(8) << 680 << std::setw(8) << 90 << std::setw(8) << 350 << '\n';
}

void headerForUser(const std::string &filename)
{
    std::ofstream file(filename);
    file << "ID\tFNAME\tLNAME\tBOUGHT\tBORROWED\n";
}

void addBook(const std::string &filename)
{

    Book newBook;
    newBook.id = getIntInput("Enter book ID: ");
    newBook.title = getStringInput("Enter title: ");
    newBook.author = getStringInput("Enter author: ");
    newBook.genre = getStringInput("Enter genre: ");
    newBook.total_copies = getIntInput("Enter total copies: ");
    newBook.available_copies = newBook.total_copies;
    newBook.selling_price = getIntInput("Enter selling price: ");
    newBook.renting_price = getIntInput("Enter renting price: ");
    newBook.bought_price = getIntInput("Enter bought price: ");

    std::ifstream in(filename);
    std::ofstream out("temp.txt");
    std::string line;
    bool inserted = false;

    if (std::getline(in, line))
    {
        out << line << "\n";
    }

    while (std::getline(in, line))
    {
        if (line.empty())
            continue;

        Book currentBook = parseLineForBook(line);
        if (!inserted && newBook.title < currentBook.title)
        {
            out << std::left
                << std::setw(6) << newBook.id
                << std::setw(25) << newBook.title
                << std::setw(20) << newBook.author
                << std::setw(18) << newBook.genre
                << std::setw(8) << newBook.total_copies
                << std::setw(10) << newBook.available_copies
                << std::setw(8) << newBook.selling_price
                << std::setw(8) << newBook.renting_price
                << std::setw(8) << newBook.bought_price
                << '\n';

            inserted = true;
        }
        out << line << "\n";
    }

    if (!inserted)
    {
        out << std::left
            << std::setw(6) << newBook.id
            << std::setw(25) << newBook.title
            << std::setw(20) << newBook.author
            << std::setw(18) << newBook.genre
            << std::setw(8) << newBook.total_copies
            << std::setw(10) << newBook.available_copies
            << std::setw(8) << newBook.selling_price
            << std::setw(8) << newBook.renting_price
            << std::setw(8) << newBook.bought_price
            << '\n';
    }

    in.close();
    out.close();

    std::remove(filename.c_str());
    std::rename("temp.txt", filename.c_str());
    std::cout << "Book added and kept in alphabetical order.\n";
}

void displayAll(const std::string &filename)
{
    std::ifstream file(filename);
    std::string line;

    // Print Table Header
    std::cout << "\n"
              << std::left << std::setw(6) << "ID" << std::setw(25) << "TITLE"
              << std::setw(20) << "AUTHOR" << std::setw(15) << "GENRE" << "PRICE\n";
    std::cout << "--------------------------------------------------------------------------\n";

    std::getline(file, line); // Skip file header
    while (std::getline(file, line))
    {
        if (line.empty())
            continue;
        Book b = parseLineForBook(line);
        displayBookForUser(b);
    }
    std::cout << "--------------------------------------------------------------------------\n";
}

void displayBookForUser(const Book &book)
{
    std::cout << std::left
              << std::setw(6) << book.id
              << std::setw(25) << book.title
              << std::setw(20) << book.author
              << std::setw(15) << book.genre
              << "Avail: " << std::setw(5) << book.available_copies
              << " Price: Birr" << book.selling_price << '\n';
}

void updateBookRecordbyadministrator(const std::string &filename)
{

    int mode = getIntInput("Search by: 1 ID  2 TITLE  3 GENRE : ");
    int searchID = -1;
    std::string searchTerm;

    if (mode == 1)
        searchID = getIntInput("Enter book ID: ");
    else
        searchTerm = getStringInput("Enter value: ");

    std::ifstream in(filename);
    std::ofstream out("temp.txt");
    std::string line;
    bool found = false;

    if (std::getline(in, line))
        out << line << "\n";

    while (std::getline(in, line))
    {
        if (line.empty())
            continue;
        Book book = parseLineForBook(line);

        bool match = false;
        if (mode == 1 && book.id == searchID)
            match = true;
        else if (mode == 2 && book.title == searchTerm)
            match = true;
        else if (mode == 3 && book.genre == searchTerm)
            match = true;

        if (match && !found)
        {
            found = true;
            std::cout << "Editing book: " << book.title << "\n";

            int choice = getIntInput("Field to change: 1 ID 2 TITLE 3 AUTHOR 4 GENRE 5 TOTAL 6 AVAILABLE 7 SELL 8 RENT 9 BOUGHT: ");
            if (choice == 1)
                book.id = getIntInput("New ID: ");
            else if (choice == 2)
                book.title = getStringInput("New title: ");
            else if (choice == 3)
                book.author = getStringInput("New author: ");
            else if (choice == 4)
                book.genre = getStringInput("New genre: ");
            else if (choice == 5)
                book.total_copies = getIntInput("New total: ");
            else if (choice == 6)
                book.available_copies = getIntInput("New available: ");
            else if (choice == 7)
                book.selling_price = getIntInput("New sell price: ");
            else if (choice == 8)
                book.renting_price = getIntInput("New rent price: ");
            else if (choice == 9)
                book.bought_price = getIntInput("New bought price: ");

            out << std::left
                << std::setw(6) << book.id
                << std::setw(25) << book.title
                << std::setw(20) << book.author
                << std::setw(18) << book.genre
                << std::setw(8) << book.total_copies
                << std::setw(10) << book.available_copies
                << std::setw(8) << book.selling_price
                << std::setw(8) << book.renting_price
                << std::setw(8) << book.bought_price
                << '\n';
        }
        else
        {

            out << line << "\n";
        }
    }

    in.close();
    out.close();
    std::remove(filename.c_str());
    std::rename("temp.txt", filename.c_str());

    if (found)
        std::cout << "Update successful.\n";
    else
        std::cout << "Book not found.\n";
}

void sortBook(const std::string &filename, int type)
{
    const int MAX_BOOKS = 9999;
    Book bookshelf[MAX_BOOKS];
    int count = 0;

    // 1. Read data into memory
    std::ifstream in(filename);
    std::string header, line;

    if (!std::getline(in, header))
    {
        in.close();
        return;
    }

    while (std::getline(in, line) && count < MAX_BOOKS)
    {
        if (trim(line).empty())
            continue;
        bookshelf[count++] = parseLineForBook(line);
    }
    in.close(); // Close immediately after reading

    if (count <= 1)
        return;

    // 2. Bubble Sort
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            bool shouldSwap = false;
            if (type == 1 && bookshelf[j].title > bookshelf[j + 1].title)
                shouldSwap = true;
            else if (type == 2 && bookshelf[j].genre > bookshelf[j + 1].genre)
                shouldSwap = true;

            if (shouldSwap)
            {
                Book temp = bookshelf[j];
                bookshelf[j] = bookshelf[j + 1];
                bookshelf[j + 1] = temp;
            }
        }
    }

    // 3. Rewrite the file with the sorted array
    std::ofstream out(filename);
    out << header << "\n"; // Re-write the original header
    for (int i = 0; i < count; i++)
    {
        out << std::left
            << std::setw(6) << bookshelf[i].id
            << std::setw(25) << bookshelf[i].title
            << std::setw(20) << bookshelf[i].author
            << std::setw(18) << bookshelf[i].genre
            << std::setw(8) << bookshelf[i].total_copies
            << std::setw(10) << bookshelf[i].available_copies
            << std::setw(8) << bookshelf[i].selling_price
            << std::setw(8) << bookshelf[i].renting_price
            << std::setw(8) << bookshelf[i].bought_price
            << '\n';
    }
    out.close();

    std::cout << "Books sorted and file updated successfully.\n";
}

void updateBookRecordbyUser(const std::string &filename, int bookID, int changeType)
{
    std::ifstream in(filename);
    std::ofstream out("temp.txt");
    std::string line;
    bool updated = false;

    if (std::getline(in, line))
    {
        out << line << "\n";
    }

    while (std::getline(in, line))
    {
        if (line.empty())
            continue;

        Book book = parseLineForBook(line);

        if (book.id == bookID && !updated)
        {
            if (book.available_copies <= 0)
            {
                std::cout << "No copies available!\n";
                return;
            }

            if (changeType == 1)
            { // Buy
                book.available_copies--;
            }
            else if (changeType == 2)
            { // Borrow
                book.available_copies--;
            }
            else if (changeType == 3)
            { // Return
                book.available_copies++;
            }

            out << std::left
                << std::setw(6) << book.id
                << std::setw(25) << book.title
                << std::setw(20) << book.author
                << std::setw(18) << book.genre
                << std::setw(8) << book.total_copies
                << std::setw(10) << book.available_copies
                << std::setw(8) << book.selling_price
                << std::setw(8) << book.renting_price
                << std::setw(8) << book.bought_price
                << '\n';

            updated = true;
        }
        else
        {
            out << line << "\n";
        }
    }

    in.close();
    out.close();
    std::remove(filename.c_str());
    std::rename("temp.txt", filename.c_str());
}

std::string trim(std::string s)
{
    const std::string ws = " \t\r\n";
    size_t start = s.find_first_not_of(ws);

    // If the string is all whitespace, return an empty string
    if (start == std::string::npos)
        return "";

    size_t end = s.find_last_not_of(ws);
    return s.substr(start, end - start + 1);
}

Book parseLineForBook(const std::string &line)
{
    Book b;

    if (line.length() < 100)
        return b;

    try
    {

        b.id = std::stoi(trim(line.substr(0, 6)));
        b.title = trim(line.substr(6, 25));
        b.author = trim(line.substr(31, 20));
        b.genre = trim(line.substr(51, 18));
        b.total_copies = std::stoi(trim(line.substr(69, 8)));
        b.available_copies = std::stoi(trim(line.substr(77, 10)));
        b.selling_price = std::stoi(trim(line.substr(87, 8)));
        b.renting_price = std::stoi(trim(line.substr(95, 8)));
        b.bought_price = std::stoi(trim(line.substr(103, 8)));
    }
    catch (const std::exception &e)
    {
        return Book();
    }

    return b;
}

User parseLineForUser(const std::string &line)
{
    User u;
    if (line.empty())
        return u;

    std::stringstream ss(line);
    std::string field;
    std::string fields[5]; // The User struct has 5 columns: ID, FNAME, LNAME, BOUGHT, BORROWED
    int i = 0;

    // Split the line by tabs and trim whitespace from each piece
    while (std::getline(ss, field, '\t') && i < 5)
    {
        fields[i++] = trim(field);
    }

    // Only assign values if we found enough columns
    if (i >= 5)
    {
        u.id = std::stoi(fields[0]);
        u.fname = fields[1];
        u.lname = fields[2];
        u.bought_amount = std::stoi(fields[3]);
        u.borrowed_amount = std::stoi(fields[4]);
    }
    return u;
}

void deleteRecord(const std::string &filename, int bookID)
{
    std::ifstream in(filename);
    std::ofstream out("temp.txt");
    std::string line;

    if (std::getline(in, line))
        out << line << "\n";

    while (std::getline(in, line))
    {
        if (line.empty())
            continue;
        Book b = parseLineForBook(line);

        if (b.id != bookID)
            out << line << '\n';
    }
    in.close();
    out.close();
    std::remove(filename.c_str());
    std::rename("temp.txt", filename.c_str());
    std::cout << "Record deleted successfully.\n";
}

int searchBook(const std::string &filename, std::string key)
{
    std::ifstream file(filename);
    std::string line;

    std::string searchTerm;
    int searchID = -1;

    if (key == "id")
    {
        searchID = getIntInput("Enter Book ID: ");
    }
    else
    {
        searchTerm = getStringInput("Enter " + key + ": ");
    }

    std::getline(file, line);

    while (std::getline(file, line))
    {
        if (line.empty())
            continue;
        Book b = parseLineForBook(line);

        bool match = false;
        if (key == "id" && b.id == searchID)
            match = true;
        else if (key == "title" && b.title == searchTerm)
            match = true;
        else if (key == "genre" && b.genre == searchTerm)
            match = true;

        if (match)
        {
            std::cout << "\nBook Found:\n";
            displayBookForUser(b);
            return b.id;
        }
    }

    return -1;
}

void recommendBooks(const std::string &filename)
{
    std::string genre = getStringInput("What genre are you interested in? ");
    std::ifstream file(filename);
    std::string line;
    bool found = false;

    // 1. Print a nice header for the recommendations
    std::cout << "\n--- Recommended " << genre << " Books ---\n";
    std::cout << std::left << std::setw(6) << "ID" << std::setw(25) << "TITLE"
              << std::setw(20) << "AUTHOR" << "STATUS" << "\n";
    std::cout << "------------------------------------------------------------\n";

    // 2. Skip the file header
    std::getline(file, line);

    while (std::getline(file, line))
    {
        if (line.empty())
            continue;
        Book b = parseLineForBook(line);

        // 3. Match the genre (and check if it's available)
        if (b.genre == genre)
        {
            // We use our new display function logic here
            std::cout << std::left
                      << std::setw(6) << b.id
                      << std::setw(25) << b.title
                      << std::setw(20) << b.author;

            if (b.available_copies > 0)
                std::cout << "Available (" << b.available_copies << ")";
            else
                std::cout << "Out of Stock";

            std::cout << "\n";
            found = true;
        }
    }

    if (!found)
    {
        std::cout << "No books found in the '" << genre << "' genre.\n";
    }
    std::cout << "------------------------------------------------------------\n";
    file.close();
}

bool check_subscription(const std::string &userFile, int userID)
{
    std::ifstream in(userFile);
    std::string line;

    // Skip header
    std::getline(in, line);

    while (std::getline(in, line))
    {
        if (line.empty())
            continue;
        User u = parseLineForUser(line);

        if (u.id == userID)
        {
            // Logic: A user can't borrow more than 5 books at once
            if (u.borrowed_amount < 5)
            {
                std::cout << "Subscription valid. You have borrowed " << u.borrowed_amount << " books.\n";
                return true;
            }
            else
            {
                std::cout << "Limit reached! Please return a book before borrowing a new one.\n";
                return false;
            }
        }
    }

    std::cout << "User not found.\n";
    return false;
}

int loginUser(const std::string &filenameuser)
{
    int id = getIntInput("Enter your User ID to login: ");
    std::ifstream file(filenameuser);
    std::string line;
    std::getline(file, line); // Skip header

    while (std::getline(file, line))
    {
        if (line.empty())
            continue;
        User u = parseLineForUser(line);
        if (u.id == id)
        {
            std::cout << "Welcome back, " << u.fname << "!\n";
            return u.id;
        }
    }
    std::cout << "User ID not found.\n";
    return -1;
}

void runAsUser(const std::string &filename, const std::string &filenameuser)
{
    int currentUserID = loginUser(filenameuser);
    if (currentUserID == -1)
        return; // Exit if login fails

    while (true)
    {
        std::cout << "\n--- User Menu ---\n";
        std::cout << "1. View All Books\n";
        std::cout << "2. Search for a Book\n";
        std::cout << "3. Buy a Book\n";
        std::cout << "4. Borrow a Book\n";
        std::cout << "5. Return a Book\n";
        std::cout << "6. Get Recommendations (by Genre)\n";
        std::cout << "7. Back to Main Menu\n";

        int choice = getIntInput("Choice: ");

        if (choice == 1)
        {
            displayAll(filename);
        }
        else if (choice == 2)
        {
            searchBook(filename, "title");
        }
        else if (choice == 3)
        { // BUY
            int bookID = searchBook(filename, "title");
            if (bookID != -1)
            {
                updateBookRecordbyUser(filename, bookID, 1); // 1 = Buy
                std::cout << "Book purchased successfully!\n";
            }
        }
        else if (choice == 4)
        { // BORROW
            if (check_subscription(filenameuser, currentUserID))
            {
                int bookID = searchBook(filename, "title");
                if (bookID != -1)
                {
                    updateBookRecordbyUser(filename, bookID, 2); // 2 = Borrow
                    std::cout << "Book borrowed successfully!\n";
                }
            }
        }
        else if (choice == 5)
        { // RETURN
            int bookID = searchBook(filename, "title");
            if (bookID != -1)
            {
                updateBookRecordbyUser(filename, bookID, 3); // 3 = Return
                std::cout << "Book returned successfully!\n";
            }
        }
        else if (choice == 6)
        {
            recommendBooks(filename);
        }
        else if (choice == 7)
        {
            break;
        }
        else
        {
            std::cout << "Invalid choice.\n";
        }
    }
}

void runAsAdministrator(const std::string &filename)
{
    // Simple passcode check
    int pass = getIntInput("Enter Administrator Passcode: ");
    if (pass != 1234)
    {
        std::cout << "Invalid passcode! Access denied.\n";
        return;
    }

    while (true)
    {
        std::cout << "\n--- Administrator Menu ---\n";
        std::cout << "1. Add Book (Auto-sorts by Title)\n";
        std::cout << "2. Display All Books\n";
        std::cout << "3. Update a Book Record\n";
        std::cout << "4. Delete a Book\n";
        std::cout << "5. Sort Bookshelf\n";
        std::cout << "6. Back to Main Menu\n";

        int choice = getIntInput("Choice: ");

        if (choice == 1)
        {
            addBook(filename);
        }
        else if (choice == 2)
        {
            displayAll(filename);
        }
        else if (choice == 3)
        {
            // Our improved update function handles its own search inside
            updateBookRecordbyadministrator(filename);
        }
        else if (choice == 4)
        {
            // We search for the ID first, then pass it to delete
            int foundID = searchBook(filename, "id");
            if (foundID != -1)
            {
                deleteRecord(filename, foundID);
            }
            else
            {
                std::cout << "Delete cancelled. Book not found.\n";
            }
        }
        else if (choice == 5)
        {
            int sortType = getIntInput("Sort by: 1 Title | 2 Genre: ");
            if (sortType == 1 || sortType == 2)
            {
                sortBook(filename, sortType);
            }
            else
            {
                std::cout << "Invalid sort type.\n";
            }
        }
        else if (choice == 6)
        {
            break;
        }
        else
        {
            std::cout << "Invalid choice. Try again.\n";
        }
    }