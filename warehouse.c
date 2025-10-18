#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "warehouse.h"

Warehouse *warehouses_head=NULL;
int warehouses_get_next_id(void){int max=0;for(Warehouse *w=warehouses_head;w;w=w->next)if(w->id>max)max=w->id;return max+1;}
void warehouses_append(Warehouse w) {
    Warehouse *new_node=malloc(sizeof(Warehouse));
    if(!new_node){perror("malloc");exit(1);}
    *new_node=w;
    new_node->next=NULL;
    if(!warehouses_head)warehouses_head=new_node;
    else {Warehouse *cur=warehouses_head;while(cur->next)cur=cur->next;cur->next=new_node;}
}
Warehouse *find_warehouse_by_id(int id){for(Warehouse *w=warehouses_head;w;w=w->next)if(w->id==id)return w;return NULL;}
void create_warehouse(void) {
    Warehouse w; memset(&w,0,sizeof(Warehouse));
    w.id=warehouses_get_next_id();
    printf("Enter warehouse name: ");fgets(w.name,MAX_NAME,stdin);w.name[strcspn(w.name,"\n")]=0;
    printf("Enter address: ");fgets(w.address,MAX_DESC,stdin);w.address[strcspn(w.address,"\n")]=0;
    warehouses_append(w);
    printf("Warehouse created with id %d\n",w.id);
}
void list_warehouses(void) {
    printf("\n--- WAREHOUSES ---\n");
    for(Warehouse *w=warehouses_head;w;w=w->next)
        printf("ID:%d | Name:%s | Address:%s\n",w->id,w->name,w->address);
}
void free_warehouses(void){while(warehouses_head){Warehouse *tmp=warehouses_head;warehouses_head=warehouses_head->next;free(tmp);}}
