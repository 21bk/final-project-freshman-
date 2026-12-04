#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "store.h"
Product* head_product = NULL;
Promo current_promo = {0, "", 0, "", 0};
Cart* head_cart = NULL;
int batch_id = 1;
int total_revenue = 0;
int total_cogs = 0;
int total_gift_cost = 0;
Batch* create_batch(int id, int quantity, int cost){
    Batch* new = (Batch*)malloc(sizeof(Batch));
    new->id = id;
    new->quantity = quantity;
    new->cost = cost;
    new->next = NULL;
    return new;
}

Product* create_product(char* pid, char* name, int prices){
    Product* new = (Product*)malloc(sizeof(Product));
    strcpy(new->pid, pid);
    strcpy(new->name, name);
    new->price = prices;
    new->batches = NULL;
    new->next = NULL;
    return new;
}

void add_batch(char *pid, char *name, int qty, int cost){
    Product* curr = head_product;
    Product* prev = NULL;
    while(curr != NULL && strcmp(curr->pid, pid) < 0){
        prev = curr;
        curr = curr->next;
    }
    Product* target_product = NULL;
    if(curr != NULL && strcmp(curr->pid, pid) == 0){
        target_product = curr;
    } else {
        target_product = create_product(pid, name, -1);
        target_product->next = curr;
        if(prev == NULL){
            head_product = target_product;
        } else {
            prev->next = target_product;
        }
    }
    Batch* new = create_batch(batch_id, qty, cost);
    batch_id++;
    if(target_product->batches == NULL){
        target_product->batches = new;
    }else{
        Batch* process = target_product->batches;
        while(process->next != NULL){
            process = process->next;
        }
        process->next = new;
    }
}

Product* find_product_location(char* pid){
    Product* curr = head_product;
    while(curr != NULL){
        if(strcmp(curr->pid, pid) == 0){
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

void import_stock(const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("ERR FILE_OPEN\n");
        return;
    }
    char line[512];
    int batch_count = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0'; 
        if (strlen(line) == 0) continue;
        char* ptr = line;
        char pid[20];
        char name[50];
        int quantity, cost;
        char* location = strstr(ptr, "###");
        if (location == NULL) continue;
        *location = '\0';
        strcpy(pid, ptr);
        ptr = location + 3;
        location = strstr(ptr, "@@@");
        if (location == NULL) continue;
        *location = '\0';
        strcpy(name, ptr);
        ptr = location + 3;
        location = strstr(ptr, "&&&");
        if (location == NULL) continue;
        *location = '\0';
        quantity = atoi(ptr);
        ptr = location + 3;
        cost = atoi(ptr); 
        add_batch(pid, name, quantity, cost);
        batch_count++;
    }
    fclose(fp);
    printf("OK IMPORT %d\n", batch_count);
}

void set_price(const char* pid, int price) {
    Product* ans = find_product_location((char*)pid);
    if (ans == NULL) {
        printf("ERR NO_PRODUCT\n");
    } else {
        ans->price = price;
        printf("OK PRICE %s %d\n", pid, price);
    }
}

void query_product(char* pid){
    Product* p = find_product_location(pid);
    if(p == NULL){
        printf("ERR NO_PRODUCT\n");
        return;
    }

    int total_stock = 0;
    for(Batch* b = p->batches; b != NULL; b = b->next){
        total_stock += b->quantity;
    }

    if(p->price == -1){
        printf("QUERY %s %s price=none stock=%d\n", p->pid, p->name, total_stock);
    } else {
        printf("QUERY %s %s price=%d stock=%d\n", p->pid, p->name, p->price, total_stock);
    }

    for(Batch* b = p->batches; b != NULL; b = b->next){
        printf("  #%d qty=%d cost=%d\n", b->id, b->quantity, b->cost);
    }
}

void print_report(void){
    printf("REPORT\n");
    for(Product* p = head_product; p != NULL; p = p->next){
        int stock = 0;
        int value = 0;
        for(Batch* b = p->batches; b != NULL; b = b->next){
            stock += b->quantity;
            value += b->quantity * b->cost;
        }
        if(stock > 0){
            printf("  %s stock=%d value=%d\n", p->pid, stock, value);
        }
    }
    int profit = total_revenue - total_cogs - total_gift_cost;
    printf("REVENUE %d\n", total_revenue);
    printf("COGS %d\n", total_cogs);
    printf("GIFTCOST %d\n", total_gift_cost);
    printf("PROFIT %d\n", profit);
}

void free_all_memory(void){
    Product* curr_p = head_product;
    while(curr_p != NULL){
        Product* next_p = curr_p->next;
        Batch* curr_b = curr_p->batches;
        while(curr_b != NULL){
            Batch* next_b = curr_b->next;
            free(curr_b);
            curr_b = next_b;
        }
        free(curr_p);
        curr_p = next_p;
    }
    head_product = NULL;
    
    Cart* curr_c = head_cart;
    while (curr_c != NULL) {
        Cart* next_c = curr_c->next;
        CartItem* curr_i = curr_c->items;
        while (curr_i != NULL) {
            CartItem* next_i = curr_i->next;
            free(curr_i);
            curr_i = next_i;
        }
        free(curr_c);
        curr_c = next_c;
    }
    head_cart = NULL;
}

void set_promo(char* pid_a, int min_qty, char* pid_b, int percent) {
    current_promo.active = 1;
    strcpy(current_promo.pid_a, pid_a);
    current_promo.min_qty = min_qty;
    strcpy(current_promo.pid_b, pid_b);
    current_promo.percent = percent;
    printf("OK PROMO\n");
}

static Cart* find_cart(char* cid) {
    Cart* curr = head_cart;
    while (curr != NULL) {
        if (strcmp(curr->cid, cid) == 0) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

void create_cart(char* cid) {
    Cart* new_cart = (Cart*)malloc(sizeof(Cart));
    strcpy(new_cart->cid, cid);
    new_cart->items = NULL;
    new_cart->next = head_cart;
    head_cart = new_cart;
    printf("OK CART %s\n", cid);
}

void add_to_cart(char* cid, char* pid, int qty) {
    Cart* target_cart = find_cart(cid);
    if (target_cart == NULL) {
        printf("ERR NO_CART\n");
        return;
    }
    if (find_product_location(pid) == NULL) {
        printf("ERR NO_PRODUCT\n");
        return;
    }
    CartItem* curr = target_cart->items;
    CartItem* prev = NULL;
    while (curr != NULL && strcmp(curr->pid, pid) < 0) {
        prev = curr;
        curr = curr->next;
    }
    int total_qty = 0;
    if (curr != NULL && strcmp(curr->pid, pid) == 0) {
        curr->quantity += qty;
        total_qty = curr->quantity;
    } else {
        CartItem* new_item = (CartItem*)malloc(sizeof(CartItem));
        strcpy(new_item->pid, pid);
        new_item->quantity = qty;
        new_item->next = curr;

        if (prev == NULL) {
            target_cart->items = new_item;
        } else {
            prev->next = new_item;
        }
        total_qty = qty;
    }
    printf("OK ADD %s %s %d\n", cid, pid, total_qty);
}

static void close_cart(char* cid) {
    Cart* curr = head_cart;
    Cart* prev = NULL;
    while (curr != NULL) {
        if (strcmp(curr->cid, cid) == 0) {
            if (prev == NULL) {
                head_cart = curr->next;
            } else {
                prev->next = curr->next;
            }
            CartItem* item = curr->items;
            while (item != NULL) {
                CartItem* next_item = item->next;
                free(item);
                item = next_item;
            }
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

static int consume_fifo(Product* p, int qty_needed) {
    int cost = 0;
    while (qty_needed > 0 && p->batches != NULL) {
        Batch* b = p->batches;
        if (b->quantity <= qty_needed) {
            cost += b->quantity * b->cost;
            qty_needed -= b->quantity;
            p->batches = b->next;
            free(b);
        } else {
            cost += qty_needed * b->cost;
            b->quantity -= qty_needed;
            qty_needed = 0;
        }
    }
    return cost;
}

void checkout_cart(char* cid) {
    Cart* target_cart = find_cart(cid);
    if (target_cart == NULL) {
        printf("ERR NO_CART\n");
        return;
    }
    for (CartItem* item = target_cart->items; item != NULL; item = item->next) {
        Product* p = find_product_location(item->pid);
        if (p->price == -1) {
            printf("ERR NO_PRICE\n");
            close_cart(cid);
            return;
        }
        int stock = 0;
        for (Batch* b = p->batches; b != NULL; b = b->next) {
            stock += b->quantity;
        }
        if (stock < item->quantity) {
            printf("ERR INSUFFICIENT %s\n", item->pid);
            close_cart(cid);
            return;
        }
    }
    int promo_applies = 0;
    if (current_promo.active) {
        for (CartItem* item = target_cart->items; item != NULL; item = item->next) {
            if (strcmp(item->pid, current_promo.pid_a) == 0 &&
                item->quantity >= current_promo.min_qty) {
                promo_applies = 1;
                break;
            }
        }
    }
    printf("RECEIPT %s\n", cid);
    int total = 0;
    int cost = 0;
    for (CartItem* item = target_cart->items; item != NULL; item = item->next) {
        Product* p = find_product_location(item->pid);
        int percent = 100;
        if (promo_applies && strcmp(item->pid, current_promo.pid_b) == 0) {
            percent = current_promo.percent;
        }
        int subtotal = (p->price * item->quantity * percent + 50) / 100;
        total += subtotal;
        if (percent != 100) {
            printf("  %s x%d @%d *%d%% = %d\n", item->pid, item->quantity, p->price, percent, subtotal);
        } else {
            printf("  %s x%d @%d = %d\n", item->pid, item->quantity, p->price, subtotal);
        }

        cost += consume_fifo(p, item->quantity);
    }
    printf("TOTAL %d\n", total);
    printf("COST %d\n", cost);
    int gift_cost = 0;
    int gifts_earned = total / 1000;
    if (gifts_earned == 0) {
        printf("GIFT none\n");
    } else {
        int gifts_given = 0;
        for (int i = 0; i < gifts_earned; i++) {
            Product* best_p = NULL;
            int min_diff = 0;
            for (Product* p = head_product; p != NULL; p = p->next) {
                if (p->price != -1 && p->batches != NULL) {
                    int diff = p->price - p->batches->cost;
                    if (best_p == NULL || diff < min_diff) {
                        min_diff = diff;
                        best_p = p;
                    }
                }
            }
            if (best_p == NULL) {
                break;
            }
            int unit_cost = consume_fifo(best_p, 1);
            gift_cost += unit_cost;
            gifts_given++;
            printf("GIFT %s @%d\n", best_p->pid, unit_cost);
        }
        if (gifts_given == 0) {
            printf("GIFT none\n");
        }
        if (gifts_given < gifts_earned) {
            printf("GIFT_SHORT %d\n", gifts_earned - gifts_given);
        }
    }
    int profit = total - cost - gift_cost;
    total_revenue = total_revenue + total;
    total_cogs = total_cogs + cost;
    total_gift_cost = total_gift_cost + gift_cost;
    printf("PROFIT %d\n", profit);
    close_cart(cid);
}

void save_data(const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("ERR FILE_OPEN\n");
        return;
    }
    fprintf(fp, "NEXT_BATCH %d\n", batch_id);
    int product_count = 0;
    for (Product* p = head_product; p != NULL; p = p->next) {
        product_count++;
    }
    fprintf(fp, "PRODUCTS %d\n", product_count);
    for (Product* p = head_product; p != NULL; p = p->next) {
        fprintf(fp, "%s %d\n", p->pid, p->price);
        fprintf(fp, "%s\n", p->name);
    }
    if (current_promo.active) {
        fprintf(fp, "PROMO 1\n");
        fprintf(fp, "%s %d %s %d\n", current_promo.pid_a, current_promo.min_qty,
                current_promo.pid_b, current_promo.percent);
    } else {
        fprintf(fp, "PROMO 0\n");
    }
    fprintf(fp, "TOTALS %d %d %d\n", total_revenue, total_cogs, total_gift_cost);
    int batch_count = 0;
    for (Product* p = head_product; p != NULL; p = p->next) {
        for (Batch* b = p->batches; b != NULL; b = b->next) {
            if (b->quantity > 0) {
                batch_count++;
            }
        }
    }
    fprintf(fp, "BATCHES %d\n", batch_count);
    for (Product* p = head_product; p != NULL; p = p->next) {
        for (Batch* b = p->batches; b != NULL; b = b->next) {
            if (b->quantity > 0) {
                fprintf(fp, "%s %d %d %d\n", p->pid, b->id, b->quantity, b->cost);
            }
        }
    }
    fclose(fp);
    printf("OK SAVE\n");
}

void load_data(const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("ERR FILE_OPEN\n");
        return;
    }
    free_all_memory();
    current_promo.active = 0;
    total_revenue = 0;
    total_cogs = 0;
    total_gift_cost = 0;
    char line[512];
    int next_bid = 1;
    if (fgets(line, sizeof(line), fp) != NULL) {
        sscanf(line, "NEXT_BATCH %d", &next_bid);
    }
    batch_id = next_bid;
    int product_count = 0;
    if (fgets(line, sizeof(line), fp) != NULL) {
        sscanf(line, "PRODUCTS %d", &product_count);
    }
    Product* tail_product = NULL;
    for (int i = 0; i < product_count; i++) {
        char pid[20];
        int price;
        if (fgets(line, sizeof(line), fp) != NULL) {
            sscanf(line, "%19s %d", pid, &price);
        }
        char name[50] = "";
        if (fgets(line, sizeof(line), fp) != NULL) {
            line[strcspn(line, "\r\n")] = '\0';
            strcpy(name, line);
        }
        Product* new_p = create_product(pid, name, price);
        if (head_product == NULL) {
            head_product = new_p;
        } else {
            tail_product->next = new_p;
        }
        tail_product = new_p;
    }
    int promo_count = 0;
    if (fgets(line, sizeof(line), fp) != NULL) {
        sscanf(line, "PROMO %d", &promo_count);
    }
    if (promo_count == 1 && fgets(line, sizeof(line), fp) != NULL) {
        sscanf(line, "%19s %d %19s %d", current_promo.pid_a, &current_promo.min_qty,
               current_promo.pid_b, &current_promo.percent);
        current_promo.active = 1;
    }
    if (fgets(line, sizeof(line), fp) != NULL) {
        sscanf(line, "TOTALS %d %d %d", &total_revenue, &total_cogs, &total_gift_cost);
    }
    int batch_count = 0;
    if (fgets(line, sizeof(line), fp) != NULL) {
        sscanf(line, "BATCHES %d", &batch_count);
    }
    for (int i = 0; i < batch_count; i++) {
        char pid[20];
        int bid, qty, cost;
        if (fgets(line, sizeof(line), fp) != NULL) {
            sscanf(line, "%19s %d %d %d", pid, &bid, &qty, &cost);
            Product* p = find_product_location(pid);
            if (p != NULL) {
                Batch* new_b = create_batch(bid, qty, cost);
                if (p->batches == NULL) {
                    p->batches = new_b;
                } else {
                    Batch* curr = p->batches;
                    while (curr->next != NULL) {
                        curr = curr->next;
                    }
                    curr->next = new_b;
                }
            }
        }
    }
    fclose(fp);
    printf("OK LOAD\n");
}
