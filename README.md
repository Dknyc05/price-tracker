# Price Tracker

A command-line price tracker written in C++17. The application allows users to manually add, update, view, and delete products and automatically saves their latest prices to a local file.

This project was created to practice C++ fundamentals, STL containers, input validation, file I/O, exception handling, and software reliability.

## Features

- Add products with a name and price.
- Update the price of an existing product by entering the same name.
- View all tracked products.
- Delete products by name.
- Automatically load saved products at startup.
- Automatically save after successful additions, updates, and deletions.
- Reject empty or whitespace-only product names, invalid menu choices, malformed numeric input, and nonpositive prices.
- Skip malformed storage records without stopping the entire load.
- Exit gracefully when terminal input ends.
- Write to a temporary file before replacing the main storage file to reduce the risk of data loss during ordinary write failures.

## Requirements

- A C++17-compatible compiler, such as GCC or Clang.
- A terminal.
- Read and write access to the working directory.

No third-party libraries are required.

## Build and Run

Clone the repository:

```bash
git clone https://github.com/Dknyc05/price-tracker.git
cd price-tracker
```

Compile:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o main
```

Run:

```bash
./main
```

On macOS, the `g++` command may invoke Apple Clang. Use the C++17 flag with either compiler.

## Usage

The application displays the following menu:

```text
==== PRICE TRACKER ====
 1. Add Product
 2. View products
 3. Delete products
 4. Exit
```

1. **Add Product:** Enter a product name and a positive price. Enter the same name again to update its existing price.
2. **View Products:** Display all products and their latest prices. An empty list produces a message instead.
3. **Delete Products:** Display existing products and enter the exact name of the product to remove.
4. **Exit:** Close the application. Successful mutations are automatically saved, so no manual save is required.

Example:

```text
Select an option: 1
==== ADD PRODUCT ====
Product Name: Apple Watch
Product Price: 249.99
Product Added Successfully!
Auto Save Successful!
```

Product names may contain spaces, but they cannot be empty, contain only whitespace, or contain the pipe character (`|`). Names are case-sensitive. Prices must be greater than zero; trailing characters, including trailing whitespace, are rejected during numeric conversion. Leading whitespace is accepted by the numeric conversion functions.

## Data Storage

The application stores the most recent price for each product in a:

```cpp
std::unordered_map<std::string, float>
```

The product name is the key and the price is the value. Products are unique by exact name, and the map does not guarantee display order.

Data is saved to `example.txt` in the current working directory using one record per line:

```text
Apple Watch|249.99
TV|180
Electric Scooter|350
```

During autosave, the program writes the complete map to `example.tmp`. After successful writing and closing, it renames the temporary file to `example.txt`. If writing or replacement fails, the application reports that autosave was unsuccessful.

On startup, a missing storage file is treated as an empty product list. A filesystem or unexpected read failure stops the application before it can overwrite existing data. Malformed records are reported and skipped.

`example.txt` and `example.tmp` are runtime files and should be ignored by Git, along with compiled executables.

## Implementation Overview

| Function | Responsibility |
| --- | --- |
| `run()` | Load data, validate menu input, and dispatch user actions. |
| `displayMenu()` | Display available menu options. |
| `addProduct()` | Read, validate, and insert or update a product. |
| `showProducts()` | Display the current product list. |
| `deleteProduct()` | Remove a product and report operation success. |
| `isValidProductName()` | Validate a product name. |
| `isValidPrice()` | Parse and validate a price without changing the output on failure. |
| `loadProducts()` | Load and validate stored records and detect read errors. |
| `saveProducts()` | Write the map to a specified file and check writing and closing errors. |
| `autoSave()` | Save to a temporary file and replace the main storage file. |

## Testing

The V0.4 implementation was compiled with C++17 using GCC on Linux with `-Wall -Wextra -Wpedantic`. A temporary test harness passed **24 of 24 core acceptance tests**, including:

- Adding, updating, deleting, and reloading products.
- Loading missing, empty, and malformed storage files.
- Rejecting invalid menu selections, names, and prices.
- Handling EOF at the menu and during product operations.
- Avoiding saves after unsuccessful deletions and incomplete operations.
- Handling filesystem queries, failed reads, temporary file opening and writing failures, and failed renaming.
- Saving and reloading 100 products.
- Preserving a completed autosave when the process is terminated before selecting Exit.

The test harness is not included in the repository; these results refer to the reviewed V0.4 source. Verify the build and behavior on your own platform before release.

## Known Limitations

- Prices are manually entered. There is no live API integration or automatic price retrieval yet.
- Only the latest price is retained; there is no price history.
- Prices use floating-point values. Default output precision can round larger or highly precise prices during persistence.
- NaN and positive infinity are not currently rejected by price validation.
- A failed autosave leaves the changes in memory, but there is no explicit retry or unsaved-changes prompt when exiting.
- Malformed records are skipped and may be lost when the file is next successfully saved.
- The temporary-file approach assumes a trusted working directory and a single running instance. Concurrent processes, pre-existing symbolic links, and abrupt power loss are not fully protected against.

## Development Roadmap

| Version | Scope |
| --- | --- |
| V0.1 | Menu navigation and console input. |
| V0.2 | In-memory product management. |
| V0.3 | Persistent file storage and autosaving. |
| V0.4 | Strict input validation, exception handling, and safer file operations. |
| V1.0 | First standalone manual price tracker release, including documentation and final testing. |
| V2.0 (planned) | HTTP requests, product pricing APIs, price history, and price-drop detection. |
| V3.0 (planned) | Modular architecture, CMake, automated tests, and database storage. |
| V4.0 (planned) | AI-assisted price tracking and tool integration. |

Future milestones are planned features, not capabilities of the current release.
