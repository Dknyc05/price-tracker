#include <iostream>
#include <string>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <filesystem>

const std::string STORAGE_FILENAME = "example.txt";
const std::string TEMP_FILENAME = "example.tmp";

enum MenuOption {
    ADD_PRODUCT = 1,
    VIEW_PRODUCTS = 2,
    DELETE_PRODUCT = 3,
    EXIT = 4
};

void newLine() {
    std::cout << std::endl;
}

bool isValidProductName(const std::string &productName) {
    return !(productName.empty() || (productName.find_first_not_of(" \t\n\r\f\v") == std::string::npos) || productName.find('|') != std::string::npos);
}

bool isValidPrice(const std::string &rawPrice, float &price) {
    size_t charRead = 0;
    float tempPrice = 0;
    if (rawPrice.empty()) {
        return false;
    }
    try {
        tempPrice = std::stof(rawPrice, &charRead);
    }
    catch (std::invalid_argument &err) {
        return false;
    }
    catch (std::out_of_range &err) {
        return false;
    }
    if (charRead != rawPrice.size()) {
        return false;
    }
    else if (tempPrice <= 0) {
        return false;
    }
    price = tempPrice;
    return true;

}

void displayMenu() {
    std::cout << "==== PRICE TRACKER ====" << std::endl <<
                 " 1. Add Product" << std::endl <<
                 " 2. View products" << std::endl << 
                 " 3. Delete products" << std::endl << 
                 " 4. Exit" << std::endl << std::endl; 
}

bool addProduct(std::unordered_map<std::string, float> &productList){
    std::string productName;
    float price;
    std::cout << std::endl << "==== ADD PRODUCT ====" << std::endl;
    do {
        std::cout << "Product Name: ";
        if(!getline(std::cin, productName)){
            std::cout << "Input ended or failed. Exiting program." << std::endl;
            return false;
        }
    } while (!isValidProductName(productName));


    while (true) {
        std::string rawPrice;
        std::cout << "Product Price: ";
   
        if(!getline(std::cin, rawPrice)){
            std::cout << "Input ended or failed. Exiting program." << std::endl;
            return false;
        }
        if (!isValidPrice(rawPrice, price)) {
            std::cout << "PLEASE ENTER A VALID PRICE" << std::endl;
            continue;
        }
        break;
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
    return true;
    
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

bool deleteProduct(std::unordered_map<std::string, float> &productList) {
    if (productList.empty()) {
        std::cout << "Product List is Empty - Unable to Delete an Item in the List";
        newLine();
        return false;
    }
    std::string productName;

    showProducts(productList);
    newLine();

    do {
        std::cout << "Which product would you like to delete: ";
        if(!getline(std::cin, productName)){
            std::cout << "Input ended or failed. Exiting program." << std::endl;
            return false;
        }
    } while (!isValidProductName(productName));

    if (productList.erase(productName)) { // product is in the list so we can delete
        std::cout << "Product Deleted Successfully!" << std::endl;
    }
    else {
        std::cout << "Product Not Found" << std::endl;
        return false;
    }
    return true;
}

bool saveProducts(const std::unordered_map<std::string, float> &productList, std::string filename) {
    std::ofstream saveFile; // opens file if doesnt exist 
    saveFile.open(filename);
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

bool loadProducts(std::unordered_map<std::string, float> &productList) {
    try {
        if(!std::filesystem::exists(STORAGE_FILENAME)) {
            return true;
        }
    }
    catch (std::filesystem::filesystem_error & err) {
        std::cerr << err.what() << std::endl;
        return false;
    }

    std::ifstream saveFile;
    std::string line;
    saveFile.open(STORAGE_FILENAME);
    if (saveFile.is_open()) {
        while (getline(saveFile, line)) { // grab line in file
            std::string productName;
            float price = 0;
            std::string rawPrice = "";
            std::istringstream stream(line); // turn from a string back to a stream to use getline again
            std::getline(stream, productName, '|'); // grab the product name from the stream
            if (!isValidProductName(productName)) {
                std::cout << "Invalid product record: " << line << std::endl;
                continue;
            }
            if(!getline(stream, rawPrice)){
                std::cout << "Invalid product record" << std::endl;
                continue;
            }
            
            if (!isValidPrice(rawPrice, price)){
                std::cout << "Invalid product record: " << line << std::endl;
                continue;
            }
            productList[productName] = price;
        }
        if (saveFile.bad() || (saveFile.fail() && !saveFile.eof())) {
            std::cerr << "Error while reading file." << std::endl;
            return false;
        }
        
        saveFile.close();
    }
    else {
        std::cout << "Could not open file";
        return false;
    }
    return true;
}

void autoSave(const std::unordered_map<std::string, float> &productList) {
    bool didTempSave = saveProducts(productList, TEMP_FILENAME);
    //bool didSave = saveProducts(productList, STORAGE_FILENAME);
    if (didTempSave) {
        try {
            std::filesystem::rename(TEMP_FILENAME, STORAGE_FILENAME);
            std::cout << "Auto Save Successful!" << std::endl;
        }
        catch (const std::filesystem::filesystem_error &err) {
            std::cerr << err.what() << std::endl;
            std::cout << "Auto Save Unsuccessful!" << std::endl;
        }
    }
    else {
         std::cout << "Auto Save Unsuccessful!" << std::endl;
         try {
            std::filesystem::remove(TEMP_FILENAME);
        }
        catch (const std::filesystem::filesystem_error &err) {
            std::cerr << err.what() << std::endl;
        }
    }
}

void run() {
    std::string rawInput = "";
    int userInput = 0;
    std::unordered_map<std::string, float> productList;
    if (!loadProducts(productList)) {
        return;
    }

    do {
        displayMenu();
        size_t charRead = 0;
        int bufferInput = 0;
        std::cout << "Select an option: ";
        
        if(!getline(std::cin, rawInput)){
            std::cout << "Input ended or failed. Exiting program." << std::endl;
            return;
        }
        
        try {
            if (rawInput.empty()) {
                throw std::invalid_argument("USER INPUT CANNOT BE EMPTY");
            }
            bufferInput = std::stoi(rawInput, &charRead);
            if (charRead != rawInput.size()) {
                throw std::invalid_argument("USER INPUT CANNOT INCLUDE EXTRA CHARACTERS");
            }
        }
        catch (const std::invalid_argument &err) {
           std::cout <<  "PLEASE ENTER VALID INTEGER" << std::endl << std::endl;
           continue;
        }
        catch (const std::out_of_range &err) {
            std::cout << "THE NUMBER IS TOO LARGE OR TOO SMALL" << std::endl << std::endl;
            continue;
        }
        userInput = bufferInput;
        switch (userInput) {
            case ADD_PRODUCT: {
                if (addProduct(productList)) {
                    autoSave(productList);
                }  
                break;
            }
            case VIEW_PRODUCTS: {
                newLine();
                showProducts(productList);
                break;
            }
            case DELETE_PRODUCT: {
                newLine();
                if(deleteProduct(productList)) {
                    autoSave(productList);
                }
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
    } while (userInput != EXIT);

}

int main() {
    run();
    return 0;
}