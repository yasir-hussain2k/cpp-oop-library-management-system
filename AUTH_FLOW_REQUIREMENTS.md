# Authentication Flow — Requirements Breakdown

Step-by-step breakdown of the requested authentication and account-management
flow. Each item is an actionable acceptance criterion.

## 1. Startup options

- [ ] On program start the application shows a menu with at least:
  - `Login`
  - `Register`
  - `List books` (read-only catalogue browsing should remain available)
- [ ] No role is selectable at registration time.

## 2. Registration

- [ ] `Register` asks only for: full name, username, password.
- [ ] Every newly registered account is created with the role **`User`**
      (a pending account).
- [ ] A `User` account **cannot log in** until an Administrator assigns a
      permanent role.
- [ ] The registration screen tells the user their account is pending admin
      approval.
- [ ] Duplicate usernames are rejected.

## 3. Roles

- [ ] Supported permanent roles: **Student**, **Admin**, **Librarian**
      (existing `Faculty` role is kept and remains assignable).
- [ ] Permanent roles are granted only by an Admin.
- [ ] Role determines the menu the user sees and the operations they can
      perform (permission matrix).

## 4. Login

- [ ] Failed password / unknown username → "Invalid credentials".
- [ ] Suspended or deactivated account → "Account inactive".
- [ ] **Blocked** (banned) account → "Account banned".
- [ ] Pending `User` role → "Pending admin approval" (no session created).
- [ ] Successful login creates a session and presents the role-specific menu.

## 5. Admin account management

- [ ] Admin can list all accounts (id, name, username, role, status).
- [ ] Admin can **assign a permanent role** to a pending `User` account
      (Student / Librarian / Faculty).
- [ ] Admin can **delete** a user account.
- [ ] Admin can **temporarily ban** a user (blocked from login) and later
      **unban** that user (resetting violations).
- [ ] Admin can suspend / activate and reset passwords.
- [ ] Every action above is enforced through `AuthorizationGuard`
      (`ManageUsers`).

## 6. Repeated-violation banning

- [ ] An overdue book return that leaves an unpaid balance counts as **one
      violation** on the account.
- [ ] Paying the full balance resets the violation count.
- [ ] Reaching **3 violations** automatically blocks the account
      (`AccountStatus::Blocked`), so the user cannot log in.
- [ ] An admin can lift the ban and reset the violation counter.

## 7. Student self-service

- [ ] Student can see **all books** and their details.
- [ ] Student can **request to issue** a book (creates a pending issuance
      request).
- [ ] Student can see **their own** loans: Issuance Date and Valid Till
      (return-by) date.
- [ ] Student can see **their own** bill: charges, paid, due, and penalties
      incurred.
- [ ] Student can pay fines for their own account.
- [ ] A student can only ever see their **own** requests / loans / bills.

## 8. Librarian operations

- [ ] Librarian can see **all issuance requests** made by students.
- [ ] Librarian can **approve** a request when copies are available (creates
      the loan) and **reject** it otherwise (with a note).
- [ ] Librarian can manage the catalogue (add / remove books).
- [ ] Librarian can issue and return books.
- [ ] Late return automatically charges a **penalty** to the student.
- [ ] Librarian can manually **charge a penalty** for a late return.
- [ ] Librarian can see which books are **assigned to each student**.
- [ ] Librarian can see a **detailed bill** per student (charges, paid, due,
      penalties).

## 9. Persistence

- [ ] All data lives under `data/` in CSV format:
  - `data/members.csv`   — accounts incl. role, status, violations.
  - `data/books.csv`     — catalogue items.
  - `data/loans.csv`     — loan records.
  - `data/requests.csv`  — issuance requests.
  - `data/billing.csv`   — billing ledger (charges / penalties / payments).
- [ ] Writes are atomic (temp file + rename) and malformed rows are skipped.
- [ ] Runtime `data/` is gitignored.

## 10. Non-functional

- [ ] New code follows the existing layered pattern
      (UI → Services → Domain → Persistence).
- [ ] Authorization lives in services, not the UI.
- [ ] All options are reachable through the command-line menus.
- [ ] `make test` (Google Test) passes.