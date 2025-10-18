#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "inventory.h"
#include "product.h"
#include "warehouse.h"

InventoryRecord *inventory_head=NULL;
int inventory_get_next_id(void){int max=0;for(InventoryRecord *i=inventory_head;i;i=i->next)if(i->id>max)max=i->id;return max+1;}
void inventory_append(InventoryRecord i){
    InventoryRecord *new_node=malloc(sizeof(InventoryRecord));
    if(!new_node){perror("malloc");exit(1);}
    *new_node=i;new_node->next=NULL;
    if(!inventory_head)inventory_head=new_node;
    else{InventoryRecord *cur=inventory_head;while(cur->next)cur=cur->next;cur->next=new_node;}
}
InventoryRecord *find_inventory_record(int product_id,int warehouse_id){for(InventoryRecord *i=inventory_head;i;i=i->next)if(i->product_id==product_id&&i->warehouse_id==warehouse_id)return i;return NULL;}
void receive_goods(void){
    printf("\n--- RECEIVE GOODS ---\n");
    list_products();
    printf("Enter product id to receive: ");
    int pid;scanf("%d",&pid);while(getchar()!='\n');
    if(!product_exists(pid)){printf("Invalid product id\n");return;}
    printf("Enter quantity received: ");
    int qty;scanf("%d",&qty);while(getchar()!='\n');
    if(qty<=0){printf("Quantity must be >0\n");return;}
    list_warehouses();
    printf("Enter warehouse id: ");
    int wid;scanf("%d",&wid);while(getchar()!='\n');
    Warehouse *w=find_warehouse_by_id(wid);
    if(!w){printf("Invalid warehouse id\n");return;}
    InventoryRecord *rec=find_inventory_record(pid,wid);
    if(rec)rec->quantity+=qty;
    else{
        InventoryRecord ir;memset(&ir,0,sizeof(ir));ir.id=inventory_get_next_id();ir.product_id=pid;ir.warehouse_id=wid;ir.quantity=qty;
        inventory_append(ir);
    }
    printf("Received %d units of product %d in warehouse %d\n",qty,pid,wid);
}
void pick_and_dispatch(void){
    printf("\n--- PICK & DISPATCH ---\n");
    list_products();
    printf("Enter product id to dispatch: ");
    int pid;scanf("%d",&pid);while(getchar()!='\n');
    if(!product_exists(pid)){printf("Invalid product id\n");return;}
    printf("Enter quantity to dispatch: ");
    int qty;scanf("%d",&qty);while(getchar()!='\n');
    if(qty<=0){printf("Must dispatch >0\n");return;}
    list_warehouses();
    printf("Enter warehouse id: ");
    int wid;scanf("%d",&wid);while(getchar()!='\n');
    InventoryRecord *rec=find_inventory_record(pid,wid);
    if(!rec||rec->quantity<qty){printf("Not enough stock\n");return;}
    rec->quantity-=qty;
    printf("Dispatched %d units of product %d from warehouse %d\n",qty,pid,wid);
}
void free_inventory(void){while(inventory_head){InventoryRecord *tmp=inventory_head;inventory_head=inventory_head->next;free(tmp);}}
