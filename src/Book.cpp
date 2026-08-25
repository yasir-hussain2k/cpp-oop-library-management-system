#include "Book.hpp"

Book::Book(int id, const std::string &title, const std::string &author)
    : id(id), title(title), author(author), isIssued(false) {}

int Book::getId() const { return id; }
std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
bool Book::getStatus() const { return isIssued; }

bool Book::issueBook() {
   if (isIssued) {
      return false;
   }
   isIssued = true;
   return true;
}

bool Book::returnBook() {
   if (!isIssued) {
      return false;
   }
   isIssued = false;
   return true;
}
