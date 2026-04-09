#ifndef PRODUCT_H
#define PRODUCT_H

#define TABLE_SIZE 10

typedef struct Product {
    int id;
    char name[50];
    float price;
    int quantity;
    float discount;
    struct Product *next;
    struct Product *hash_next;
} Product;

extern Product* hash_table[TABLE_SIZE];
extern Product* cart_head;

// Hash and search
int hash(int id);
Product* search_by_id(int id);
Product* search_by_name(const char* name);

// Core operations
void add_product(int id, const char* name, float price, int quantity, float discount);
void remove_product(int id);
void update_quantity(int id, int quantity);

// Display and cost
void display_cart();
void calculate_total();
void sort_and_display(int mode);

// Utility
int cart_size();
void print_product(Product* p);

#endif