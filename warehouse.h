#ifndef WAREHOUSE_H
#define WAREHOUSE_H
#define MAX_NAME 64
#define MAX_DESC 128

typedef struct Warehouse {
    int id; char name[MAX_NAME]; char address[MAX_DESC]; struct Warehouse *next;
} Warehouse;
extern Warehouse *warehouses_head;

int warehouses_get_next_id(void);
void warehouses_append(Warehouse w);
Warehouse *find_warehouse_by_id(int id);

void create_warehouse(void);
void list_warehouses(void);
void free_warehouses(void);

#endif
