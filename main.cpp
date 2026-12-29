#include <iostream>
#include <string>
#include <limits>
#include <unordered_map>
#include <fstream>
#include <sstream>


const std::string STORAGE_FILENAME = "example.txt";

enum MenuOption {
    ADD_PRODUCT = 1,
    VIEW_PRODUCTS = 2,
    DELETE_PRODUCT = 3,
    EXIT = 4
};

void clearBuffer() {
    std::cin.clear(); // reset the error flag
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clears the input buffer so there wont be an infinite error loop
}
void newLine() {
    std::cout << std::endl;
}

void displayMenu() {
    std::cout << "==== PRICE TRACKER ====" << std::endl <<
                 " 1. Add Product" << std::endl <<
                 " 2. View products" << std::endl << 
                 " 3. Delete products" << std::endl << 
                 " 4. Exit" << std::endl << std::endl; 
}

void addProduct(std::unordered_map<std::string, float> &productList){
    std::string productName;
    float price;
    clearBuffer();
    std::cout << std::endl << "==== ADD PRODUCT ====" << std::endl;
    do {
        std::cout << "Product Name: ";
        std::getline(std::cin, productName);
    } while (productName.empty());

    std::cout << "Product Price: ";

    while (!(std::cin >> price) || price <= 0) {
        std::cout << "PLEASE ENTER A VALID OPTION" << std::endl;
        clearBuffer();
        std::cout << "Product Price: ";
    }

    std::unordered_map<std::string, float>::iterator key = productList.find(productName);
    if(key != productList.end()) { //updating price
        key->second = price;
        std::cout << "Product Updated Successfully!" << std::endl;
    }
    else {
        productList[productName] = price;
        std::cout << "Product Added Successfully!" << std::endl;
    }
    return;
    
}

void showProducts(const std::unordered_map<std::string, float> &productList) {
    std::cout << "==== PRODUCT LIST ====" << std::endl;
    if (productList.empty()) {
        std::cout << "Product List is Empty" << std::endl;
        return;
    }
    for(auto &i: productList) {
        std::cout << "Product: " << i.first << " | Price: $" << i.second << std::endl;
    }
}

void deleteProduct(std::unordered_map<std::string, float> &productList) {
    if (productList.empty()) {
        std::cout << "Product List is Empty - Unable to Delete an Item in the List";
        newLine();
        return;
    }
    std::string productName;

    showProducts(productList);
    newLine();
    clearBuffer();

    do {
        std::cout << "Which product would you like to delete: ";
        std::getline(std::cin, productName);
    } while (productName.empty());

    if (productList.erase(productName)) { // product is in the list so we can delete
        std::cout << "Product Deleted Successfully!" << std::endl;
    }
    else {
        std::cout << "Product Not Found" << std::endl;
    }
    return;
}

bool saveProducts(const std::unordered_map<std::string, float> &productList) {
    std::ofstream saveFile; // opens file if doesnt exist 
    saveFile.open(STORAGE_FILENAME);
    if (saveFile.is_open()) {
        for(auto &product: productList) {
            saveFile << product.first << "|" << product.second << "\n";
            if (!saveFile) {
                std::cout << "Error while writing to a file." << std::endl;
                saveFile.close();
                return false;
            }
        }
        saveFile.close();
        if (!saveFile) {
            std::cerr << "File failed to close." << std::endl;
            return false;
        }
    }
    else {
        std::cerr << "Could not open file";
        return false;
    }
    return true;
}

void loadProducts(std::unordered_map<std::string, float> &productList) {
    std::ifstream saveFile;
    std::string line;
    saveFile.open(STORAGE_FILENAME);
    if (saveFile.is_open()) {
        while (getline(saveFile, line)) { // grab line in file
            std::string productName;
            float price;
            std::istringstream stream(line); // turn from a string back to a stream to use getline again
            std::getline(stream, productName, '|'); // grab the product name from the stream
            if (stream >> price) {
                productList[productName] = price;
            }
            else {
                std::cout << "Invalid product record: " << line << std::endl;
            }
        }
        saveFile.close();
    }
    else {
        std::cout << "Could not open file";
    }
}

void autoSave(const std::unordered_map<std::string, float> &productList) {
    bool didSave = saveProducts(productList);
    if (didSave) {
        std::cout << "Auto Save Successful!" << std::endl;
    }
    else {
         std::cout << "Auto Save Unsuccessful!" << std::endl;
    }
}

void run() {
    int userInput = 0;
    std::unordered_map<std::string, float> productList;
    loadProducts(productList);

    while (userInput != EXIT) {
        displayMenu();
        std::cout << "Select an option: ";
        if (!(std::cin >> userInput)) {
            std::cout << "PLEASE ENTER A VALID OPTION" << std::endl;
            clearBuffer();
            newLine();
            continue;
        }
        switch (userInput) {
            case ADD_PRODUCT: {
                addProduct(productList);
                autoSave(productList);
                break;
            }
            case VIEW_PRODUCTS: {
                newLine();
                showProducts(productList);
                break;
            }
            case DELETE_PRODUCT: {
                newLine();
                deleteProduct(productList);
                autoSave(productList);
                break;

            }
            case EXIT: {
                return;

            }
            default: {
                std::cout << "PLEASE ENTER A VALID OPTION" << std::endl;
            }

        }
        std::cout << std::endl;
    }

}

int main() {
    run();
    return 0;
}