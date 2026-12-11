#ifndef STORE_H
#define STORE_H
#include<stdio.h>
#include<stdlib.h>
#include<string.h>


typedef struct batch 

{
    int id, quantity, cost;

    struct batch *next;

} batch;

typedef struct Product 

{
    char name[32]; 

    int price;

    char id[16];

    batch *head, *tail; /* first and last batch */

    struct Product *next;

} Product;

typedef struct Item

    {
        char id[16];
        int quantity;

    } Item;

typedef struct Cart

    {
        char id[16];
        Item item[100];
        int item_count;
        int open;

    } Cart;

extern Product *products;   /* first product of the catalog (sorted by ID) */

Product *find_product(const char *id);
Product *create_product(const char *id, const char *name);
void add_batch(Product *p, int id, int quantity, int cost);
void remove_first_batch(Product *p);
int product_stock(const Product *p);
void free_all_products(void);
extern int next_batch_id;
int import_file(const char *filename);
void query_product(const char *pid);
void set_price(const char *pid, int price);
extern int revenue;
extern int cogs;
extern int giftcost;
void report(void);
int save_file(const char *filename);
int load_file(const char *filename);
extern Cart shopping_carts[10];
Cart *find_cart(const char *cid);
void create_cart(const char *cid);
void add_to_cart(const char *cid, const char *pid, int quantity);
int cart_quantity(Cart *c, const char *pid);
void checkout(const char *cid);
int take_fifo(Product *p, int qty);
extern int promo_active;
extern char promo_a[16];
extern int promo_n;
extern char promo_b[16];
extern int promo_p;
Product *choose_gift(void);

#endif

