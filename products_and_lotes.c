#include "store.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

Product *products = NULL;   /* the real variable: starts empty */

Product *find_product(const char *id)
{
    Product *p = products;            /* start at the first product */
    while (p != NULL) {               /* until the end of the list */
        if (strcmp(p->id, id) == 0)   /* same ID? */
            return p;                 /* found it */
        p = p->next;                  /* move to the next product */
    }
    return NULL;                      /* reached the end: not found */
}


int product_stock(const Product *p)

{
    int total = 0;
    batch *b = p->head;            
    while (b != NULL) {              
        total = total + b->quantity;   
        b = b->next;               
    }
    return total;
}

void add_batch(Product *p, int id, int quantity, int cost)

{
    batch *new_batch = malloc(sizeof *new_batch);
    if (new_batch == NULL) exit(1);
    new_batch->id = id;
    new_batch->quantity = quantity;
    new_batch->cost = cost;
    new_batch->next = NULL;
    if (p->tail == NULL) p->head = new_batch; /* queue was empty */
    else p->tail->next = new_batch;
    p->tail = new_batch;



}

void remove_first_batch(Product *p)

{
    batch *first_batch = p->head;

    if (first_batch == NULL) return;

    p->head = first_batch->next;

    if (p->head == NULL) 
    
        {
            p->tail = NULL;
        }

    free(first_batch);


}

Product *create_product(const char *id, const char *name)
{
    Product *new_product = malloc(sizeof *new_product);
    if (new_product == NULL) exit(1);

    strcpy(new_product->id, id);          /* destination: the id field of the new node */
    strcpy(new_product->name, name);        /* destination: the name field of the new node */
    new_product->price = -1;     /* "no price yet" */
    new_product->head = NULL;      /* no batches yet */
    new_product->tail = NULL;

    /* Case 1: empty list, or the new one goes before the first */
    if (products == NULL || strcmp(id, products->id) < 0) {
        new_product->next = products;   /* the current first product */
        products = new_product;            /* the new one becomes the first */
        return new_product;
    }

    /* Case 2: find the node AFTER which the new one goes */
    Product *cur = products;
    while (cur->next != NULL && strcmp(cur->next->id, id) < 0)
        cur = cur->next;

    new_product->next = cur->next;   /* whatever was after cur */
    cur->next = new_product;           /* cur now points to the new one */
    return new_product;
}

void free_all_products(void)

{
    while (products != NULL)

        {
            Product *next_product = products->next;

            while (products->head != NULL) 

                {
                    remove_first_batch(products);
                }       

            free (products);
            products = next_product;
        }

}

void query_product(const char *pid)

{
    Product *p = find_product(pid);



    if (p == NULL)

        {
            printf("ERR NO_PRODUCT\n");
            return;
        }

    printf("QUERY %s %s price=", p->id, p->name);

    if (p->price == -1)

        {
            printf("none");
        }
    
    else

        {
            printf("%d", p->price);
        }

    printf(" stock=%d\n", product_stock(p));

    batch *b = p->head; 

    while (b != NULL) 
    
        {   
            printf("  #%d qty=%d cost=%d\n", b->id, b->quantity, b->cost);           
            b = b->next;
            
            
        }
}


void set_price(const char *pid, int price)

{
    Product *p = find_product(pid);

    if (p == NULL)

        {
            printf("ERR NO_PRODUCT\n");
            return;
        }

    p->price = price;

    printf("OK PRICE %s %d\n", p->id, p->price);

}

int take_fifo(Product *p, int qty)

{
    int cost = 0;

    while (qty > 0)

        {
            batch *b = p->head;

            if (b->quantity <= qty)

                {
                    cost += b->quantity * b->cost;

                    qty -= b->quantity;

                    remove_first_batch(p);
                }

            else 

                {
                    cost += qty * b->cost;

                    b->quantity -= qty;

                    qty = 0;

                }
        }

    return cost;

}

Product *choose_gift(void)

{
    Product *best = NULL;

    int margin;

    int best_margin;

    Product *p = products;

    while (p != NULL)

        {
            if ((p->price != -1) && (p->head != NULL))

                {
                    margin = p->price - p->head->cost;

                    if ((best == NULL) ||(margin < best_margin))

                        {
                            best = p;

                            best_margin = margin;
                        }

                }

            p = p->next;
        }
   
    
    return best;

}