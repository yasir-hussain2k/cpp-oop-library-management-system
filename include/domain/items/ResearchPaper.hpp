#ifndef LMS_DOMAIN_RESEARCH_PAPER_HPP
#define LMS_DOMAIN_RESEARCH_PAPER_HPP

#include "domain/items/LibraryItem.hpp"

#include <memory>
#include <ostream>
#include <string>

namespace lms::domain {

/**
 * A research paper / journal article.  Tracked via DOI, the journal it
 * appeared in, and a peer-review flag.
 */
class ResearchPaper : public LibraryItem {
 public:
  ResearchPaper(int id, std::string title, std::string doi,
                std::string journal, bool peerReviewed);

  std::unique_ptr<LibraryItem> clone() const override;
  void displayDetails(std::ostream& os) const override;
  double calculateFine(std::time_t /*now*/) const override;
  std::string typeName() const override { return "ResearchPaper"; }

  const std::string& getDoi() const noexcept { return doi_; }
  const std::string& getJournal() const noexcept { return journal_; }
  bool isPeerReviewed() const noexcept { return peerReviewed_; }

 private:
  std::string doi_;
  std::string journal_;
  bool peerReviewed_;
};

}  // namespace lms::domain

#endif  // LMS_DOMAIN_RESEARCH_PAPER_HPP