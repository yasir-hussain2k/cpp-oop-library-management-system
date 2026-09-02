#ifndef LMS_DOMAIN_MAGAZINE_HPP
#define LMS_DOMAIN_MAGAZINE_HPP

#include "domain/items/LibraryItem.hpp"

#include <memory>
#include <ostream>
#include <string>

namespace lms::domain {

/**
 * A periodical / magazine.  Tracks issue number, publication month, and the
 * responsible editor.  Has a different overdue-fine rate than books.
 */
class Magazine : public LibraryItem {
 public:
  Magazine(int id, std::string title, std::string editor, int issueNumber,
           int publicationMonth, int publicationYear);

  std::unique_ptr<LibraryItem> clone() const override;
  void displayDetails(std::ostream& os) const override;
  double calculateFine(std::time_t /*now*/) const override;
  std::string typeName() const override { return "Magazine"; }

  const std::string& getEditor() const noexcept { return editor_; }
  int getIssueNumber() const noexcept { return issueNumber_; }
  int getPublicationMonth() const noexcept { return publicationMonth_; }
  int getPublicationYear() const noexcept { return publicationYear_; }

 private:
  std::string editor_;
  int issueNumber_;
  int publicationMonth_;
  int publicationYear_;
};

}  // namespace lms::domain

#endif  // LMS_DOMAIN_MAGAZINE_HPP