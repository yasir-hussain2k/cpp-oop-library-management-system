#ifndef STUDENT_HPP
#define STUDENT_HPP

#include "Book.hpp"
#include "Member.hpp"
#include <ctime>
#include <vector>

class Student : public Member {
private:
   [[maybe_unused]] std::vector<Book> borrowedBooks;
   [[maybe_unused]] double penalty;

public:
   Student();
   Student(int id, const std::string &name);
   Student(int id, const std::string &name, const std::string &username,
           const std::string &passwordHash, bool active,
           std::time_t createdAt, std::time_t updatedAt);

   std::string requestBook(int bookID);
   std::vector<Book> viewAvailableBooks();
   void applyPenalty(double penaltyAmount);
};

#endif
