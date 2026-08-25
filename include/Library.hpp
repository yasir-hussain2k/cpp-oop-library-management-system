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
  bool addBook(const Book &book);
  bool addMember(const Member &member);

  bool issueBook(int bookId);
  bool returnBook(int bookId);

  void listBooks() const;
  void listMembers() const;
};

#endif
