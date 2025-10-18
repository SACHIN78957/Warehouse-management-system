#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "product.h"

Product *products_head = NULL;
int products_get_next_id(void) {
    int max = 0;
    for(Product *p=products_head;p;p=p->next) if(p->id>max)max=p->id;
    return max+1;
}
void products_append(Product p) {
    Product *new_node=malloc(sizeof(Product));
    if(!new_node){perror("malloc");exit(1);}
    *new_node=p;
    new_node->next=NULL;
    if(!products_head)products_head=new_node;
    else {Product *cur=products_head; while(cur->next)cur=cur->next;cur->next=new_node;}
}
int product_exists(int id) {for(Product *p=products_head;p;p=p->next)if(p->id==id)return 1;return 0;}
Product *find_product_by_id(int id){for(Product *p=products_head;p;p=p->next)if(p->id==id)return p;return NULL;}
void create_product(void) {
    Product p; memset(&p,0,sizeof(Product));
    p.id=products_get_next_id();
    printf("Enter SKU: ");fgets(p.sku,MAX_NAME,stdin);p.sku[strcspn(p.sku,"\n")]=0;
    printf("Enter Product name: ");fgets(p.name,MAX_NAME,stdin);p.name[strcspn(p.name,"\n")]=0;
    printf("Enter description: ");fgets(p.description,MAX_DESC,stdin);p.description[strcspn(p.description,"\n")]=0;
    products_append(p);
    printf("Product created with id %d\n",p.id);
}
void list_products(void) {
    printf("\n--- PRODUCTS ---\n");
    for(Product *p=products_head;p;p=p->next)
        printf("ID:%d | SKU:%s | Name:%s | Desc:%s\n",p->id,p->sku,p->name,p->description);
}
void free_products(void) {while(products_head){Product *tmp=products_head;products_head=products_head->next;free(tmp);}}
