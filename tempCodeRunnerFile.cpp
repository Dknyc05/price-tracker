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