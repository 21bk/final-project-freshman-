#ifndef STORE_H
#define STORE_H
typedef struct batch{
    int id;
    int quantity;
    int cost;
    struct batch* next;
} Batch;
typedef struct product{
    char pid[20];
    char name[50];
    int price;
    Batch* batches;
    struct  product* next;
} Product;
typedef struct {
    int active;    
    char pid_a[20];  
    int min_qty;     
    char pid_b[20];  
    int percent;     
} Promo;
typedef struct cart_item {
    char pid[20];
    int quantity;
    struct cart_item* next;
} CartItem;

typedef struct cart {
    char cid[20];
    CartItem* items;
    struct cart* next;
} Cart;
//原本沒有打prototype這樣在執行的時候會出錯
//下面的部分是function prototype
void import_stock(const char* filename);
void set_price(const char* pid, int price);
Batch* create_batch(int id, int quantity, int cost);
Product* create_product(char* pid, char* name, int prices);
void add_batch(char *pid, char *name, int qty, int cost);
Product* find_product_location(char* pid);
void query_product(char* pid);
void print_report(void);
void free_all_memory(void);
void set_promo(char* pid_a, int min_qty, char* pid_b, int percent);
void create_cart(char* cid);
void add_to_cart(char* cid, char* pid, int qty);
void checkout_cart(char* cid);
void save_data(const char* filename);
void load_data(const char* filename);
#endif