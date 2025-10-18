#ifndef PRODUCT_H
#define PRODUCT_H
#define MAX_NAME 64
#define MAX_DESC 128

typedef struct Product {
    int id; char sku[MAX_NAME]; char name[MAX_NAME]; char description[MAX_DESC];
    struct Product *next;
} Product;
extern Product *products_head;

int products_get_next_id(void);
void products_append(Product p);
int product_exists(int id);
Product *find_product_by_id(int id);

void create_product(void);
void list_products(void);
void free_products(void);

#endif
