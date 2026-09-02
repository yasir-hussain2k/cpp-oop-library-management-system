# Authentication Flow — Implementation Plan

Maps the requirements in `AUTH_FLOW_REQUIREMENTS.md` to concrete code
changes, following the existing layered architecture
(UI → Services → Domain → Persistence).

## Phase 1 — Domain layer

| File | Change |
|------|--------|
| `include/domain/users/User.hpp` (+ `src/domain/users/User.cpp`) | New pending role `User` (borrow limit 0, loan duration 0, role string `"User"`). |
| `include/domain/users/Account.hpp` | Add `int violationCount{0}` for repeated-violation banning. |
| `include/domain/requests/IssueRequest.hpp` | New header-only struct: `requestId, memberId, itemId, requestDate, decidedDate, status (Pending/Approved/Rejected), note`. |
| `include/domain/billing/BillingRecord.hpp` | New header-only struct: `recordId, memberId, loanId, type (Charge/Penalty/Payment), description, amount, date`. |

## Phase 2 — Security layer

| File | Change |
|------|--------|
| `include/security/Permission.hpp` | Add `RequestItem`, `ViewOwnBills`, `ApproveRequests`, `ViewBills`. |
| `src/security/Permission.cpp` | `toString` cases for the new permissions. |
| `src/security/RolePermissions.cpp` | Add `User` (no permissions), give Student/Faculty `RequestItem` + `ViewOwnBills`, Librarian `ApproveRequests` + `ViewBills`. |

## Phase 3 — Persistence layer

| File | Change |
|------|--------|
| `include/persistence/IRequestRepository.hpp` | New interface: `loadAll / saveAll / add` for `IssueRequest`. |
| `include/persistence/RequestRepository.hpp` (+ `src/...`) | CSV-backed repo (reuses `FileRepository<T>`), file `data/requests.csv`. |
| `include/persistence/IBillingRepository.hpp` | New interface for `BillingRecord`. |
| `include/persistence/BillingRepository.hpp` (+ `src/...`) | CSV-backed repo, file `data/billing.csv`. |
| `src/persistence/MemberRepository.cpp` | Persist `violationCount` (new CSV column) and support the `User` role on load. |

## Phase 4 — Service layer

### `AuthService`
- `bool login(...)` → `LoginResult login(...)` returning
  `InvalidCredentials / AccountInactive / AccountBlocked / PendingApproval / Success`.
- `registerUser(...)` → registers as role `User`, auto-assigns the next id,
  returns the new id.
- New `createUserAs(role, ...)` for Admin-driven role-specific creation
  (keeps the old path).

### `UserService`
- `assignRole(userId, role)` — rebuilds the member as a concrete role
  (Student / Faculty / Librarian) preserving account metadata.
- `deleteUser(userId)`.
- `ban(userId)` / `unban(userId)` — set `Blocked`+inactive / `Active`+active,
  unban resets violations. `suspend`/`activate` retained.
- Change repository dependency to `IMemberRepository&` to allow in-memory
  fakes in tests.

### `FineService`
- New dependency `persistence::IBillingRepository&`.
- `applyPenalty(userId, amount, description)` — writes a `Penalty` billing
  record, bumps `violationCount` if the balance stays unpaid, auto-blocks the
  account at 3 violations, persists the member list.
- `payFine(...)` — writes a `Payment` billing record, resets violations once
  the balance reaches zero, persists the member list.
- New `Statement` (charges / paid / penalties / due) +
  `statementFor(userId)`, `allStatements()`.

### `CirculationService`
- New dependency `persistence::IRequestRepository&`.
- `requestIssue(userId, itemId, now)` — creates a pending `IssueRequest`
  (guard `RequestItem`).
- `pendingRequests()`, `requestsFor(userId)`.
- `approveRequest(requestId, now)` — checks availability, performs the
  checkout, marks request `Approved` (guard `ApproveRequests`).
- `rejectRequest(requestId, note)` — marks the request `Rejected`.
- `returnItem(...)` — late return charges a penalty with a description.

## Phase 5 — UI + wiring

| File | Change |
|------|--------|
| `src/ui/MenuManager.{hpp,cpp}` | Role-aware menus: pre-login (List/Search/Login/Register), Student menu, Librarian/Admin menus. New flows for register, login result, requests, loans, bills, penalties, user management. |
| `src/main.cpp` | Wire `RequestRepository` + `BillingRepository`; pass to services. |

## Phase 6 — Tests

- In-memory fakes: `InMemoryRequestRepository`, `InMemoryBillingRepository`.
- Fix stale `MemberTest` (abstract `Member` instantiation) and
  `CirculationServiceTest` (session role / new service signatures).
- Rework `AuthServiceTest` to the new `registerUser` / `LoginResult` flow.
- New suites: `UserServiceTest` (assign/delete/ban/violations),
  `FineServiceTest` (statement, penalty, payment), `CirculationServiceTest`
  additions (request → approve → loan).

## Phase 7 — Docs

- `AUTH_FLOW_REQUIREMENTS.md` (this companion doc), README update.
- `AGENTS.md` note about the pending `User` role and new repositories.

## Verification

```bash
make clean && make test      # all suites green
make all                     # bin/LMS.exe builds
```