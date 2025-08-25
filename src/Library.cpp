#include "Library.hpp"
#include <iostream>

void Library::addBook(const Book &book) {
  books.push_back(book);
}

void Library::addMember(const Member &member) {
  members.push_back(member);
}

void Library::issueBook(int bookId) {
  for (auto &book : books) {
    if (book.getId() == bookId) {
      if (!book.getStatus()) {
        book.issueBook();
        std::cout << "Book issued.\n";
      } else {
        std::cout << "Book already issued.\n";
      }
      return;
    }
  }
  std::cout << "Book not found.\n";
}

void Library::returnBook(int bookId) {
  for (auto &book : books) {
    if (book.getId() == bookId) {
      if (book.getStatus()) {
        book.returnBook();
        std::cout << "Book returned.\n";
      } else {
        std::cout << "Book was not issued.\n";
      }
      return;
    }
  }
  std::cout << "Book not found.\n";
}

void Library::listBooks() const {
  for (const auto &book : books) {
    std::cout << book.getId() << ": " << book.getTitle() << " by " << book.getAuthor()
              << (book.getStatus() ? " [Issued]" : " [Available]") << "\n";
  }
}

void Library::listMembers() const {
  for (const auto &member : members) {
    std::cout << member.getId() << ": " << member.getName() << "\n";
  }
}
