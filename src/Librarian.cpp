#include "Librarian.hpp"

Librarian::Librarian() : Member(), assignedBooks() {
   setRole("Librarian");
}

Librarian::Librarian(int id, const std::string &name)
    : Member(id, name, "Librarian"), assignedBooks() {}

Librarian::Librarian(int id, const std::string &name, const std::string &username,
                     const std::string &passwordHash, bool active,
                     std::time_t createdAt, std::time_t updatedAt)
    : Member(id, name, "Librarian"), assignedBooks() {
   (void)username;
   (void)passwordHash;
   (void)active;
   (void)createdAt;
   (void)updatedAt;
}

bool Librarian::addBook(Book book) {
   assignedBooks.push_back(book);
   return true;
}

bool Librarian::removeBook(int bookID) {
   for (auto it = assignedBooks.begin(); it != assignedBooks.end(); ++it) {
      if (it->getId() == bookID) {
         assignedBooks.erase(it);
         return true;
      }
   }
   return false;
}

void Librarian::updateBook(int bookID, Book newBookDetails) {
   for (auto &book : assignedBooks) {
      if (book.getId() == bookID) {
         book = newBookDetails;
         return;
      }
   }
}
