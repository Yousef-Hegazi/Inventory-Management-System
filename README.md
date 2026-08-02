## 📑 Table of Contents

- Introduction
- Developers
- Project Highlights
- Features
- Statistics
- Input Validation
- User Experience
- Data Persistence
- Security
- Algorithms & Programming Concepts
- Technologies Used
- Project Structure
- Getting Started
- Program Workflow
- Version History
- Future Improvements
- Acknowledgment
- Final Note

# 📦 Inventory Management System

A professional **Console-Based Inventory Management System** developed in **C++** to provide a complete solution for managing products, inventory, and sales operations.

The application combines **secure account management**, **automatic data persistence**, **advanced inventory analytics**, and a **modern console interface** to deliver a reliable and user-friendly experience. It was designed with a strong focus on clean code, modular programming, input validation, and real-world inventory management concepts.

Whether adding new products, tracking sales, monitoring stock levels, or generating detailed statistics, the system provides an efficient and organized workflow while ensuring that all data is automatically saved between sessions.

---

## 👨‍💻 Developers

- **Yousef Hegazi**
- **Esraa Khairt**
- **Ahmed El Attar**

> GitHub Profiles:
> - [Yousef]()
> - [Esraa]()
> - [Ahmed]()

---

## ✨ Project Highlights

- 🔐 Secure Login & Account Management
- 🔒 Password Encryption
- 💾 Automatic Save & Load
- 📊 Advanced Store Statistics
- 📈 Sales Tracking
- 🔍 Fast Product Search
- 📑 Product Sorting & Filtering
- 🎨 Colored Console Interface
- 🔊 Sound Effects
- ✅ Strong Input Validation
- 📂 File-Based Data Storage
- ♻️ Undo Delete Feature
- 📄 Statistics Export
- 🧩 Modular & Maintainable Code

---

# 🚀 Features

The system is designed to simplify inventory management by combining product management, sales tracking, statistics generation, secure authentication, and automatic file handling into one integrated console application.

### Product Management

- Add new products to the inventory.
- Display all products in a formatted table.
- Search products by ID or Name.
- Update existing product information.
- Delete products with confirmation.
- Restore the last deleted product using **Undo Delete**.
- Prevent duplicate product IDs.
- Prevent duplicate product names.

### Inventory Operations

- Sell products while automatically updating stock.
- Restock existing products.
- Track sold quantities for each product.
- Calculate total sales value.
- Automatically detect product status:
  - Available
  - Low Stock
  - Out of Stock

### Account System

- Create a new account.
- Secure login system.
- Delete account.
- Encrypted password storage.
- Automatic account loading when the program starts.

### Data Persistence

- Automatically save products after every important operation.
- Automatically load saved products when the application starts.
- Export detailed statistics to a separate file.

## 🔍 Search, Sorting & Filtering

The system provides multiple ways to quickly locate and organize products, making inventory management faster and more efficient.

### Search

Products can be searched using:

- Product ID
- Product Name (Case-Insensitive)

This allows users to find products accurately regardless of letter capitalization.

### Sorting

Products can be sorted by:

- Price (Low → High)
- Price (High → Low)
- Quantity
- Name (Alphabetically)

Sorting helps users organize inventory based on different business needs.

### Filtering

The filtering module allows users to display only products matching specific conditions:

- Available Products
- Low Stock Products
- Out of Stock Products
- Products Above a Specific Price

This makes monitoring inventory much easier, especially for stores with a large number of products.

---

# 📊 Statistics & Analytics

The application automatically analyzes inventory data and generates detailed statistics to help monitor product performance and stock status.

### General Statistics

- Total Number of Products
- Total Quantity in Stock
- Total Inventory Value
- Average Product Price
- Average Stock Quantity

### Product Analysis

- Most Expensive Product
- Cheapest Product
- Highest Inventory Value Product
- Lowest Inventory Value Product

### Sales Analysis

- Most Sold Product
- Least Sold Product
- Total Sold Units
- Total Sales Value
- Unsold Products

### Top Lists

- Top 5 Most Expensive Products
- Top 5 Lowest Stock Products

### Export Statistics

The generated statistics can also be exported automatically to a dedicated file:

```text
statistics.txt
```

This allows users to keep reports even after closing the application.

---

# 🛡️ Input Validation

One of the main goals of this project was to make the application robust against invalid user input.

The system validates nearly every input entered by the user to prevent crashes and incorrect data.

### Product Validation

- Duplicate Product ID prevention
- Duplicate Product Name prevention
- Empty Product Name detection
- Names containing only spaces are rejected
- Invalid characters in product names are rejected
- Product price must be greater than zero
- Quantity cannot be negative

### Sales Validation

- Selling quantity must be greater than zero
- Selling quantity cannot exceed available stock
- Restock quantity must be greater than zero

### User Validation

- Username validation
- Password validation
- Password encryption before storage

### System Validation

- Integer input validation
- Floating-point input validation
- Invalid menu choice handling
- Invalid confirmation input (Y/N)

Instead of terminating or returning to the main menu after invalid input, the system continuously prompts the user until a valid value is entered, providing a smoother and more user-friendly experience.

---

# 🎨 User Experience

The application was designed to provide a clean, interactive, and user-friendly console experience instead of a traditional text-based interface.

### Console Interface

The system includes a modern console layout with:

- Organized menus
- Formatted tables
- Section headers
- Clear separators
- Consistent spacing and alignment
- Colored text for different message types

### Color System

Console colors are used to improve readability and user interaction.

Different colors are displayed for:

- Success messages
- Error messages
- Warning messages
- Menu titles
- Section headers
- Important information

This makes navigation easier and allows users to quickly recognize different types of feedback.

### Sound Effects

The application provides simple sound feedback for important events, including:

- Successful operations
- Invalid input
- Menu navigation
- Login process
- Program exit

These sound effects make the application more interactive and improve the overall user experience.

---

# 💾 Data Persistence

The system uses text files to permanently store application data.

### Stored Files

| File             | Purpose                              |
|------------------|--------------------------------------|
| `account.txt`    | Stores account credentials securely. |
| `products.txt`   | Stores all inventory data.           |
| `statistics.txt` | Stores exported store statistics.    |

### Automatic Saving

The application automatically saves data after important operations such as:

- Adding products
- Updating products
- Selling products
- Restocking products
- Deleting products
- Sorting products

This ensures that no important information is lost if the program is closed unexpectedly.

### Automatic Loading

When the program starts, it automatically loads:

- User account information
- Inventory data

This allows users to continue working without manually restoring data.

---

# 🔐 Security

Although the project is designed for educational purposes, it includes several security features.

### Account Authentication

The system supports:

- Account creation
- Secure login
- Account deletion

Only authenticated users can access the inventory management system.

### Password Encryption

Passwords are not stored as plain text.

Before saving, each password is encrypted using a simple XOR-based encryption technique, then decrypted automatically during login verification.

Although this encryption is intentionally simple for learning purposes, it demonstrates the basic concept of protecting sensitive information before storing it.

---

# 🧠 Algorithms & Programming Concepts

The project was developed using fundamental Data Structures and Programming concepts taught during the training program.

### Programming Concepts

- Functions
- Structures (`struct`)
- Arrays
- Modular Programming
- File Handling
- Input Validation
- Exception Handling
- Console Formatting

### Algorithms

The project implements several fundamental algorithms, including:

- Linear Search
- Bubble Sort
- Sequential Data Processing

These algorithms were selected to keep the implementation simple, readable, and suitable for educational purposes.

---

# 🛠️ Technologies Used

### Programming Language

- C++

### Development Environment

- Visual Studio
- Code::Blocks

### Libraries

- iostream
- string
- fstream
- iomanip
- cctype
- windows.h *(for colors and sound effects on Windows)*

### Programming Style

- Structured Programming
- Modular Design
- File-Based Data Management

---

# 📂 Project Structure

The project is organized into a small number of files to keep it simple, readable, and easy to maintain.

```text
Inventory Management System
│
├── main.cpp          # Main source code
├── account.txt       # Stores encrypted account credentials
├── products.txt      # Stores inventory data
├── statistics.txt    # Stores exported statistics
└── README.md         # Project documentation
```

### File Description

| File | Description |
|------|-------------|
| **main.cpp** | Contains the complete implementation of the inventory management system, including account management, product operations, statistics, file handling, validation, and user interface. |
| **account.txt** | Stores the username and encrypted password used for authentication. |
| **products.txt** | Stores all product information, allowing the application to restore inventory automatically after restarting. |
| **statistics.txt** | Stores exported inventory statistics and reports generated by the application. |
| **README.md** | Provides project documentation, features, installation instructions, and usage information. |

---

# ▶️ Getting Started

Follow these steps to run the project on your local machine.

### Requirements

- C++ Compiler
- Visual Studio or Code::Blocks
- Windows Operating System (recommended for colors and sound effects)

### Installation

1. Clone the repository.

```bash
git clone <Repository Link>
```

2. Open the project in your preferred IDE.

3. Build the project.

4. Run the executable.

5. Create a new account or log in using an existing account.

6. Start managing your inventory.

---

# 🔄 Program Workflow

The application follows a simple workflow:

```text
Start Program
      │
      ▼
Load Account
      │
      ▼
Account Exists?
      │
 ┌────┴────┐
 │         │
No        Yes
 │         │
 ▼         ▼
Create   Login
Account
 │
 └─────────────┐
               ▼
      Load Products
               │
               ▼
        Main Menu
               │
               ▼
 Perform Inventory Operations
               │
               ▼
 Auto Save + Export Statistics
               │
               ▼
      Exit Application
```

This workflow ensures that user data and inventory information are preserved automatically throughout the application's lifecycle.

---

## 🚀 Version History

### v1.0
- Basic product management.
- Add, update, delete, search, and display products.

### v1.1
- Added sorting and filtering.
- Improved input validation.
- Improved console interface.

### v1.2
- Added login and account management.
- Password encryption.
- Automatic save & load.

### v1.3
- Added statistics dashboard.
- Export statistics to file.
- Inventory analytics.

### v1.4 (Current)
- Colored console interface.
- Sound effects.
- Undo delete.
- Duplicate name prevention.
- Case-insensitive search.
- Improved UI and user experience.

  ---

## 🚀 Future Improvements

Although the current version provides a complete inventory management solution, several enhancements could be added in future releases.

Possible improvements include:

- Database integration (MySQL or SQLite)
- Graphical User Interface (GUI)
- Barcode support
- Product categories
- Supplier management
- Sales invoices
- Purchase history
- Monthly and yearly reports
- Data visualization using charts
- Multi-user authentication
- User roles (Admin / Employee)
- Cloud synchronization
- Backup and restore system
- CSV and Excel export
- Email notifications for low-stock products
- Product images
- Search filters with multiple conditions
- Performance optimization using dynamic data structures

---

# ❤️ Acknowledgment

This project was developed as part of the Mansoura Robotics C++ Training Program.

We would like to sincerely thank the Mansoura Robotics team for providing an outstanding learning environment, continuous support, and practical challenges that helped us improve our programming and problem-solving skills.

Special thanks to every mentor and teammate who contributed to making this journey enjoyable and inspiring.

---

## ⭐ Final Note

This project was built to practice core C++ programming concepts while focusing on writing clean, modular, and user-friendly code.

Although it is a console application, it demonstrates how fundamental programming concepts can be combined to build a complete inventory management system with a professional user experience.

---

# 📜 License

This project was developed for educational purposes as part of the **Mansoura Robotics** training program.

---

# ⭐ If you like this project...

If you find this project useful or inspiring, consider giving it a ⭐ on GitHub!

Your support is greatly appreciated.
- Maintain inventory data between program sessions.

---
