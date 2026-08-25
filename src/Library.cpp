#include "Library.hpp"
#include <iostream>

bool Library::addBook(const Book &book) {
  for (const auto &existingBook : books) {
     if (existingBook.getId() == book.getId()) {
        return false;
     }
  }
  books.push_back(book);
  return true;
}

bool Library::addMember(const Member &member) {
  for (const auto &existingMember : members) {
     if (existingMember.getId() == member.getId()) {
        return false;
     }
  }
  members.push_back(member);
  return true;
}

bool Library::issueBook(int bookId) {
  for (auto &book : books) {
    if (book.getId() == bookId) {
      if (!book.getStatus()) {
        bool success = book.issueBook();
        if (success) {
          std::cout << "Book issued.\n";
          return true;
        }
      } else {
        std::cout << "Book already issued.\n";
      }
      return false;
    }
  }
  std::cout << "Book not found.\n";
  return false;
}

bool Library::returnBook(int bookId) {
  for (auto &book : books) {
    if (book.getId() == bookId) {
      if (book.getStatus()) {
        bool success = book.returnBook();
        if (success) {
          std::cout << "Book returned.\n";
          return true;
        }
      } else {
        std::cout << "Book was not issued.\n";
      }
      return false;
    }
  }
  std::cout << "Book not found.\n";
  return false;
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
