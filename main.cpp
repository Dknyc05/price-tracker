#include <iostream>
#include <string>
#include <limits>
#include <unordered_map>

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

    std::unordered_map<std::string, float>::iterator key = productList.find(productName);

    if (key != productList.end()) { // product is in the list so we can delete
        productList.erase(key);
        std::cout << "Product Deleted Successfully!" << std::endl;
    }
    else {
        std::cout << "Product Not Found" << std::endl;
    }
    return;
}

void run() {
    int userInput = 0;
    std::unordered_map<std::string, float> productList;
    //  = {
    //     {"Christmas Tree", 40},
    //     {"Electric Scooter", 250},
    //     {"TV", 200}
    // };

    while (userInput != 4) {
        displayMenu();
        std::cout << "Select an option: ";
        if (!(std::cin >> userInput)) {
            std::cout << "PLEASE ENTER A VALID OPTION" << std::endl;
            clearBuffer();
            newLine();
            continue;
        }

        switch (userInput) {
            case 1: {
                addProduct(productList);
                break;
            }
            case 2: {
                newLine();
                showProducts(productList);
                break;
            }
            case 3: {
                newLine();
                deleteProduct(productList);
                break;

            }
            case 4: {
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