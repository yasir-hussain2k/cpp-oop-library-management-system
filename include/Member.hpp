#ifndef LMS_MEMBER_HPP_COMPAT
#define LMS_MEMBER_HPP_COMPAT

// Compatibility shim.  `Member` now lives in the domain layer.  Existing
// code (and tests) that includes <Member.hpp> transparently gets the new
// polymorphic Member hierarchy.
#include "domain/users/Member.hpp"

#endif  // LMS_MEMBER_HPP_COMPAT