# Password Security and User Authentication System

A C-language academic mini-project demonstrating user registration, login,
password-strength checking, salted PBKDF2-HMAC-SHA-256 password hashing, and
basic activity logging.

## Requirements
- GCC compiler
- OpenSSL development library and headers

## Compile
```bash
make
```
Or:
```bash
gcc -Wall -Wextra -std=c11 main.c authentication.c password.c storage.c account.c activity.c -o password_security -lcrypto
```

## Run
```bash
./password_security
```

## Project files
- `main.c` — menu and program entry point
- `authentication.c` — registration and login
- `password.c` — password-strength check and PBKDF2 hashing
- `storage.c` — local account record storage
- `account.c` — password-change demonstration
- `activity.c` — activity log and input helper
- `security.h` — shared declarations and constants

## Demonstration
Use a neutral sample username such as `demo_user`. A strong sample password
must contain at least eight characters, including uppercase, lowercase,
number, and special character.

## Academic prototype note
This is an educational prototype, not a production authentication service.
Terminal password input is visible, and the password-change routine is
illustrative rather than a complete atomic record-replacement workflow.
A production system should use secure hidden input, robust storage,
rate limiting, recovery controls, and security review.

## Team
Add the finalized team details in the project report.

GitHub username: `Tarunathina-07`
Repository: `password-security-user-authentication-system`
