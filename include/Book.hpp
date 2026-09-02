#ifndef LMS_BOOK_HPP_COMPAT
#define LMS_BOOK_HPP_COMPAT

// Compatibility shim.  `Book` now lives in the domain layer and inherits
// from `LibraryItem`.  Existing code (and tests) that includes <Book.hpp>
// transparently gets the new polymorphic Book.
#include "domain/items/Book.hpp"

#endif  // LMS_BOOK_HPP_COMPAT