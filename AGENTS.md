# AGENTS.md

## Build & Test Commands

```bash
make all                # Build bin/LMS.exe
make run                # Build and launch console UI
make test               # Build and run all Google Test suites
make memory_leak_check  # Run ASan tests → memory_leak_report.txt
make coverage           # Build and run coverage-instrumented tests
make clean              # Remove build/ and bin/
```

All targets require MSYS2 Clang64 on PATH (`C:\msys64\clang64\bin`).
Override install path: `make MINGW_PREFIX=C:/msys64/clang64 all`

There is no linter, formatter, or typecheck step. Compiler warnings (`-Wall -Wextra`) are the only static check. Treat any new warnings as errors.

## Architecture

Layered console app: **UI → Services → Domain → Persistence**.

- `src/main.cpp` wires everything together (repos, services, guard, menu).
- **Domain**: `LibraryItem` (abstract, cloned via `clone()`) → `Book`, `Magazine`, `ResearchPaper`. `Member` (abstract) → `Student`, `Faculty`, `Librarian`, `Admin`.
- **Services**: `AuthService`, `CatalogService`, `CirculationService`, `FineService`, `UserService`.
- **Security**: `PasswordHasher` (salted SHA), `AuthorizationGuard`, `RolePermissions` matrix, `SessionContext`.
- **Persistence**: `BookRepository`, `MemberRepository`, `LoanRepository`, `RequestRepository`, `BillingRepository` backed by CSV files in `data/`. All implement repository interfaces (`IRepository`, `IMemberRepository`, `ILoanRepository`, `IRequestRepository`, `IBillingRepository`) that tests replace with in-memory fakes.
- **UI**: `MenuManager` renders role-aware menus.

## Key Constraints

- **Authorization in services, not UI.** Every protected operation must go through `AuthorizationGuard` at the service layer.
- `LibraryItem` is polymorphic via `std::unique_ptr<LibraryItem>`. Always use `clone()` to copy items.
- New source files in `src/` and `test/` are auto-discovered by the Makefile's wildcard globs (up to 2 subdirectory levels deep). No manual registration needed.
- `data/`, `bin/`, `build/`, and `memory_leak_report.txt` are gitignored. Don't commit runtime data.

## Testing

- Framework: Google Test + Google Mock.
- Test files live in `test/` (flat structure, one file per feature).
- Service tests use in-memory repository fakes; they do not touch the filesystem.
- The Makefile links `gtest_main` so tests don't need their own `main()`.
- Run a single test binary: `bin/tests.exe --gtest_filter=SuiteName.TestName`. Build with `make test` first.
- `memory_leak_check` writes output to `memory_leak_report.txt` (gitignored).

## Domain Quick Reference

- Students: max 3 items, 14-day loan.
- Faculty: max 10 items, 30-day loan.
- Librarian/Admin: catalogue and user management, no borrowing.
- `User`: pending role created at registration; no permissions; cannot log in until an Admin assigns Student/Faculty/Librarian via `UserService::assignRole`.
- Default dev admin is seeded when no members exist: `admin` / `admin123`.
- `SessionContext` **owns** the authenticated member via `shared_ptr` (the login path hands it a fresh clone). Do not rely on weak_ptr retention.

## Working in This Repo

- Branches follow `feature/*` naming.
- Keep headers in `include/` mirroring the `src/` directory layout.
- Some legacy top-level headers (`include/Book.hpp`, `include/Member.hpp`, etc.) coexist with the canonical `include/domain/` paths. Prefer the `domain/` path for new code.
- No CI pipeline exists. Verify locally with `make clean && make test`.
