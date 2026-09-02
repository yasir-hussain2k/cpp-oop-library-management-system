#include "domain/items/Magazine.hpp"

#include <utility>

namespace lms::domain {

Magazine::Magazine(int id, std::string title, std::string editor,
                   int issueNumber, int publicationMonth, int publicationYear)
    : LibraryItem(id, std::move(title)),
      editor_(std::move(editor)),
      issueNumber_(issueNumber),
      publicationMonth_(publicationMonth),
      publicationYear_(publicationYear) {}

std::unique_ptr<LibraryItem> Magazine::clone() const {
  return std::make_unique<Magazine>(*this);
}

void Magazine::displayDetails(std::ostream& os) const {
  os << "[Magazine] id=" << getId() << " title=\"" << getTitle()
     << "\" editor=\"" << editor_ << "\" issue=" << issueNumber_
     << " published=" << publicationYear_ << "-" << publicationMonth_
     << " available=" << getAvailableCopies() << "/" << getTotalCopies();
}

double Magazine::calculateFine(std::time_t /*now*/) const {
  // Magazines have a smaller per-day penalty than books.
  return 0.25;
}

}  // namespace lms::domain