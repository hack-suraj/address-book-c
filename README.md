# 📇 Address Book Management System in C

A command-line Address Book application built in C using structures, file handling, and modular programming. Contacts are saved to a file, so they persist between runs.

## ✨ Features

- Create contacts with input validation (name, phone, email)
- Search contacts by name, phone number, or email
- Edit existing contacts
- Delete contacts
- List all contacts in a table
- Save contacts to a file and load them on startup

## 🛠️ Concepts Used

- Structures (`struct`)
- File handling (`fopen`, `fprintf`, `fgets`)
- String functions (`strtok`, `strcpy`, `strcmp`)
- Modular programming (separate `.c` and `.h` files)
- Input validation

## 📁 Project Structure

| File | Description |
|------|-------------|
| `main.c` | Menu and program flow |
| `contact.c` | Contact operations (create, search, edit, delete, list, save) |
| `contact.h` | Structures and function declarations |
| `contacts.txt` | Stored contact data |
| `Doc.txt` | Function-wise flow of the program |

## ▶️ How to Run

```bash
gcc main.c contact.c -o addressbook
./addressbook
```

## 📋 Menu

```
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Exit
```

## 👤 Author

**Suraj** ([hack-suraj](https://github.com/hack-suraj))
