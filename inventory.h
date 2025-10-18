#ifndef INVENTORY_H
#define INVENTORY_H

typedef struct InventoryRecord {
    int id, product_id, warehouse_id, quantity;
    struct InventoryRecord *next;
} InventoryRecord;
extern InventoryRecord *inventory_head;

int inventory_get_next_id(void);
void inventory_append(InventoryRecord i);
InventoryRecord *find_inventory_record(int product_id, int warehouse_id);

void receive_goods(void);
void pick_and_dispatch(void);
void free_inventory(void);

#endif
