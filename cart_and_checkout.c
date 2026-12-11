#include "store.h"
#include<stdio.h>
#include<stdlib.h>


Cart shopping_carts[10];


Cart *find_cart(const char *cid)

{
    for (int i = 0; i < 10; i++)

        {
            if ((shopping_carts[i].open == 1) && (strcmp(cid, shopping_carts[i].id) == 0))

                {
                    return &shopping_carts[i];
                }
        }

    return NULL;
}


void create_cart(const char *cid)

    {
        for (int i = 0; i < 10; i++)

            {
                if (shopping_carts[i].open == 0)

                    {
                        strcpy(shopping_carts[i].id, cid);

                        shopping_carts[i].item_count = 0;

                        shopping_carts[i].open = 1;

                        printf("OK CART %s\n", cid);

                        return;
                    }
            }
    }



void add_to_cart(const char *cid, const char *pid, int quantity)

{
    Cart *c = find_cart(cid);

    if (c == NULL)

        {
            printf("ERR NO_CART\n");
            return;
        }

    Product *p = find_product(pid);

    if (p == NULL)

        {
            printf("ERR NO_PRODUCT\n");
            return;
        }

    for (int i = 0; i < c->item_count; i++)

        {
            if (strcmp(c->item[i].id, pid) == 0)

                {
                    c->item[i].quantity += quantity;

                    printf("OK ADD %s %s %d\n", cid, pid, c->item[i].quantity);

                    return;
                }
                
        }

    
    strcpy(c->item[c->item_count].id, pid);
    
    c->item[c->item_count].quantity = quantity;

    c->item_count++;

    printf("OK ADD %s %s %d\n", cid, pid, quantity);

}

int cart_quantity(Cart *c, const char *pid)

{
    for (int i = 0; i < c->item_count; i++)

        {
            if (strcmp(pid, c->item[i].id) == 0)

                {
                    return c->item[i].quantity;
                }
        }
    
    return 0;
}


void checkout(const char *cid)

{
    Cart *c = find_cart(cid);

    if (c == NULL)

        {
            printf("ERR NO_CART\n");
            return;
        }

    Product *p = products;

    while (p != NULL)

        {
            int quantity = cart_quantity(c, p->id);

            if (quantity > 0)

                {
                    if (p->price == -1)

                        {
                            printf("ERR NO_PRICE\n");

                            c->open = 0;
                            
                            return;
                        }

                    if (product_stock(p) < quantity)

                        {
                            printf("ERR INSUFFICIENT %s\n", p->id);

                            c->open = 0;

                            return;
                        }
                }

            p = p->next;
        }
    
    printf("RECEIPT %s\n", c->id);

    int total = 0;
    int cost = 0;
    int porcentage = 100;

    p = products;

    while (p != NULL)

        {
            int quantity = cart_quantity(c, p->id);

            if (quantity > 0)

                {

                    cost += take_fifo(p, quantity);

                    if ((promo_active == 1) && (strcmp(p->id, promo_b) == 0) && (cart_quantity(c, promo_a) >= promo_n))

                        {
                            porcentage = promo_p;
                        }

                    int subtotal = (p->price * quantity * porcentage + 50)/100;

                    total = total + subtotal;

                    if (porcentage != 100)

                        {
                            printf("  %s x%d @%d *%d%% = %d\n", p->id, quantity, p->price, porcentage, subtotal);
                        }

                    else 
                    
                        {   
                            printf("  %s x%d @%d = %d\n", p->id, quantity, p->price, subtotal);

                        }

                
                
                }       
            
            p = p->next;
        }

    printf("TOTAL %d\n", total);

    printf("COST %d\n", cost);

    int gifts = total/1000;

    int gift_cost = 0;

    int given = 0;

    for (int i = 0; i < gifts; i++)

        {
            Product *gp = choose_gift();
            
            if (gp == NULL)

                {
                    break;
                }

            int unit_cost = gp->head->cost;

            gift_cost += take_fifo(gp, 1);

            printf("GIFT %s @%d\n", gp->id, unit_cost);

            given++;
        }

    if (given == 0)

        {
            printf("GIFT none\n");
        }

    else if (given < gifts)

        {
            printf("GIFT_SHORT %d\n", (gifts - given));
        }

    int profit = total - cost - gift_cost;

    printf("PROFIT %d\n", profit);

    revenue += total;

    cogs += cost;

    giftcost += gift_cost;

    c->open = 0;
}