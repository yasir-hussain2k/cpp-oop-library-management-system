#include "Student.hpp"

Student::Student() : Member(), borrowedBooks(), penalty(0.0) {
   setRole("Student");
}

Student::Student(int id, const std::string &name)
    : Member(id, name, "Student"), borrowedBooks(), penalty(0.0) {}

Student::Student(int id, const std::string &name, const std::string &username,
                const std::string &passwordHash, bool active,
                std::time_t createdAt, std::time_t updatedAt)
    : Member(id, name, "Student"), borrowedBooks(), penalty(0.0) {
   (void)username;
   (void)passwordHash;
   (void)active;
   (void)createdAt;
   (void)updatedAt;
}

std::string Student::requestBook(int bookID) {
   return "Book request queued for ID " + std::to_string(bookID) + ".";
}

std::vector<Book> Student::viewAvailableBooks() {
   return {};
}

void Student::applyPenalty(double penaltyAmount) {
   penalty += penaltyAmount;
}
