/*
Project Title: Inventory Management System with Low-Stock Alert
Student Name: [Your Name]
Register No: [Your Reg No]
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define LOW_STOCK_THRESHOLD 5
#define FILE_NAME "inventory.txt"

// --- Structure Definition ---
struct Product {
    int productID;
    char name[50];
    char category[30]; // NEW: Added category feature
    float price;
    int quantity;
};

// Global Array to hold inventory in memory
struct Product inventory[MAX_PRODUCTS];
int productCount = 0;

// --- Function Prototypes ---
void addProduct();
void updateStock();
void deleteProduct();
void searchProduct();
void filterByCategory(); // NEW
void sortInventory();    // NEW
void showLowStock();
void calculateTotalValue();
void saveToFile();
void loadFromFile();
void clearInputBuffer();
int findProductIndex(int id);
void displayAllProducts(); // Helper for sorting

// --- Main Menu ---
int main() {
    int choice;

    // Load existing data from file when program starts
    loadFromFile();

    while (1) {
        printf("\n=== INVENTORY MANAGEMENT SYSTEM ===\n");
        printf("1. Add Product\n");
        printf("2. Update Stock\n");
        printf("3. Delete Product\n");
        printf("4. Search Product by ID\n");
        printf("5. Filter by Category\n");       // NEW
        printf("6. Sort Inventory\n");           // NEW
        printf("7. Low-Stock Report\n");
        printf("8. Show Total Inventory Value\n");
        printf("9. Exit & Save\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: addProduct(); break;
            case 2: updateStock(); break;
            case 3: deleteProduct(); break;
            case 4: searchProduct(); break;
            case 5: filterByCategory(); break;
            case 6: sortInventory(); break;
            case 7: showLowStock(); break;
            case 8: calculateTotalValue(); break;
            case 9: 
                saveToFile();
                printf("\nData saved successfully. Exiting program...\n");
                exit(0);
            default:
                printf("\nInvalid choice! Please select between 1 and 9.\n");
        }
    }
    return 0;
}

// --- Utility Functions ---

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int findProductIndex(int id) {
    for (int i = 0; i < productCount; i++) {
        if (inventory[i].productID == id) {
            return i;
        }
    }
    return -1;
}

void displayAllProducts() {
    printf("\n--- Current Inventory ---\n");
    printf("%-5s | %-15s | %-15s | %-8s | %-8s\n", "ID", "Name", "Category", "Price", "Qty");
    printf("--------------------------------------------------------------\n");
    for(int i = 0; i < productCount; i++) {
        printf("%-5d | %-15s | %-15s | Rs.%-7.2f | %-8d\n", 
               inventory[i].productID, inventory[i].name, inventory[i].category, 
               inventory[i].price, inventory[i].quantity);
    }
}

// --- Core Features ---

void addProduct() {
    if (productCount >= MAX_PRODUCTS) {
        printf("\nInventory is full! Cannot add more products.\n");
        return;
    }

    struct Product newProd;
    printf("\n-- Add New Product --\n");
    
    printf("Enter Product ID (Integer): ");
    while(scanf("%d", &newProd.productID) != 1 || newProd.productID <= 0) {
        printf("Invalid ID. Enter a positive number: ");
        clearInputBuffer();
    }
    
    if (findProductIndex(newProd.productID) != -1) {
        printf("Error: Product ID %d already exists!\n", newProd.productID);
        return;
    }

    clearInputBuffer(); // Clear newline before reading strings
    printf("Enter Product Name: ");
    scanf(" %49[^\n]", newProd.name); 

    printf("Enter Category (e.g., Electronics, Grocery): ");
    scanf(" %29[^\n]", newProd.category);

    printf("Enter Price: ");
    while(scanf("%f", &newProd.price) != 1 || newProd.price < 0) {
        printf("Invalid price. Cannot be negative: ");
        clearInputBuffer();
    }

    printf("Enter Initial Quantity: ");
    while(scanf("%d", &newProd.quantity) != 1 || newProd.quantity < 0) {
        printf("Invalid quantity. Cannot be negative: ");
        clearInputBuffer();
    }

    inventory[productCount] = newProd;
    productCount++;
    printf("\nProduct added successfully!\n");
}

void updateStock() {
    int id, index, changeChoice, amount;
    
    printf("\n-- Update Stock --\n");
    printf("Enter Product ID to update: ");
    scanf("%d", &id);

    index = findProductIndex(id);
    if (index == -1) {
        printf("Product not found!\n");
        return;
    }

    printf("Current Quantity of '%s': %d\n", inventory[index].name, inventory[index].quantity);
    printf("1. Add Stock (Purchase)\n2. Reduce Stock (Sale)\nChoice: ");
    scanf("%d", &changeChoice);

    printf("Enter amount: ");
    scanf("%d", &amount);

    if (amount <= 0) {
        printf("Amount must be greater than 0.\n");
        return;
    }

    if (changeChoice == 1) {
        inventory[index].quantity += amount;
        printf("Stock updated! New Quantity: %d\n", inventory[index].quantity);
    } else if (changeChoice == 2) {
        if (amount > inventory[index].quantity) {
            printf("Error: Not enough stock to sell!\n");
        } else {
            inventory[index].quantity -= amount;
            printf("Stock updated! New Quantity: %d\n", inventory[index].quantity);
        }
    } else {
        printf("Invalid choice.\n");
    }
}

void deleteProduct() {
    int id, index;
    
    printf("\n-- Delete Product --\n");
    printf("Enter Product ID to delete: ");
    scanf("%d", &id);

    index = findProductIndex(id);
    if (index == -1) {
        printf("Product not found!\n");
        return;
    }

    for (int i = index; i < productCount - 1; i++) {
        inventory[i] = inventory[i + 1];
    }
    productCount--;
    printf("Product deleted successfully.\n");
}

void searchProduct() {
    int id, index;
    
    printf("\n-- Search Product --\n");
    printf("Enter Product ID to search: ");
    scanf("%d", &id);

    index = findProductIndex(id);
    if (index == -1) {
        printf("Product not found.\n");
    } else {
        printf("\nProduct Found:\n");
        printf("ID: %d | Name: %s | Category: %s | Price: Rs.%.2f | Qty: %d\n", 
               inventory[index].productID, inventory[index].name, 
               inventory[index].category, inventory[index].price, 
               inventory[index].quantity);
    }
}

// NEW: Filter by Category Function
void filterByCategory() {
    if (productCount == 0) {
        printf("\nInventory is empty.\n");
        return;
    }

    char searchCat[30];
    int found = 0;

    printf("\n-- Filter by Category --\n");
    printf("Enter category name: ");
    clearInputBuffer();
    scanf(" %29[^\n]", searchCat);

    printf("\n--- Results for Category: '%s' ---\n", searchCat);
    printf("%-5s | %-15s | %-8s | %-8s\n", "ID", "Name", "Price", "Qty");
    printf("--------------------------------------------------\n");
    
    for (int i = 0; i < productCount; i++) {
        // strcasecmp allows for case-insensitive comparison, but standard C uses strcmp.
        // We will use standard strcmp to ensure compatibility with all compilers.
        if (strcmp(inventory[i].category, searchCat) == 0) {
            printf("%-5d | %-15s | Rs.%-7.2f | %-8d\n", 
                   inventory[i].productID, inventory[i].name, 
                   inventory[i].price, inventory[i].quantity);
            found = 1;
        }
    }
    
    if (!found) {
        printf("No products found in this category. (Note: Search is case-sensitive)\n");
    }
}

// NEW: Sort Inventory Function (Using Bubble Sort)
void sortInventory() {
    if (productCount < 2) {
        printf("\nNot enough products to sort.\n");
        if (productCount == 1) displayAllProducts();
        return;
    }

    int sortChoice;
    printf("\n-- Sort Inventory --\n");
    printf("1. Sort by Price (Low to High)\n");
    printf("2. Sort by Quantity (Low to High)\n");
    printf("Enter choice: ");
    scanf("%d", &sortChoice);

    if (sortChoice != 1 && sortChoice != 2) {
        printf("Invalid choice.\n");
        return;
    }

    // Bubble Sort Algorithm
    for (int i = 0; i < productCount - 1; i++) {
        for (int j = 0; j < productCount - i - 1; j++) {
            int swapNeeded = 0;
            
            if (sortChoice == 1 && inventory[j].price > inventory[j+1].price) {
                swapNeeded = 1;
            } else if (sortChoice == 2 && inventory[j].quantity > inventory[j+1].quantity) {
                swapNeeded = 1;
            }

            if (swapNeeded) {
                struct Product temp = inventory[j];
                inventory[j] = inventory[j+1];
                inventory[j+1] = temp;
            }
        }
    }
    
    printf("\nInventory sorted successfully!\n");
    displayAllProducts();
}

void showLowStock() {
    int found = 0;
    printf("\n-- Low-Stock Alert (Threshold: %d) --\n", LOW_STOCK_THRESHOLD);
    
    for (int i = 0; i < productCount; i++) {
        if (inventory[i].quantity < LOW_STOCK_THRESHOLD) {
            printf("ID: %d | Name: %s (%s) | Current Stock: %d\n", 
                   inventory[i].productID, inventory[i].name, 
                   inventory[i].category, inventory[i].quantity);
            found = 1;
        }
    }
    if (!found) {
        printf("All products have sufficient stock.\n");
    }
}

void calculateTotalValue() {
    float totalValue = 0;
    
    for (int i = 0; i < productCount; i++) {
        totalValue += (inventory[i].price * inventory[i].quantity);
    }
    
    printf("\n-- Total Inventory Value --\n");
    printf("Total Value: Rs.%.2f\n", totalValue);
}

// --- File Handling ---

void saveToFile() {
    FILE *file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        printf("Error: Could not open file to save data.\n");
        return;
    }

    for (int i = 0; i < productCount; i++) {
        // Now writing 5 pieces of data including category
        fprintf(file, "%d;%s;%s;%.2f;%d\n", 
                inventory[i].productID, inventory[i].name, 
                inventory[i].category, inventory[i].price, 
                inventory[i].quantity);
    }
    
    fclose(file);
}

void loadFromFile() {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        return; // File doesn't exist yet
    }

    productCount = 0;
    // Reading 5 pieces of data
    while (fscanf(file, "%d;%49[^;];%29[^;];%f;%d\n", 
           &inventory[productCount].productID, 
           inventory[productCount].name, 
           inventory[productCount].category,
           &inventory[productCount].price, 
           &inventory[productCount].quantity) == 5) {
        productCount++;
    }
    
    fclose(file);
    printf("-> Loaded %d products from file.\n", productCount);
}