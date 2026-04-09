#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "product.h"

Product* hash_table[TABLE_SIZE] = {NULL};
Product* cart_head = NULL;

int hash(int id) {
    return id % TABLE_SIZE;
}

Product* search_by_id(int id) {
    int h = hash(id);
    Product* curr = hash_table[h];
    while (curr) {
        if (curr->id == id) return curr;
        curr = curr->hash_next;
    }
    return NULL;
}

Product* search_by_name(const char* name) {
    Product* curr = cart_head;
    while (curr) {
        if (strcmp(curr->name, name) == 0) return curr;
        curr = curr->next;
    }
    return NULL;
}

void add_product(int id, const char* name, float price, int quantity, float discount) {
    if (search_by_id(id)) {
        printf("Product ID already exists! Use update instead.\n");
        return;
    }
    Product* new_prod = (Product*)malloc(sizeof(Product));
    new_prod->id = id;
    strcpy(new_prod->name, name);
    new_prod->price = price;
    new_prod->quantity = quantity;
    new_prod->discount = discount;
    new_prod->next = NULL;
    new_prod->hash_next = NULL;

    int h = hash(id);
    new_prod->hash_next = hash_table[h];
    hash_table[h] = new_prod;

    if (!cart_head) cart_head = new_prod;
    else {
        Product* curr = cart_head;
        while (curr->next) curr = curr->next;
        curr->next = new_prod;
    }
    printf("Product added successfully.\n");
}

void remove_product(int id) {
    int h = hash(id);
    Product *curr = hash_table[h], *prev = NULL;
    while (curr) {
        if (curr->id == id) break;
        prev = curr;
        curr = curr->hash_next;
    }
    if (!curr) {
        printf("Product not found.\n");
        return;
    }
    if (!prev) hash_table[h] = curr->hash_next;
    else prev->hash_next = curr->hash_next;

    Product *curr_l = cart_head, *prev_l = NULL;
    while (curr_l) {
        if (curr_l->id == id) break;
        prev_l = curr_l;
        curr_l = curr_l->next;
    }
    if (!prev_l) cart_head = curr_l->next;
    else prev_l->next = curr_l->next;

    free(curr_l);
    printf("Product removed from cart.\n");
}

void update_quantity(int id, int quantity) {
    Product* prod = search_by_id(id);
    if (!prod) {
        printf("Product not found!\n");
        return;
    }
    prod->quantity = quantity;
    printf("Quantity updated.\n");
}

void calculate_total() {
    float total = 0.0;
    Product* curr = cart_head;
    while (curr) {
        total += curr->price * curr->quantity * (1 - curr->discount / 100.0);
        curr = curr->next;
    }
    printf("Total cost (with discounts): %.2f\n", total);
}

void print_product(Product* p) {
    printf("ID: %d Name: %s Price: %.2f Quantity: %d Discount: %.1f%%\n",
        p->id, p->name, p->price, p->quantity, p->discount);
}

void display_cart() {
    Product* curr = cart_head;
    if (!curr) {
        printf("Cart is empty.\n");
        return;
    }
    printf("Cart items (order of addition):\n");
    while (curr) {
        print_product(curr);
        curr = curr->next;
    }
}

int cart_size() {
    int count = 0;
    Product* curr = cart_head;
    while (curr) {
        count++;
        curr = curr->next;
    }
    return count;
}

void sort_and_display(int mode) {
    int size = cart_size();
    if (size == 0) {
        printf("Cart is empty.\n");
        return;
    }
    Product** arr = (Product**)malloc(size * sizeof(Product*));
    Product* curr = cart_head;
    for (int i = 0; i < size; i++) {
        arr[i] = curr;
        curr = curr->next;
    }

    for (int i = 0; i < size - 1; i++)
        for (int j = 0; j < size - i - 1; j++) {
            int swap = 0;
            if (mode == 1 && arr[j]->price > arr[j+1]->price) swap = 1;
            if (mode == 2 && strcmp(arr[j]->name, arr[j+1]->name) > 0) swap = 1;
            if (mode == 3 && arr[j]->quantity > arr[j+1]->quantity) swap = 1;
            if (swap) {
                Product* temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }

    printf("Sorted Cart:\n");
    for (int i = 0; i < size; i++) {
        print_product(arr[i]);
    }
    free(arr);
}