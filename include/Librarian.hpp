#ifndef LIBRARIAN_HPP
#define LIBRARIAN_HPP

#include "Book.hpp"
#include "Member.hpp"
#include <ctime>
#include <vector>

class Librarian : public Member {
private:
   [[maybe_unused]] std::vector<Book> assignedBooks;

public:
   Librarian();
   Librarian(int id, const std::string &name);
   Librarian(int id, const std::string &name, const std::string &username,
             const std::string &passwordHash, bool active,
             std::time_t createdAt, std::time_t updatedAt);

   bool addBook(Book book);
   bool removeBook(int bookID);
   void updateBook(int bookID, Book newBookDetails);
};

#endif
