//快捷鍵是ctrl + alt + b
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "store.h"
int main(){
    char input[512];
    char instruct[64];
    while(fgets(input, sizeof(input), stdin) != NULL){
        input[strcspn(input, "\r\n")] = '\0';
        if(strlen(input) == 0){
            continue;
        }
        if(sscanf(input, "%63s", instruct) != 1){
            continue;
        }
        if(strcmp(instruct, "IMPORT") == 0){
            char filename[256];
            if (sscanf(input, "%*s %255s", filename) == 1) {
                import_stock(filename);
            }
        }else if(strcmp(instruct, "PRICE") == 0){
            char pid[64];
            int price;
            if (sscanf(input, "%*s %63s %d", pid, &price) == 2) {
                set_price(pid, price);
            }
        }else if(strcmp(instruct, "QUERY") == 0){
            char pid[64];
            if(sscanf(input, "%*s %63s", pid) == 1){
                query_product(pid);
            }
        }else if(strcmp(instruct, "REPORT") == 0){
            print_report();
        }else if(strcmp(instruct, "QUIT") == 0){
            free_all_memory();
            printf("BYE\n");
            break;
        }else if (strcmp(instruct, "PROMO") == 0) {
            char pid_a[20], pid_b[20];
            int min_qty, percent;
            if (sscanf(input, "%*s %19s %d %19s %d", pid_a, &min_qty, pid_b, &percent) == 4) {
                set_promo(pid_a, min_qty, pid_b, percent);
            }
        } else if (strcmp(instruct, "CART") == 0) {
            char cid[20];
            if (sscanf(input, "%*s %19s", cid) == 1) {
                create_cart(cid);
            }
        } else if (strcmp(instruct, "ADD") == 0) {
            char cid[20], pid[20];
            int qty;
            if (sscanf(input, "%*s %19s %19s %d", cid, pid, &qty) == 3) {
                add_to_cart(cid, pid, qty);
            }
        }else if (strcmp(instruct, "CHECKOUT") == 0) {
            char cid[20];
            if (sscanf(input, "%*s %19s", cid) == 1) {
                checkout_cart(cid);
            }
        }else if (strcmp(instruct, "SAVE") == 0) {
            char filename[256];
            if (sscanf(input, "%*s %255s", filename) == 1) {
                save_data(filename);
            }
        } else if (strcmp(instruct, "LOAD") == 0) {
            char filename[256];
            if (sscanf(input, "%*s %255s", filename) == 1) {
                load_data(filename);
            }
        }
    }
    return 0;
}