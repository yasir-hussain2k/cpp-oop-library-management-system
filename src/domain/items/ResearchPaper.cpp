#include "domain/items/ResearchPaper.hpp"

#include <utility>

namespace lms::domain {

ResearchPaper::ResearchPaper(int id, std::string title, std::string doi,
                             std::string journal, bool peerReviewed)
    : LibraryItem(id, std::move(title)),
      doi_(std::move(doi)),
      journal_(std::move(journal)),
      peerReviewed_(peerReviewed) {}

std::unique_ptr<LibraryItem> ResearchPaper::clone() const {
  return std::make_unique<ResearchPaper>(*this);
}

void ResearchPaper::displayDetails(std::ostream& os) const {
  os << "[ResearchPaper] id=" << getId() << " title=\"" << getTitle()
     << "\" doi=\"" << doi_ << "\" journal=\"" << journal_
     << "\" peerReviewed=" << (peerReviewed_ ? "yes" : "no")
     << " available=" << getAvailableCopies() << "/" << getTotalCopies();
}

double ResearchPaper::calculateFine(std::time_t /*now*/) const {
  // Research papers are reference-only; no monetary fine.  Returning 0.0
  // documents the policy and keeps arithmetic well-defined.
  return 0.0;
}

}  // namespace lms::domain