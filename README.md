# Library Management System

A C++17 console-based Library Management System demonstrating modern OOP,
RAII, role-based access control (RBAC), CSV persistence, and testable service
boundaries.

## Features

- Polymorphic catalogue with `Book`, `Magazine`, and `ResearchPaper` items.
- Inventory tracking through total and available copy counts.
- Student, Faculty, Librarian, and Admin accounts with account metadata,
  salted password hashes, status, and timestamps.
- Login, logout, registration, password reset/change, and account activation.
- Central permission matrix enforced by `AuthorizationGuard`.
- Search by title/author, genre and availability filtering, item add/remove.
- Checkout, return, active-loan tracking, overdue fines, and reservations.
- CSV-backed books, members, and loan records in a local `data/` directory.
- Defensive console input, role-aware menus, Google Test/Mock tests, and
  AddressSanitizer build support.

## Architecture

```
Console UI (MenuManager / InputValidator)
                |
Services (Auth, Catalog, Circulation, Fine, User)
                |
Domain (LibraryItem / Member hierarchies / LoanRecord)
                |
Persistence (CSV repositories and repository interfaces)
```

```
include/
  domain/        # Items, users, accounts, and loans
  exceptions/    # Domain exception hierarchy
  persistence/   # CSV repositories and abstractions
  security/      # Password hashing, permissions, authorization
  services/      # Application use cases
  ui/            # Role-aware console menu
  utils/         # Safe console input helpers
src/              # Implementations mirroring include/
test/             # Google Test/Mock suites and in-memory fakes
data/             # Runtime CSV data (ignored by Git)
```

## Domain model

`LibraryItem` is an abstract base class owned with
`std::unique_ptr<LibraryItem>`. Its concrete item types implement cloning,
detail display, type identity, and per-day fine calculation.

`Member` is an abstract base for Student, Faculty, Librarian, and Admin.
Students can borrow up to 3 items for 14 days; Faculty can borrow up to 10
items for 30 days. Staff roles are used for catalogue and user management.

## Authentication and permissions

`AuthService` uses `PasswordHasher` and stores the active user in
`SessionContext`. Protected operations use `AuthorizationGuard`, which checks
the `RolePermissions` matrix before performing the requested action.

When no member records exist, the application creates a local development
administrator account:

```
username: admin
password: admin123
```

Change this password after first use.

## Persistence and console behaviour

The program creates `data/` automatically and stores:

- `data/books.csv`
- `data/members.csv`
- `data/loans.csv`

`MenuManager` displays options according to the active role. Input utilities
recover from malformed numeric input and reject required empty values. Runtime
data is ignored by Git to keep local accounts and loans private.

## Prerequisites

The project targets Windows with MSYS2 Clang64:

- `clang++` with C++17 support
- GNU Make / `mingw32-make`
- Google Test and Google Mock

From an MSYS2 terminal:

```bash
pacman -Syu
pacman -Su
pacman -S --needed base-devel clang64/mingw-w64-clang-x86_64-toolchain
pacman -S mingw-w64-clang-x86_64-gtest
```

Ensure `C:\msys64\clang64\bin` is on `PATH`. Override the installation path
if required:

```bash
make MINGW_PREFIX=C:/msys64/clang64 all
```

## Build and test

```bash
make all                 # Build bin/LMS.exe
make run                 # Build and start the console UI
make test                # Build and run all discovered Google Test suites
make memory_leak_check   # Run the AddressSanitizer test executable
make coverage            # Build and run coverage-instrumented tests
make clean               # Remove generated artefacts
```

The Makefile includes the nested `src/` and `test/` trees, so new domain,
service, and test files are built automatically.

## Testing

Tests cover item polymorphism and inventory, member policies, authentication,
password hashing, authorization, catalogue queries, circulation and fines,
CSV serialization, and input validation. `IMemberRepository` and
`ILoanRepository` allow these service tests to use in-memory fakes rather
than writing CSV files.

## Development notes

- `data/`, `bin/`, `build/`, executables, temporary files, and local
  AI/editor artefacts are ignored by Git.
- Keep authorization checks in the service layer, not only the UI.
- See `REMAINING_IMPLEMENTATION.md` for the detailed implementation roadmap.
