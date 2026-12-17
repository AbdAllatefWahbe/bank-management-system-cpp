# Bank Management System (C++)

A console-based bank management system written in C++ using object-oriented programming. It manages clients, users, transactions and currency exchange, with data stored in plain text files.

## Features

**Client management**
- List, add, find, update and delete clients

**Transactions**
- Deposit and withdraw
- Transfer between accounts, with a transfer log
- Show total balances

**User management**
- List, add, find, update and delete users
- Per-user permissions
- Login register that records each successful login

**Currency exchange**
- List and find currencies
- Update exchange rates
- Currency calculator

**Security**
- Login screen that locks after 3 failed attempts
- Passwords are stored obfuscated with a simple character-shift (Caesar) cipher

## OOP Concepts Used

- **Encapsulation:** each entity (client, user, currency, date) has its own class
- **Inheritance:** `clsClient` and `clsUser` build on `clsPerson`, and screen classes build on `clsScreen`
- **Static members:** shared helpers for input validation, strings, dates and utilities

## Project Structure

| File(s) | Description |
|---|---|
| `Project_Cors11.cpp` | Entry point |
| `clsPerson.h`, `clsClient.h`, `clsUser.h`, `clsCurrensy.h` | Business classes |
| `cls*Screen.h`, `clsLoginRegister.h` | User interface screens |
| `clsInputValidate.h`, `ClsString.h`, `clsDate.h`, `clsUtil.h` | Helper libraries |
| `Global.h` | The currently logged-in user |
| `Clients.txt`, `Users.txt`, `Currencies.txt` | Data files |
| `Register.txt`, `TransferLog.txt` | Login and transfer logs (created at runtime) |

## Requirements

- Windows (the program uses `system("cls")` and `system("pause>0")`)
- Visual Studio 2022 or later with the **Desktop development with C++** workload (toolset v143)

## Getting Started

1. Clone the repository:
   ```bash
   git clone https://github.com/AbdAllatefWahbe/bank-management-system-cpp.git
   ```
2. Open `Project_Cors11.sln` in Visual Studio.
3. If asked to retarget the project, accept.
4. Press `Ctrl + F5` to build and run.

The data files must be in the program's working directory. Running from Visual Studio handles this by default.

## Demo Login

| Username | Password | Access |
|---|---|---|
| `User3` | `1234` | Full access |

## Permissions

Permissions are stored as a sum of flags. `-1` grants full access.

| Permission | Value |
|---|---|
| List clients | 1 |
| Add client | 2 |
| Delete client | 4 |
| Update client | 8 |
| Find client | 16 |
| Transactions | 32 |
| Manage users | 64 |
| Login register | 128 |

The currency exchange menu is available to all users.

## Note

This is a learning project. The password cipher and text-file storage are not suitable for real banking data.