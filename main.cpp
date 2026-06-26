#include<iostream>
#include<vector>
#include<string>
#include<sstream>
#include<fstream>
using namespace std;
class Product
{
    private:
        int    id;
        string name;
        string category;
        double price;
        int    quantity;
    public:
        Product(int id, string name, string category, double price, int quantity)
        {
            this->id       = id;
            this->name     = name;
            this->category = category;
            this->price    = price;
            this->quantity = quantity;
        }
        int    getId()       const { return id;       }
        string getName()     const { return name;     }
        string getCategory() const { return category; }
        double getPrice()    const { return price;    }
        int    getQuantity() const { return quantity; }
        void setName(string name){this->name     = name;     }
        void setCategory(string cat)   { this->category = cat;      }
        void setPrice(double price)    { this->price    = price;    }
        void setQuantity(int quantity) { this->quantity = quantity; }
        void displayProduct()
        {
            cout << "-----------------------------------------------------------" << endl;
            cout << "ID       : " << id       << endl;
            cout << "Name     : " << name     << endl;
            cout << "Category : " << category << endl;
            cout << "Price    : Rs." << price  << endl;
            cout << "Quantity : " << quantity << endl;
            cout << "-----------------------------------------------------------" << endl;
        }
};
class Customer
{
    protected:
        vector<Product> products;
        string toLowercase(string str)
        {
            string result = "";
            for (int i = 0; i < str.size(); i++)
            {
                result += tolower(str[i]);
            }
            return result;
        }
        bool isValidNumber(string input)
        {
            if (input.empty()) return false;
            for (int i = 0; i < input.size(); i++)
            {
                if (!isdigit(input[i]) && input[i] != '.')
                    return false;
            }
            return true;
        }
    public:
        Product* findProductById(int id)
        {
            for (int i = 0; i < products.size(); i++)
            {
                if (products[i].getId() == id)
                {
                    return &products[i];  
                }
            }
            return NULL;  
        }
        void findProductByName(string searchName)
        {
            bool found = false;
            string lowerSearch = toLowercase(searchName);
            for (int i = 0; i < products.size(); i++)
            {
                string lowerName = toLowercase(products[i].getName());
                if (lowerName.find(lowerSearch) != string::npos)
                {
                    products[i].displayProduct();
                    found = true;
                }
            }
            if (!found)
            {
                cout << "No product found with name containing: " << searchName << endl;
                cout << "-----------------------------------------------------------" << endl;
            }
        }
        void findProductByCategory(string searchCategory)
        {
            bool found = false;
            int  count = 0;
            string lowerSearch = toLowercase(searchCategory);
            for (int i = 0; i < products.size(); i++)
            {
                string lowerCat = toLowercase(products[i].getCategory());
                if (lowerCat == lowerSearch)
                {
                    products[i].displayProduct();
                    found = true;
                    count++;
                }
            }
            if (!found)
            {
                cout << "No product found in category: " << searchCategory << endl;
                cout << "-----------------------------------------------------------" << endl;
            }
            else
            {
                cout << "Total products in this category: " << count << endl;
                cout << "-----------------------------------------------------------" << endl;
            }
        }
        void printAllProducts()
        {
            if (products.size() == 0)
            {
                cout << "Inventory is empty. No products to show." << endl;
                cout << "-----------------------------------------------------------" << endl;
                return;
            }
            cout << "-----------------------------------------------------------" << endl;
            cout << "            ALL PRODUCTS IN INVENTORY                      " << endl;
            cout << "-----------------------------------------------------------" << endl;
            for (int i = 0; i < products.size(); i++)
            {
                products[i].displayProduct();
            }
            cout << "Total products in inventory: " << products.size() << endl;
            cout << "-----------------------------------------------------------" << endl;
        }
};
class Admin : public Customer
{
    public:
        void addProduct(Product product)
        {
            for (int i = 0; i < products.size(); i++)
            {
                if (products[i].getId() == product.getId())
                {
                    cout << "Error: ID " << product.getId() << " already exists. Use a different ID." << endl;
                    cout << "-----------------------------------------------------------" << endl;
                    return;
                }
            }
            products.push_back(product);
            cout << "Product added successfully." << endl;
            cout << "-----------------------------------------------------------" << endl;
        }
        void removeProduct(int id)
        {
            for (int i = 0; i < products.size(); i++)
            {
                if (products[i].getId() == id)
                {
                    products.erase(products.begin() + i);
                    cout << "Product removed successfully." << endl;
                    cout << "-----------------------------------------------------------" << endl;
                    return;
                }
            }
            cout << "Error: No product found with ID " << id << endl;
            cout << "-----------------------------------------------------------" << endl;
        }
        void updateProduct(int id, string name, string category, double price, int quantity)
        {
            for (int i = 0; i < products.size(); i++)
            {
                if (products[i].getId() == id)
                {
                    products[i].setName(name);
                    products[i].setCategory(category);
                    products[i].setPrice(price);
                    products[i].setQuantity(quantity);
                    cout << "Product updated successfully." << endl;
                    cout << "-----------------------------------------------------------" << endl;
                    return;
                }
            }
            cout << "Error: No product found with ID " << id << endl;
            cout << "-----------------------------------------------------------" << endl;
        }
        void saveInventoryToFile(string filename)
        {
            ofstream file;
            file.open(filename, ios::out);  
            if (!file.is_open())
            {
                cout << "Error: Could not open file for saving." << endl;
                cout << "-----------------------------------------------------------" << endl;
                return;
            }
            for (int i = 0; i < products.size(); i++)
            {
                file << products[i].getId()       << ","
                     << products[i].getName()     << ","
                     << products[i].getCategory() << ","
                     << products[i].getPrice()    << ","
                     << products[i].getQuantity() << endl;
            }
            file.close();
            cout << "Inventory saved successfully to " << filename << endl;
            cout << "-----------------------------------------------------------" << endl;
        }
        void loadInventoryFromFile(string filename)
        {
            ifstream file;
            file.open(filename);
            if (!file.is_open())
            {
                cout << "Error: Could not open '" << filename << "'" << endl;
                cout << "Make sure inventory.csv is in the same folder as your program." << endl;
                cout << "-----------------------------------------------------------" << endl;
                return;
            }
            products.clear();  
            string line;
            int loaded = 0;
            int skipped = 0;
            while (getline(file, line))
            {
                if (line.empty()) continue;  
                stringstream ss(line);
                string idStr, name, category, priceStr, quantityStr;
                getline(ss, idStr,       ',');
                getline(ss, name,        ',');
                getline(ss, category,    ',');
                getline(ss, priceStr,    ',');
                getline(ss, quantityStr, ',');
                if (!isValidNumber(idStr) || !isValidNumber(priceStr) || !isValidNumber(quantityStr))
                {
                    skipped++;
                    continue;
                }
                int    id       = stoi(idStr);
                double price    = stod(priceStr);
                int    quantity = stoi(quantityStr);
                Product p(id, name, category, price, quantity);
                products.push_back(p);
                loaded++;
            }
            file.close();
            cout << "Inventory loaded successfully." << endl;
            cout << "Products loaded : " << loaded  << endl;
            if (skipped > 0)
                cout << "Lines skipped (bad data): " << skipped << endl;
            cout << "-----------------------------------------------------------" << endl;
        }
};
int readInt(string prompt)
{
    string input;
    while (true)
    {
        cout << prompt;
        cin  >> input;
        try
        {
            int value = stoi(input);
            if (value <= 0)
            {
                cout << "Please enter a positive number (greater than 0)." << endl;
                continue;
            }
            return value;
        }
        catch (...)
        {
            cout << "Invalid input! Please enter a number only." << endl;
        }
    }
}
double readDouble(string prompt)
{
    string input;
    while (true)
    {
        cout << prompt;
        cin  >> input;
        try
        {
            double value = stod(input);
            if (value <= 0)
            {
                cout << "Price must be greater than 0." << endl;
                continue;
            }
            return value;
        }
        catch (...)
        {
            cout << "Invalid input! Please enter a valid price (e.g. 250 or 99.5)." << endl;
        }
    }
}
string readString(string prompt)
{
    string input;
    while (true)
    {
        cout << prompt;
        cin  >> input;
        if (!input.empty())
            return input;
        cout << "This field cannot be empty. Please try again." << endl;
    }
}
int main()
{
    cout << "-----------------------------------------------------------" << endl;
    cout << "----------   Inventory Management System   ----------------" << endl;
    cout << "-----------------------------------------------------------" << endl;
    cout << "-----------------------  Welcome!  ------------------------" << endl;
    cout << "-----------------------------------------------------------" << endl;

    Admin admin;
    admin.loadInventoryFromFile("inventory.csv");

    cout << endl;
    cout << "Login as:" << endl;
    cout << "  1.  Customer" << endl;
    cout << "  2.  Admin" << endl;
    cout << "Enter your choice: ";
    int role;
    cin >> role;

    bool isAdmin = false;

    if (role == 2)
    {
        string password;
        cout << "Enter admin password: ";
        cin >> password;

        if (password == "admin123")
        {
            isAdmin = true;
            cout << "Login successful. Welcome Admin." << endl;
        }
        else
        {
            cout << "Wrong password. You will be logged in as Customer." << endl;
        }
    }

    char choice;

    do
    {
        cout << endl;
        cout << "Please choose an option:" << endl;

        if (isAdmin)
        {
            cout << "  1.  Add a product"                         << endl;
            cout << "  2.  Remove a product"                      << endl;
            cout << "  3.  Find a product by ID"                  << endl;
            cout << "  4.  Find a product by Name"                << endl;
            cout << "  5.  Find products by Category"             << endl;
            cout << "  6.  Update a product"                      << endl;
            cout << "  7.  View all products"                     << endl;
            cout << "  8.  Save inventory to file"                << endl;
            cout << "  9.  Load inventory from file"               << endl;
            cout << "  Q.  Quit"                                  << endl;
        }
        else
        {
            cout << "  3.  Find a product by ID"                  << endl;
            cout << "  4.  Find a product by Name"                << endl;
            cout << "  5.  Find products by Category"             << endl;
            cout << "  7.  View all products"                     << endl;
            cout << "  Q.  Quit"                                  << endl;
        }

        cout << "-----------------------------------------------------------" << endl;
        cout << "Enter your choice: ";
        cin  >> choice;
        cout << "-----------------------------------------------------------" << endl;

        switch (choice)
        {

        case '1':
        {
            if (!isAdmin)
            {
                cout << "Access denied. Admin only." << endl;
                break;
            }
            cout << "--- Add New Product ---" << endl;
            int    id       = readInt("Enter ID: ");
            string name     = readString("Enter product name: ");
            string category = readString("Enter category (Facewash / Shampoo / Soap / Cream): ");
            double price    = readDouble("Enter price (Rs.): ");
            int    quantity = readInt("Enter quantity: ");
            Product product(id, name, category, price, quantity);
            admin.addProduct(product);
            break;
        }

        case '2':
        {
            if (!isAdmin)
            {
                cout << "Access denied. Admin only." << endl;
                break;
            }
            cout << "--- Remove Product ---" << endl;
            int id = readInt("Enter product ID to remove: ");
            admin.removeProduct(id);
            break;
        }

        case '3':
        {
            cout << "--- Find Product by ID ---" << endl;
            int id = readInt("Enter product ID: ");
            Product* product = admin.findProductById(id);
            if (product != NULL)
            {
                product->displayProduct();  
            }
            else
            {
                cout << "No product found with ID " << id << endl;
                cout << "-----------------------------------------------------------" << endl;
            }
            break;
        }

        case '4':
        {
            cout << "--- Find Product by Name ---" << endl;
            string name = readString("Enter name to search: ");
            admin.findProductByName(name);
            break;
        }

        case '5':
        {
            cout << "--- Find Products by Category ---" << endl;
            string category = readString("Enter category (Facewash / Shampoo / Soap / Cream): ");
            admin.findProductByCategory(category);
            break;
        }

        case '6':
        {
            if (!isAdmin)
            {
                cout << "Access denied. Admin only." << endl;
                break;
            }
            cout << "--- Update Product ---" << endl;
            int    id       = readInt("Enter product ID to update: ");
            string name     = readString("Enter new name: ");
            string category = readString("Enter new category: ");
            double price    = readDouble("Enter new price (Rs.): ");
            int    quantity = readInt("Enter new quantity: ");
            admin.updateProduct(id, name, category, price, quantity);
            break;
        }

        case '7':
        {
            admin.printAllProducts();
            break;
        }

        case '8':
        {
            if (!isAdmin)
            {
                cout << "Access denied. Admin only." << endl;
                break;
            }
            admin.saveInventoryToFile("inventory.csv");
            break;
        }

        case '9':
        {
            if (!isAdmin)
            {
                cout << "Access denied. Adm in only." << endl;
                break;
            }
            admin.loadInventoryFromFile("inventory.csv");
            break;
        }

        case 'q':
        case 'Q':
        {
            cout << "Thank you for using Inventory Management System." << endl;
            cout << "Goodbye!" << endl;
            cout << "-----------------------------------------------------------" << endl;
            return 0;
        }

        default:
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid choice! Please try again." << endl;
            cout << "-----------------------------------------------------------" << endl;
            break;
        }

        } 
    } while (true);  
    return 0;
}
