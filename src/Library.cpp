#include "Library.hpp"

#include "domain/items/Book.hpp"
#include "exceptions/LibraryException.hpp"

#include <algorithm>
#include <iostream>
#include <utility>

namespace {

bool isBookLike(const lms::domain::LibraryItem& item) {
  return true;
}

}  // namespace

void Library::addItem(std::unique_ptr<lms::domain::LibraryItem> item) {
  if (!item) {
    throw lms::exceptions::InvalidInputException("Cannot add a null item");
  }
  const int id = item->getId();
  for (const auto& existing : items_) {
    if (existing->getId() == id) {
      throw lms::exceptions::DuplicateItemException(id);
    }
  }
  items_.push_back(std::move(item));
}

bool Library::removeItem(int id) {
  auto it = std::find_if(items_.begin(), items_.end(),
                         [id](const auto& i) { return i->getId() == id; });
  if (it == items_.end()) {
    return false;
  }
  items_.erase(it);
  return true;
}

std::optional<lms::domain::LibraryItem*> Library::findItem(int id) {
  for (auto& item : items_) {
    if (item->getId() == id) {
      return item.get();
    }
  }
  return std::nullopt;
}

void Library::addMember(std::unique_ptr<lms::domain::Member> member) {
  if (!member) {
    throw lms::exceptions::InvalidInputException("Cannot add a null member");
  }
  const int id = member->getId();
  for (const auto& existing : members_) {
    if (existing->getId() == id) {
      throw lms::exceptions::DuplicateItemException(id);
    }
  }
  members_.push_back(std::move(member));
}

std::optional<lms::domain::Member*> Library::findMember(int id) {
  for (auto& member : members_) {
    if (member->getId() == id) {
      return member.get();
    }
  }
  return std::nullopt;
}

void Library::addBook(const lms::domain::Book& book) {
  addItem(std::make_unique<lms::domain::Book>(book));
}

void Library::addMember(const lms::domain::Member& member) {
  // The legacy test path passes a base `Member`.  We must keep the concrete
  // runtime type so the UI prints the right subclass name; the cleanest way
  // is to clone through the polymorphic clone() virtual.
  addMember(member.clone());
}

bool Library::issueBook(int bookId) {
  auto* item = findItem(bookId).value_or(nullptr);
  if (!item) {
    std::cout << "Book not found.\n";
    return false;
  }
  if (!item->isAvailable()) {
    std::cout << "Book already issued.\n";
    return false;
  }
  bool success = false;
  if (auto* book = dynamic_cast<lms::domain::Book*>(item)) {
    success = book->issueBook();
  } else {
    item->setAvailableCopies(item->getAvailableCopies() - 1);
    success = true;
  }
  if (success) {
    std::cout << "Book issued.\n";
  }
  return success;
}

bool Library::returnBook(int bookId) {
  auto* item = findItem(bookId).value_or(nullptr);
  if (!item) {
    std::cout << "Book not found.\n";
    return false;
  }
  if (item->isAvailable() &&
      item->getTotalCopies() == item->getAvailableCopies()) {
    std::cout << "Book was not issued.\n";
    return false;
  }
  bool success = false;
  if (auto* book = dynamic_cast<lms::domain::Book*>(item)) {
    success = book->returnBook();
  } else {
    item->setAvailableCopies(item->getAvailableCopies() + 1);
    success = true;
  }
  if (success) {
    std::cout << "Book returned.\n";
  }
  return success;
}

void Library::listBooks() const {
  for (const auto& item : items_) {
    if (!isBookLike(*item)) {
      continue;
    }
    std::cout << item->getId() << ": " << item->getTitle();
    if (auto* book = dynamic_cast<const lms::domain::Book*>(item.get())) {
      std::cout << " by " << book->getAuthor();
    } else {
      std::cout << " (" << item->typeName() << ")";
    }
    std::cout << (item->isAvailable() ? " [Available]" : " [Issued]") << "\n";
  }
}

void Library::listMembers() const {
  for (const auto& member : members_) {
    std::cout << member->getId() << ": " << member->getName() << "\n";
  }
}