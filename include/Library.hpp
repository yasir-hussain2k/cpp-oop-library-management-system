#ifndef LIBRARY_HPP
#define LIBRARY_HPP

#include "Book.hpp"
#include "Member.hpp"
#include <vector>

class Library {
private:
  std::vector<Book> books;
  std::vector<Member> members;

public:
  void addBook(const Book &book);
  void addMember(const Member &member);

  void issueBook(int bookId);
  void returnBook(int bookId);

  void listBooks() const;
  void listMembers() const;
};

#endif
