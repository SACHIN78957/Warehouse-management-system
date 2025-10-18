#include <stdio.h>
#include "product.h"
#include "warehouse.h"
#include "inventory.h"
#include "utils.h"

void show_menu(void) {
    printf("\n=== Simple WMS Menu ===\n");
    printf("1. Create product\n");
    printf("2. List products\n");
    printf("3. Create warehouse\n");
    printf("4. List warehouses\n");
    printf("5. Receive goods\n");
    printf("6. Pick & Dispatch\n");
    printf("0. Exit\n");
    printf("Choose: ");
}

int main() {
    int opt;
    while (1) {
        show_menu();
        if (scanf("%d", &opt) != 1) {
            while(getchar()!='\n');
            continue;
        }
        while(getchar()!='\n');
        switch(opt) {
            case 1: create_product(); break;
            case 2: list_products(); break;
            case 3: create_warehouse(); break;
            case 4: list_warehouses(); break;
            case 5: receive_goods(); break;
            case 6: pick_and_dispatch(); break;
            case 0: free_products(); free_warehouses(); free_inventory(); printf("Bye\n"); return 0;
            default: printf("Invalid option\n"); break;
        }
        pause_and_clear();
    }
    return 0;
}
