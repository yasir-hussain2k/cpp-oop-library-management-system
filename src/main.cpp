#include "Library.hpp"
#include "utils.hpp"
#include <iostream>

int main() {
  Library lib;

  lib.addBook(Book(1, "1984", "George Orwell"));
  lib.addBook(Book(2, "To Kill a Mockingbird", "Harper Lee"));

  lib.addMember(Member(1, "Alice"));
  lib.addMember(Member(2, "Bob"));

  int choice, bookId;

  while (true) {
    clearScreen();
    std::cout << "Library Management System\n";
    std::cout << "1. List Books\n";
    std::cout << "2. List Members\n";
    std::cout << "3. Issue Book\n";
    std::cout << "4. Return Book\n";
    std::cout << "5. Exit\n";
    std::cout << "Enter choice: ";
    std::cin >> choice;

    switch (choice) {
    case 1:
      lib.listBooks();
      break;
    case 2:
      lib.listMembers();
      break;
    case 3:
      std::cout << "Enter Book ID to issue: ";
      std::cin >> bookId;
      lib.issueBook(bookId);
      break;
    case 4:
      std::cout << "Enter Book ID to return: ";
      std::cin >> bookId;
      lib.returnBook(bookId);
      break;
    case 5:
      return 0;
    default:
      std::cout << "Invalid choice.\n";
    }

    std::cout << "\nPress Enter to continue...";
    std::cin.ignore();
    std::cin.get();
  }
}
