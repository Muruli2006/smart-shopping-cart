#include <stdio.h>
#include <string.h>
#include "product.h"

void menu() {
    while (1) {
        printf("\n==== Smart Shopping Cart ====\n");
        printf("1. Add product\n");
        printf("2. Remove product\n");
        printf("3. Search product by ID\n");
        printf("4. Search product by name\n");
        printf("5. Update quantity\n");
        printf("6. Display cart (order added)\n");
        printf("7. Display cart sorted by price\n");
        printf("8. Display cart sorted by name\n");
        printf("9. Display cart sorted by quantity\n");
        printf("10. Calculate total cost\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        int choice, id, quantity;
        char name[50];
        float price, discount;
        Product* p = NULL;

        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                printf("Enter Product ID: ");
                scanf("%d", &id);
                getchar();

                printf("Enter Product Name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;

                printf("Enter Price: ");
                scanf("%f", &price);

                printf("Enter Quantity: ");
                scanf("%d", &quantity);

                printf("Enter Discount (%%): ");
                scanf("%f", &discount);

                add_product(id, name, price, quantity, discount);
                break;

            case 2:
                printf("Enter ID to remove: ");
                scanf("%d", &id);
                remove_product(id);
                break;

            case 3:
                printf("Enter ID to search: ");
                scanf("%d", &id);
                p = search_by_id(id);
                if (p) print_product(p);
                else printf("Product not found.\n");
                break;

            case 4:
                printf("Enter name to search: ");
                getchar();
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;
                p = search_by_name(name);
                if (p) print_product(p);
                else printf("Product not found.\n");
                break;

            case 5:
                printf("Enter product ID: ");
                scanf("%d", &id);
                printf("Enter new quantity: ");
                scanf("%d", &quantity);
                update_quantity(id, quantity);
                break;

            case 6:
                display_cart();
                break;

            case 7:
                sort_and_display(1);
                break;

            case 8:
                sort_and_display(2);
                break;

            case 9:
                sort_and_display(3);
                break;

            case 10:
                calculate_total();
                break;

            case 0:
                printf("Thank you! Exiting.\n");
                return;

            default:
                printf("Invalid choice.\