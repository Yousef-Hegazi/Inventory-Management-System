#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <cstdio>
#include <cctype>

#ifdef _WIN32
    #include <windows.h>
    void playusername() { Beep(750, 100); }
    void playpassword() { Beep(500, 100); }
    void playsuccessSound() { Beep(700,80); Sleep(20); Beep(900,120); }
    void playErrorSound() { Beep(700, 50); Sleep(20); Beep(550, 90); }
    void playStartSound() { Beep(523, 80); Sleep(20); Beep(659, 80); Sleep(20); Beep(784, 80); Sleep(20); Beep(988, 180); }
    void playMenuSound() { Beep(523, 80); Sleep(20); Beep(659, 80); Sleep(20); Beep(784, 80); Sleep(20); Beep(1047, 180); }
    void playExitSound() { Beep(784, 90); Sleep(20); Beep(659, 90); Sleep(20); Beep(523, 170); }
    void setColor(int color) { SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color); }
    void resetColor() { SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7); }
    #else
    void playusername() { std::cout << "\a" << std::flush; }
    void playpassword() { std::cout << "\a" << std::flush; }
    void playsuccessSound() { std::cout << "\a\a\a" << std::flush; }
    void playErrorSound() { std::cout << "\a\a\a" << std::flush; }
    void playStartSound() { std::cout << "\a\a" << std::flush; }
    void playMenuSound() { std::cout << "\a\a" << std::flush; }
    void playExitSound() { std::cout << "\a\a" << std::flush; }

#endif

using namespace std;

struct Product
{
    int id;
    string name;
    double price;
    int quantity;
    int soldquantity;
    int totalSold;
};

const int MAX_PRODUCTS = 100;
Product inventory[MAX_PRODUCTS];
int productCount = 0;
string savedUsername;
string savedPassword;

void printsucces(string msg)
{
    setColor(10);
    cout << msg << endl;
    playsuccessSound();
    resetColor();
}

void printerror(string msg)
{
    setColor(4);
    cout << msg << endl;
    playErrorSound();
    resetColor();
}

string encryptPassword(string password)
{
    for (int i = 0; i < password.length(); i++)
    {
        password[i] = password[i] ^ 25;
    }

    return password;
}

void saveAccount(string username, string password)
{
    ofstream file("account.txt");

    if (!file)
    {
        printerror("[!] Error saving account.\n");
        return;
    }

    file << username << endl;
    file << encryptPassword(password) << endl;

    file.close();
}

void loadAccount()
{
    ifstream file("account.txt");

    if (!file)
    {
        savedUsername = "";
        savedPassword = "";
        return;
    }

    getline(file, savedUsername);
    getline(file, savedPassword);

    savedPassword = encryptPassword(savedPassword);

    file.close();
}

bool accountExists()
{
    return savedUsername != "" && savedPassword != "";
}

bool validUsername(string username)
{
    bool hasLetter = false;

    for (int i = 0; i < username.length(); i++)
    {
        if (isalpha(username[i]))
        {
            hasLetter = true;
        }
    }

    if (!hasLetter)
    {
        return false;
    }

    return true;
}

bool validPassword(string password)
{
    if (password.length() < 5)
    {
        return false;
    }

    bool hasCharacter = false;

    for (int i = 0; i < password.length(); i++)
    {
        if (password[i] == ' ')
        {
            return false;
        }

        if (isalnum(password[i]))
        {
            hasCharacter = true;
        }
    }

    return hasCharacter;
}

void createAccount()
{
    string username;
    string password;

    setColor(9);
    cout << "========================================================================\n";
    cout << "                          Create New Account\n";
    cout << "========================================================================\n";
    resetColor();

    playStartSound();

    while (true)
    {
        cout << "Enter Username: ";
        getline(cin, username);
        playusername();

        if (validUsername(username))
        {
            break;
        }

        printerror("\n[ERROR] Invalid username.\n");
    }

    while (true)
    {
        cout << "Enter Password: ";
        getline(cin, password);
        playpassword();

        if (validPassword(password))
        {
            break;
        }

        printerror("\n[ERROR] Invalid password.\n");
    }

    saveAccount(username, password);

    savedUsername = username;
    savedPassword = password;

    printsucces("\n[SUCCESS] Account created successfully.\n");

    cout << "________________________________________________________________________\n\n";

}

void deleteAccount()
{
    remove("account.txt");
    remove("products.txt");
    remove("statistics.txt");

    savedUsername = "";
    savedPassword = "";
    productCount = 0;

    printsucces("\n[SUCCESS] Account deleted successfully.\n\n");
    cout << "All products have been deleted.\n";
    cout << "Please restart the program to create a new account.\n";
    cout << "________________________________________________________________________\n\n";

}

double getNumber()
{
    string input;
    double number;

    while (true)
    {
        cin >> input;

        try
        {
            size_t pos;

            number = stod(input, &pos);

            if (pos == input.length())
            {
                return number;
            }
        }
        catch (...)
        {
        }

        printerror("[!ERROR] Invalid input. Please enter a valid number.\n");
        cout << "Enter again: ";
    }
}

int getInteger()
{
    string input;
    int number;

    while (true)
    {
        cin >> input;

        try
        {
            size_t pos;

            number = stoi(input, &pos);

            if (pos == input.length())
            {
                return number;
            }
        }
        catch (...)
        {
        }

        printerror("[!ERROR] Invalid input. Please enter an integer.\n");
        cout << "Enter again: ";
    }
}

int getChoice()
{
    string input;
    int choice;

    while (true)
    {
        cin >> input;

        try
        {
            size_t pos;

            choice = stoi(input, &pos);

            if (pos == input.length())
            {
                return choice;
            }
        }
        catch (...)
        {
        }

        printerror("[!ERROR] Invalid choice. Please enter a number.\n");
        cout << "Enter again: ";
    }
}

string getProductName()
{
    string name;

    while (true)
    {
        cout << "Enter Product Name: ";

        getline(cin, name);

        if (name.empty())
        {
            printerror("[!] Product name cannot be empty.\n");
            continue;
        }

        bool onlySpaces = true;

        for (int i = 0; i < name.length(); i++)
        {
            if (name[i] != ' ')
            {
                onlySpaces = false;
                break;
            }
        }

        if (onlySpaces)
        {
            printerror("[!] Product name cannot be empty.\n");
            continue;
        }

        bool valid = true;

        for (int i = 0; i < name.length(); i++)
        {
            if (!((name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z') || name[i] == ' '))
            {
                valid = false;
                break;
            }
        }

        if (valid)
        {
            return name;
        }

        printerror("[!] Product name must contain letters only.\n");
    }
}

bool login()
{
    string username;
    string password;

    for (int attempts = 1; attempts <= 3; attempts++)
    {
        setColor(9);
        cout << "========================================================================\n";
        cout << "                             USER LOGIN \n";
        cout << "========================================================================\n";
        playStartSound();
        resetColor();

        cout << "Username: ";
        getline(cin, username);
        playusername();

        cout << "Password: ";
        getline(cin, password);
        playpassword();

        if (username == savedUsername && password == savedPassword)
        {
            printsucces("\n[SUCCESS] Login Successful!\n");
            cout << "________________________________________________________________________\n\n";
            return true;
        }

        printerror("\n[!ERROR] Incorrect username or password.\n");

        if (attempts < 3)
        {
            cout << "--> Remaining Attempts: " << 3 - attempts << endl;
        }

    }

    printerror("\n[!] Access Denied!\n");

    return false;
}

string toLowerCase(string text)
{
    for (int i = 0; i < text.length(); i++)
    {
        if (text[i] >= 'A' && text[i] <= 'Z')
        {
            text[i] = text[i] + 32;
        }
    }

    return text;
}

void addProduct()
{
    if (productCount == MAX_PRODUCTS)
    {
        printerror("\n[ERROR] Inventory is full. Cannot add more products.\n");
        return;
    }

    setColor(9);
    cout << "\n========================================================================\n";
    cout << "                            Add New Product\n";
    cout << "========================================================================\n";
    resetColor();

    while (true)
    {
        bool exists = false;

        cout << "Enter Product ID: ";
        int id = getInteger();

        if (id <= 0)
        {
            printerror("[ERROR] ID must be greater than zero.\n");
            continue;
        }

        for (int i = 0; i < productCount; i++)
        {
            if (inventory[i].id == id)
            {
                exists = true;
                break;
            }
        }

        if (exists)
        {
            printerror("[!] This ID already exists. Try another one.\n");
        }
        else
        {
            inventory[productCount].id = id;
            break;
        }
    }

    cin.ignore(1000, '\n');

    while (true)
    {
        string name = getProductName();

        bool exists = false;

        for (int i = 0; i < productCount; i++)
        {
            if (toLowerCase(inventory[i].name) == toLowerCase(name))
            {
                exists = true;
                break;
            }
        }

        if (exists)
        {
            printerror("[!] This product name already exists. Try another one.\n");
        }
        else
        {
            inventory[productCount].name = name;
            break;
        }
    }

    while (true)
    {
        cout << "Enter Product Price: ";

        double price = getNumber();

        if (price > 0)
        {
            inventory[productCount].price = price;
            break;
        }

        printerror("[!] Price must be greater than zero.\n");
    }

    while (true)
    {
        cout << "Enter Product Quantity: ";

        int quantity = getInteger();

        if (quantity >= 0)
        {
            inventory[productCount].quantity = quantity;
            break;
        }

        printerror("[!] Quantity cannot be negative.\n");
    }

    int soldquantity = 0;
    inventory[productCount].soldquantity = 0;
    inventory[productCount].totalSold = 0;
    productCount++;

    printsucces("\n[SUCCESS] Product added successfully.\n");
}

int findProductById(int id)
{
    for (int i = 0; i < productCount; i++)
    {
        if (inventory[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

void displayProduct()
{
    if (productCount == 0)
    {
        printerror("\n[ERROR] No products found.\n");
        return;
    }

    cout << left;

    cout << "\n\n";
    setColor(14);
    cout << setw(10) << "ID" << setw(25) << "Name" << setw(15) << "Price" << setw(12) << "Quantity" << "Status\n";
    resetColor();

    cout << "------------------------------------------------------------------------\n";

    for (int i = 0; i < productCount; i++)
    {
        cout << setw(10) << inventory[i].id;
        cout << setw(25) << inventory[i].name;
        cout << setw(15) << fixed << setprecision(2) << inventory[i].price;
        cout << setw(12) << inventory[i].quantity;

        if (inventory[i].quantity == 0)
            cout << "Out of Stock";
        else if (inventory[i].quantity < 5)
            cout << "Low Stock";
        else
            cout << "Available";

        cout << endl;
    }

    cout << "________________________________________________________________________\n";
}

void searchProduct()
{
    if (productCount == 0)
    {
        printerror("\n[!] No products found.\n");
        return;
    }

    cout << "\n[1] Search by ID\n";
    cout << "[2] Search by Name\n";

    setColor(14);
    cout << "Enter your choice: ";
    resetColor();

    int choice = getChoice();

    if (choice == 1)
    {
        cout << "Enter Product ID: ";
        int id = getInteger();

        int index = findProductById(id);

        if (index == -1)
        {
            printerror("\n[ERROR] Product not found.\n");
            return;
        }

        setColor(10);
        cout << "\nProduct Found\n";
        resetColor();

        cout << "ID: " << inventory[index].id << endl;
        cout << "Name: " << inventory[index].name << endl;
        cout << "Price: " << inventory[index].price << endl;
        cout << "Quantity: " << inventory[index].quantity << endl;
    }
    else if (choice == 2)
    {
        string name;

        cout << "Enter Product Name: ";
        cin.ignore(1000, '\n');

        getline(cin, name);

        bool found = false;

        for (int i = 0; i < productCount; i++)
        {
            if (toLowerCase(inventory[i].name) == toLowerCase(name))
            {
                found = true;

                setColor(10);
                cout << "\nProduct Found\n";
                resetColor();

                cout << "ID: " << inventory[i].id << endl;
                cout << "Name: " << inventory[i].name << endl;
                cout << "Price: " << inventory[i].price << endl;
                cout << "Quantity: " << inventory[i].quantity << endl;

                break;
            }
        }

        if (!found)
        {
            printerror("\n[ERROR] Product not found.\n");
        }
    }
    else
    {
        printerror("\n[!ERROR] Invalid choice.\n");
    }
}

void updateProduct()
{
    if (productCount == 0)
    {
        printerror("\n[!] No products available.\n");
        return;
    }

    cout << "Enter Product ID: ";
    int id = getInteger();

    int index = findProductById(id);

    if (index == -1)
    {
        printerror("\n[!] Product not found.\n");
        return;
    }

    cout << "\n[1] Update Name\n";
    cout << "[2] Update Price\n";
    cout << "[3] Update Quantity\n";
    cout << "[4] Update All\n";

    setColor(14);
    cout << "Enter your choice: ";
    resetColor();

    int choice = getChoice();

    switch (choice)
    {
    case 1:
        cin.ignore(1000, '\n');

        while (true)
        {
            string name = getProductName();

            bool exists = false;

            for (int i = 0; i < productCount; i++)
            {
                if (toLowerCase(inventory[i].name) == toLowerCase(name))
                {
                    exists = true;
                    break;
                }
            }

            if (exists)
            {
                printerror("[!] This product name already exists. Try another one.\n");
            }
            else
            {
                inventory[index].name = name;
                break;
            }
        }

        break;

    case 2:
        while (true)
        {
            cout << "Enter New Price: ";

            double price = getNumber();

            if (price > 0)
            {
                inventory[index].price = price;
                break;
            }

            printerror("[!] Price must be greater than zero.\n");
        }

        break;

    case 3:

        while (true)
        {
            cout << "Enter New Quantity: ";

            int quantity = getInteger();

            if (quantity >= 0)
            {
                inventory[index].quantity = quantity;
                break;
            }

            printerror("[!] Quantity cannot be negative.\n");
        }

        break;

    case 4:

        inventory[index].name = getProductName();

        while (true)
        {
            cout << "Enter New Price: ";

            double price = getNumber();

            if (price > 0)
            {
                inventory[index].price = price;
                break;
            }

            printerror("[!] Price must be greater than zero.\n");
        }

        while (true)
        {
            cout << "Enter New Quantity: ";

            int quantity = getInteger();

            if (quantity >= 0)
            {
                inventory[index].quantity = quantity;
                break;
            }

            printerror("[!] Quantity cannot be negative.\n");
        }

        break;

    default:
        printerror("\n{ERROR] Invalid choice.\n");
        return;
    }

    printsucces("\n[SUCCESS] Product updated successfully.\n");
}

void deleteProduct()
{
    cout << "Enter Product ID: ";

    int id = getInteger();

    int index = findProductById(id);

    if (index == -1)
    {
        printerror("\n[ERROR] Product not found.\n");
        return;
    }

    char confirm;

    while (true)
    {
        printerror("[!] Are you sure you want to delete this product? (Y/N): ");
        cin >> confirm;

        if (confirm == 'Y' || confirm == 'y')
        {
            for (int i = index; i < productCount - 1; i++)
            {
                inventory[i] = inventory[i + 1];
            }

            productCount--;

            printsucces("\n[SUCCESS] Product deleted successfully.\n");
            break;
        }

        if (confirm == 'N' || confirm == 'n')
        {
            printerror("\n[!] Deletion cancelled.\n");
            break;
        }

        printerror("[ERROR] Invalid choice. Please enter Y or N.\n");
    }
}

void sellProduct()
{
    cout << "Enter Product ID: ";

    int id = getInteger();

    int index = findProductById(id);

    if (index == -1)
    {
        printerror("\n[!] Product not found.\n");
        return;
    }

    while (true)
    {
        cout << "Enter Quantity to Sell: ";

        int quantity = getInteger();

        if (quantity <= 0)
        {
            printerror("[ERROR] Quantity must be greater than zero.\n");
            continue;
        }

        if (quantity > inventory[index].quantity)
        {
            printerror("[ERROR] Not enough quantity available.\n");
            continue;
        }

        inventory[index].soldquantity += quantity;
        inventory[index].totalSold += quantity;
        inventory[index].quantity -= quantity;

        printsucces("\n[SUCCESS] Product sold successfully.\n");
        break;
    }
}

void restockProduct()
{
    cout << "Enter Product ID: ";

    int id = getInteger();

    int index = findProductById(id);

    if (index == -1)
    {
        printerror("\n[!] Product not found.\n");
        return;
    }

    while (true)
    {
        cout << "Enter Quantity to Add: ";

        int quantity = getInteger();

        if (quantity <= 0)
        {
            printerror("[ERROR] Quantity must be greater than zero.\n");
            continue;
        }

        inventory[index].quantity += quantity;

        printsucces("\n[SUCCESS] Product restocked successfully.\n");
        break;
    }
}


void displayTop5Expensive() {

    if (productCount == 0)
    {
        printerror("[!] No products available.\n");
        return;
    }

    Product temp[100];
    for (int i = 0; i < productCount; i++) {
        temp[i] = inventory[i];
    }


    for (int i = 0; i < productCount - 1; i++) {
        for (int j = 0; j < productCount - 1; j++)
        {
            if (temp[j].price < temp[j + 1].price)
            {
                Product t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }

    setColor(14);
    cout << "Top 5 Most Expensive Products   : ";
    resetColor();

    int limit = 5;

    if (productCount < 5) {
        limit = productCount;
    }

    for (int i = 0; i < limit; i++)
    {
        if (i == 0)
        {
            cout << "1. " << temp[i].name << "  Price: " << temp[i].price << endl;
        }
        else
        {
            cout << "                                  "; cout << i + 1 << ". " << temp[i].name << "  Price: " << temp[i].price << endl;
        }
    }
}

void displayTop5LowestStock() {

    if (productCount == 0)
    {
        printerror("{!] No products available.\n");
        return;
    }

    Product temp[100];
    for (int i = 0; i < productCount; i++) {
        temp[i] = inventory[i];
    }

    for (int i = 0; i < productCount - 1; i++) {
        for (int j = 0; j < productCount - 1; j++) {
            if (temp[j].quantity > temp[j + 1].quantity) {
                Product t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }

    setColor(14);
    cout << "\nTop 5 Lowest Stock Products     : ";
    resetColor();

    int limit = 5;

    if (productCount < 5)
    {
        limit = productCount;
    }

    for (int i = 0; i < limit; i++)
    {
        if (i == 0)
        {
            cout << "1. " << temp[i].name << "  Quantity: " << temp[i].quantity << endl;
        }
        else
        {
            cout << "                                  "; cout << i + 1 << ". " << temp[i].name << "  Quantity: " << temp[i].quantity << endl;
        }
    }
}

void displayMostSoldProduct()
{
    if (productCount == 0)
    {
        printerror("\n[!] No products available.\n");
        return;
    }

    int mostSoldIndex = 0;

    for (int i = 1; i < productCount; i++)
    {
        if (inventory[i].totalSold > inventory[mostSoldIndex].totalSold)
        {
            mostSoldIndex = i;
        }
    }

    if (inventory[mostSoldIndex].totalSold == 0)
    {
        setColor(4);
        cout << "---> No products have been sold.\n";
        resetColor();

        return;
    }

    setColor(14);
    cout << "Most Sold Product               : " << inventory[mostSoldIndex].name << " (Sold: " << inventory[mostSoldIndex].totalSold << ")\n";
    resetColor();
}

void displayLeastSoldProduct()
{
    int leastSoldIndex = -1;

    for (int i = 0; i < productCount; i++)
    {
        if (inventory[i].totalSold > 0)
        {
            if (leastSoldIndex == -1 ||
                inventory[i].totalSold < inventory[leastSoldIndex].totalSold)
            {
                leastSoldIndex = i;
            }
        }
    }

    if (leastSoldIndex == -1)
    {
        printerror("[!] No products have been sold.\n");
        return;
    }

    cout << "Least Sold Product              : " << inventory[leastSoldIndex].name << " (Sold: " << inventory[leastSoldIndex].totalSold << ")\n";
}

void displayUnsoldProducts()
{
    bool found = false;

    cout << "Unsold Products                 : ";

    for (int i = 0; i < productCount; i++)
    {
        if (inventory[i].totalSold == 0)
        {
            if (found)
            {
                cout << ", ";
            }

            cout << inventory[i].name;

            found = true;
        }
    }

    if (!found)
    {
        printerror("[!] No products found.");
    }

    cout << endl;
}

//joeeee

void displayHighestInventoryValueProduct()
{
    if (productCount == 0)
    {
        printerror("\n[!] No products found.\n");
        return;
    }

    int highestIndex = 0;

    for (int i = 1; i < productCount; i++)
    {
        double currentValue = inventory[i].price * inventory[i].quantity;
        double highestValue = inventory[highestIndex].price * inventory[highestIndex].quantity;

        if (currentValue > highestValue)
        {
            highestIndex = i;
        }
    }

    cout << fixed << setprecision(2);

    setColor(14);
    cout << "Highest Inventory Value Product : " << inventory[highestIndex].name << " (Value: " << inventory[highestIndex].price * inventory[highestIndex].quantity << ")\n\n";
    resetColor();
}

void displayLowestInventoryValueProduct()
{
    if (productCount == 0)
    {
        printerror("\n[!] No products found.\n");
        return;
    }

    int lowestIndex = 0;

    for (int i = 1; i < productCount; i++)
    {
        double currentValue = inventory[i].price * inventory[i].quantity;
        double lowestValue = inventory[lowestIndex].price * inventory[lowestIndex].quantity;

        if (currentValue < lowestValue)
        {
            lowestIndex = i;
        }
    }

    cout << "Lowest Inventory Value Product  : " << inventory[lowestIndex].name << " (Value: " << inventory[lowestIndex].price * inventory[lowestIndex].quantity << ")\n";
}

void displayTotalSoldUnits()
{
    if (productCount == 0)
    {
        printerror("\n[!] No products found.\n");
        return;
    }

    int totalSoldUnits = 0;

    for (int i = 0; i < productCount; i++)
    {
        totalSoldUnits += inventory[i].totalSold;
    }

    cout << "Total Sold Units                : " << totalSoldUnits << endl;
}

void displayTotalStockUnits()
{
    if (productCount == 0)
    {
        printerror("\n[!] No products found.\n");
        return;
    }

    int totalStockUnits = 0;

    for (int i = 0; i < productCount; i++)
    {
        totalStockUnits += inventory[i].quantity;
    }

    cout << "Total Stock Units               : " << totalStockUnits << endl;
}

void displayAverageProductPrice()
{
    if (productCount == 0)
    {
        printerror("\n[!] No products found.\n");
        return;
    }

    double sum = 0;

    for (int i = 0; i < productCount; i++)
    {
        sum += inventory[i].price;
    }

    double average = sum / productCount;

    cout << fixed << setprecision(2);
    cout << "Average Product Price           : " << average << endl;
}

void displayAverageStock()
{
    if (productCount == 0)
    {
        printerror("\n[!] No products found.\n");
        return;
    }

    double totalQuantity = 0;

    for (int i = 0; i < productCount; i++)
    {
        totalQuantity += inventory[i].quantity;
    }

    double averageQuantity = totalQuantity / productCount;

    cout << fixed << setprecision(2);
    cout << "Average Stock Quantity          : " << averageQuantity << endl;
}

void displayStoreStatistics()
{
    if (productCount == 0)
    {
        printerror("\n[!] No products found.\n");
        return;
    }

    int totalQuantity = 0;
    double totalInventoryValue = 0;
    double totalPrice = 0;
    int mostExpensive = 0;
    int cheapest = 0;
    int mostSoldIndex = 0;
    bool anySales = false;

    for (int i = 0; i < productCount; i++)
    {
        totalQuantity += inventory[i].quantity;
        totalInventoryValue += inventory[i].price * inventory[i].quantity;
        totalPrice += inventory[i].price;

        if (inventory[i].price > inventory[mostExpensive].price)
        {
            mostExpensive = i;
        }

        if (inventory[i].price < inventory[cheapest].price)
        {
            cheapest = i;
        }
    }

    cout << fixed << setprecision(2);

    setColor(9);
    cout << "\n========================================================================\n";
    cout << "                          STORE STATISTICS\n";
    cout << "========================================================================\n";
    resetColor();

    cout << "Total Products                  : " << productCount << endl;
    cout << "Total Quantity                  : " << totalQuantity << endl;
    cout << "Inventory Value                 : " << totalInventoryValue << endl;
    cout << "Most Expensive                  : " << inventory[mostExpensive].name << " (" << inventory[mostExpensive].price << ")\n";
    cout << "Cheapest Product                : " << inventory[cheapest].name << " (" << inventory[cheapest].price << ")\n";

    displayUnsoldProducts();

    displayTotalSoldUnits();

    displayTotalStockUnits();

    displayMostSoldProduct();

    displayLeastSoldProduct();

    displayAverageProductPrice();

    displayAverageStock();

    displayLowestInventoryValueProduct();

    displayHighestInventoryValueProduct();

    displayTop5Expensive();

    displayTop5LowestStock();

    cout << "\n________________________________________________________________________\n";
}

void exportStatistics()
{

    if (productCount == 0)
    {
        return;
    }

    ofstream file("statistics.txt");

    if (!file)
    {
        return;
    }

    int totalQuantity = 0;
    double totalInventoryValue = 0;
    double totalPrice = 0;

    int mostExpensive = 0;
    int cheapest = 0;

    for (int i = 0; i < productCount; i++)
    {
        totalQuantity += inventory[i].quantity;
        totalInventoryValue += inventory[i].price * inventory[i].quantity;
        totalPrice += inventory[i].price;

        if (inventory[i].price > inventory[mostExpensive].price)
        {
            mostExpensive = i;
        }

        if (inventory[i].price < inventory[cheapest].price)
        {
            cheapest = i;
        }
    }

    file << fixed << setprecision(2);

    file << "========== Store Statistics ==========\n\n";

    file << "Total Products        : " << productCount << endl;
    file << "Total Quantity        : " << totalQuantity << endl;
    file << "Inventory Value       : " << totalInventoryValue << endl;
    file << "Most Expensive        : " << inventory[mostExpensive].name << " (" << inventory[mostExpensive].price << ")\n";
    file << "Cheapest Product      : " << inventory[cheapest].name << " (" << inventory[cheapest].price << ")\n";
    file << "Average Product Price : " << totalPrice / productCount << endl;

    Product temp[100];

    for (int i = 0; i < productCount; i++)
    {
        temp[i] = inventory[i];
    }

    for (int i = 0; i < productCount - 1; i++)
    {
        for (int j = 0; j < productCount - 1; j++)
        {
            if (temp[j].price < temp[j + 1].price)
            {
                Product t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }

    file << "\nTop 5 Most Expensive Products\n";

    int limit = 5;

    if (productCount < 5)
    {
        limit = productCount;
    }

    for (int i = 0; i < limit; i++)
    {
        file << i + 1 << ". " << temp[i].name << " - Price: " << temp[i].price << endl;
    }

    for (int i = 0; i < productCount; i++)
    {
        temp[i] = inventory[i];
    }

    for (int i = 0; i < productCount - 1; i++)
    {
        for (int j = 0; j < productCount - 1; j++)
        {
            if (temp[j].quantity > temp[j + 1].quantity)
            {
                Product t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }

    file << "\nTop 5 Lowest Stock Products\n";

    limit = 5;

    if (productCount < 5)
    {
        limit = productCount;
    }

    for (int i = 0; i < limit; i++)
    {
        file << i + 1 << ". " << temp[i].name << " - Quantity: " << temp[i].quantity << endl;
    }

    file << "\n========== Additional Statistics ==========\n\n";

    file << "Unsold Products:\n";

    bool found = false;

    for (int i = 0; i < productCount; i++)
    {
        if (inventory[i].totalSold == 0)
        {
            found = true;

            file << "- " << inventory[i].name << " | Price: " << inventory[i].price << " | Quantity: " << inventory[i].quantity << endl;
        }
    }

    if (!found)
    {
        file << "All products have been sold at least once.\n";
    }

    file << endl;

    int highestIndex = 0;

    for (int i = 1; i < productCount; i++)
    {
        if ((inventory[i].price * inventory[i].quantity) >
            (inventory[highestIndex].price * inventory[highestIndex].quantity))
        {
            highestIndex = i;
        }
    }

    file << "Highest Inventory Value Product: " << inventory[highestIndex].name << endl;

    file << endl;

    int lowestIndex = 0;

    for (int i = 1; i < productCount; i++)
    {
        if ((inventory[i].price * inventory[i].quantity) <
            (inventory[lowestIndex].price * inventory[lowestIndex].quantity))
        {
            lowestIndex = i;
        }
    }

    file << "Lowest Inventory Value Product: " << inventory[lowestIndex].name << endl;

    file << endl;

    int totalSoldUnits = 0;

    for (int i = 0; i < productCount; i++)
    {
        totalSoldUnits += inventory[i].totalSold;
    }

    file << "Total Sold Units: " << totalSoldUnits << endl;

    file << endl;

    int totalStockUnits = 0;

    for (int i = 0; i < productCount; i++)
    {
        totalStockUnits += inventory[i].quantity;
    }

    file << "Total Stock Units: " << totalStockUnits << endl;

    file << endl;

    double sum = 0;

    for (int i = 0; i < productCount; i++)
    {
        sum += inventory[i].price;
    }

    file << "Average Product Price: " << sum / productCount << endl;

    file << endl;

    double totalStock = 0;

    for (int i = 0; i < productCount; i++)
    {
        totalStock += inventory[i].quantity;
    }

    file << "Average Stock Quantity: " << totalStock / productCount << endl;

    file << endl;

    int mostSoldIndex = 0;

    for (int i = 1; i < productCount; i++)
    {
        if (inventory[i].totalSold > inventory[mostSoldIndex].totalSold)
        {
            mostSoldIndex = i;
        }
    }

    file << "Most Sold Product: " << inventory[mostSoldIndex].name << endl;

    file << endl;

    int leastSoldIndex = -1;

    for (int i = 0; i < productCount; i++)
    {
        if (inventory[i].totalSold > 0)
        {
            if (leastSoldIndex == -1 || inventory[i].totalSold < inventory[leastSoldIndex].totalSold)
            {
                leastSoldIndex = i;
            }
        }
    }

    if (leastSoldIndex != -1)
    {
        file << "Least Sold Product: " << inventory[leastSoldIndex].name << endl;
    }
    else
    {
        file << "Least Sold Product: No sales yet\n";
    }
    file.close();
}

void sortProducts()
{
    if (productCount == 0)
    {
        printerror("\n[!] No products found.\n");
        return;
    }

    setColor(9);
    cout << "\n========================================================================";
    cout << "                               SORT PRODUCTS";
    cout << "\n========================================================================\n";
    resetColor();

    cout << "[1] Sort by Price (Low to High)\n";
    cout << "[2] Sort by Price (High to Low)\n";
    cout << "[3] Sort by Quantity\n";
    cout << "[4] Sort by Name\n\n";

    setColor(14);
    cout << "Enter your choice: ";
    resetColor();

    int choice = getChoice();

    for (int i = 0; i < productCount - 1; i++)
    {
        for (int j = 0; j < productCount - i - 1; j++)
        {
            bool swapNeeded = false;

            switch (choice)
            {
            case 1:

                if (inventory[j].price > inventory[j + 1].price)
                {
                    swapNeeded = true;
                }

                break;


            case 2:

                if (inventory[j].price < inventory[j + 1].price)
                {
                    swapNeeded = true;
                }

                break;


            case 3:

                if (inventory[j].quantity > inventory[j + 1].quantity)
                {
                    swapNeeded = true;
                }

                break;


            case 4:

                if (toLowerCase(inventory[j].name) > toLowerCase(inventory[j + 1].name))
                {
                    swapNeeded = true;
                }

                break;

            default:

                printerror("\nInvalid choice.\n");
                return;
            }

            if (swapNeeded)
            {
                Product temp = inventory[j];
                inventory[j] = inventory[j + 1];
                inventory[j + 1] = temp;
            }
        }
    }

    printsucces("\nProducts sorted successfully.\n");
    cout << "________________________________________________________________________" << endl;

    cout << fixed << setprecision(2);
    cout << left;

    setColor(14);
    cout << setw(10) << "ID" << setw(25) << "Name" << setw(15) << "Price" << setw(12) << "Quantity" << endl;
    resetColor();

    cout << "------------------------------------------------------------------------" << endl;

    for (int i = 0; i < productCount; i++)
    {
        cout << setw(10) << inventory[i].id;
        cout << setw(25) << inventory[i].name;
        cout << setw(15) << inventory[i].price;
        cout << setw(12) << inventory[i].quantity << endl;
    }
}

void filterProducts()
{
    if (productCount == 0)
    {
        printerror("\n[!] No products found.\n");
        return;
    }

    setColor(9);
    cout << "\n========================================================================\n";
    cout << "                           FILTER PRODUCTS\n";
    cout << "========================================================================\n";
    resetColor();

    cout << "[1] Available Products\n";
    cout << "[2] Low Stock Products\n";
    cout << "[3] Out of Stock Products\n";
    cout << "[4] Products Above Specific Price\n\n";

    setColor(14);
    cout << "Enter your choice: ";
    resetColor();

    int choice = getChoice();

    double price = 0;

    if (choice == 4)
    {
        while (true)
        {
            cout << "Enter Price: ";

            price = getNumber();

            if (price > 0)
            {
                break;
            }

            printerror("[!] Price must be greater than zero.\n");
        }
    }

    bool found = false;

    cout << left;
    cout << fixed << setprecision(2);

    setColor(14);
    cout << setw(10) << "ID" << setw(25) << "Name" << setw(15) << "Price" << setw(12) << "Quantity" << "Status\n";
    resetColor();

    cout << "-----------------------------------------------------------------------\n";

    for (int i = 0; i < productCount; i++)
    {
        bool show = false;

        switch (choice)
        {
        case 1:

            show = inventory[i].quantity >= 5;
            break;

        case 2:

            show = inventory[i].quantity > 0 && inventory[i].quantity < 5;
            break;

        case 3:

            show = inventory[i].quantity == 0;
            break;

        case 4:

            show = inventory[i].price > price;
            break;

        default:

            printerror("\n[ERROR] Invalid choice.\n");
            return;
        }

        if (show)
        {
            found = true;

            cout << setw(10) << inventory[i].id;
            cout << setw(25) << inventory[i].name;
            cout << setw(15) << inventory[i].price;
            cout << setw(12) << inventory[i].quantity;

            if (inventory[i].quantity == 0)
                cout << "Out of Stock";
            else if (inventory[i].quantity < 5)
                cout << "Low Stock";
            else
                cout << "Available";

            cout << endl;
        }
    }

    if (!found)
    {
        printerror("\n[!] No matching products found.\n");
    }
}

void saveToFile()
{
    ofstream file("products.txt");

    if (!file)
    {
        printerror("[ERROR] Error opening file.\n");
        return;
    }

    for (int i = 0; i < productCount; i++)
    {
        file << inventory[i].id << endl;
        file << inventory[i].name << endl;
        file << inventory[i].price << endl;
        file << inventory[i].quantity << endl;
        file << inventory[i].soldquantity << endl;
        file << inventory[i].totalSold << endl;
    }

    file.close();
}

void loadFromFile()
{
    ifstream file("products.txt");

    if (!file)
    {
        return;
    }

    productCount = 0;

    while (productCount < MAX_PRODUCTS && file >> inventory[productCount].id)
    {
        file.ignore(1000,'\n');

        getline(file, inventory[productCount].name);

        file >> inventory[productCount].price;
        file >> inventory[productCount].quantity;
        file >> inventory[productCount].soldquantity;
        file >> inventory[productCount].totalSold;

        file.ignore(1000,'\n');

        productCount++;
    }

    file.close();
}

void calculateTotalSalesValue()
{
    double totalSales = 0;

    for (int i = 0; i < productCount; i++)
    {
        totalSales += inventory[i].soldquantity * inventory[i].price;
    }

    if (totalSales == 0)
    {
        printerror("\n[!] No sales recorded!\n");
        return;
    }

    cout << fixed << setprecision(2);
    cout << "\nTotal Sales Value: $" << totalSales << endl;
}

void deleteAllProducts()
{
    if (productCount == 0)
    {
        printerror("\n[!] No products to delete.\n");
        return;
    }

    char confirm;

    while (true)
    {
        cout << "---> Are you sure you want to delete ALL products? (Y/N): ";
        cin >> confirm;

        if (confirm == 'Y' || confirm == 'y')
        {
            productCount = 0;

            remove("products.txt");
            remove("statistics.txt");

            printsucces("\n[SUCCESS] All products have been deleted successfully.\n");
            break;
        }

        if (confirm == 'N' || confirm == 'n')
        {
            cout << "\n[ ] Operation cancelled.\n";
            break;
        }

        printerror("[!] Invalid choice. Please enter Y or N.\n");
    }
}

void displayMenu()
{
    setColor(9);
    cout << "\n========================================================================\n";
    cout << "                      Inventory Management System\n";
    cout << "========================================================================\n";
    resetColor();

    cout << " [1 ] Add Product\n";
    cout << " [2 ] Display Products\n";
    cout << " [3 ] Search Product\n";
    cout << " [4 ] Update Product\n";
    cout << " [5 ] Delete Product\n";
    cout << " [6 ] Sell Product\n";
    cout << " [7 ] Restock Product\n";
    cout << " [8 ] Store Statistics\n";
    cout << " [9 ] Sort Products\n";
    cout << " [10] Filter Products\n";
    cout << " [11] Total Sales Value\n";
    cout << " [12] Delete All Products\n";
    cout << " [13] Delete Account\n";

    setColor(4);
    cout << " [14] Exit\n\n";
    resetColor();

    cout << "________________________________________________________________________\n\n";

    setColor(14);
    cout << "---> Enter your choice: ";
    resetColor();
}

int main()
{
    loadAccount();

    bool newAccount = false;

    if (!accountExists())
    {
        createAccount();
        newAccount = true;
    }

    if (!newAccount)
    {
        if (!login())
        {
            return 0;
        }
    }

    loadFromFile();

    int choice;

    do
    {
        displayMenu();

        choice = getChoice();
        playusername();

        switch (choice)
        {
        case 1:
            addProduct();
            saveToFile();
            exportStatistics();
            break;

        case 2:
            displayProduct();
            break;

        case 3:
            searchProduct();
            break;

        case 4:
            updateProduct();
            saveToFile();
            exportStatistics();
            break;

        case 5:
            deleteProduct();
            saveToFile();
            exportStatistics();
            break;

        case 6:
            sellProduct();
            saveToFile();
            exportStatistics();
            break;

        case 7:
            restockProduct();
            saveToFile();
            exportStatistics();
            break;

        case 8:
            displayStoreStatistics();
            break;

        case 9:
            sortProducts();
            saveToFile();
            exportStatistics();
            break;

        case 10:
            filterProducts();
            break;

        case 11:
            calculateTotalSalesValue();
            break;

        case 12:
            deleteAllProducts();
            break;

        case 13:
            deleteAccount();

            setColor(10);
            cout << "\n========================================================================\n";
            cout << "          Thank you for using the Inventory Management System.\n";
            cout << "========================================================================\n";
            resetColor();

            playExitSound();

            return 0;

        case 14:
            setColor(10);
            cout << "\n========================================================================\n";
            cout << "          Thank you for using the Inventory Management System.\n";
            cout << "========================================================================\n";
            resetColor();

            playExitSound();

            break;

        default:
            printerror("\n[!] Invalid choice. Please try again.\n");
        }

    } while (choice != 14);

    return 0;
}
