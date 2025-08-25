#ifndef BOOK_HPP
#define BOOK_HPP

#include <string>

class Book {
private:
  int id;
  std::string title;
  std::string author;
  bool isIssued;

public:
  Book(int id, const std::string &title, const std::string &author);

  int getId() const;
  std::string getTitle() const;
  std::string getAuthor() const;
  bool getStatus() const;

  void issueBook();
  void returnBook();
};

#endif
