#include "store.h"
#include<stdio.h>
#include<stdlib.h>


int next_batch_id = 1;
int revenue = 0;
int cogs = 0;
int giftcost = 0;

int promo_active;
int promo_n;
int promo_p;
char promo_a[16];
char promo_b[16];

int import_file(const char *filename)

{
    FILE *f = fopen(filename, "r");

    if (f == NULL)

        {
            return -1;
        }
    
    else 

        {
            char line[256];
            int count = 0;

            while (fgets(line, sizeof(line), f) != NULL)
                
                {
                    char *sec_a = strstr(line, "###");
                    char *sec_b = strstr(sec_a, "@@@");
                    char *sec_c = strstr(sec_b, "&&&");

                    char pid[16];
                    int len = sec_a - line;
                    strncpy(pid, line, len);
                    pid[len] = '\0';
                    
                    char name[32];
                    int len_name = sec_b - (sec_a + 3);
                    strncpy(name, (sec_a + 3), len_name);
                    name[len_name] = '\0';

                    int quantity = atoi((sec_b + 3));
                    int cost = atoi((sec_c + 3));

                    Product *search_product = find_product(pid);

                    if (search_product == NULL)

                        {
                            search_product = create_product(pid, name);
                        }

                    add_batch(search_product, next_batch_id, quantity, cost);
                    
                    next_batch_id++;

                    count++;    
                }

            fclose(f);
            return count;
        }
}


void report(void)

{
    printf("REPORT\n");

    Product *p = products;
  

    while (p != NULL)

        {
            int value = 0;

            if (product_stock(p) > 0)

                {
                    batch *b = p->head;

                    while (b != NULL)

                        {
                            value = value + (b->quantity * b->cost);

                            b = b->next;

                        }
                    printf("  %s stock=%d value=%d\n", p->id, product_stock(p), value);
                }
    
            p = p->next;
            
        }   

    printf("REVENUE %d\n", revenue);
    printf("COGS %d\n", cogs);
    printf("GIFTCOST %d\n", giftcost);

    int profit = (revenue - cogs - giftcost);

    printf("PROFIT %d\n", profit);

   

}

int save_file(const char *filename)

{
    FILE *f = fopen(filename, "w");

    if (f == NULL)

        {
            return -1;
        }
    
    fprintf(f, "NEXT_BATCH %d\n", next_batch_id);

    int count = 0;

    Product *p = products;

    while (p != NULL)

        {
            p = p->next;
            count++;
        }
    
    fprintf(f, "PRODUCTS %d\n", count);

    p = products;

    while (p != NULL)

        {
            fprintf(f, "%s %d\n", p->id, p->price);
            fprintf(f, "%s\n", p->name);

            p = p->next;

        }
    
    p = products;

    if (promo_active == 1)

        {
            fprintf(f, "PROMO 1\n");
            fprintf(f, "%s %d %s %d\n", promo_a, promo_n, promo_b, promo_p);
        }

    else 

        {
            fprintf(f, "PROMO 0\n");
        }
    

    fprintf(f,"TOTALS %d %d %d\n", revenue, cogs, giftcost);

    int count2 = 0;

    while (p != NULL)

        {
            batch *b = p->head;

            while (b != NULL)

                {
                    count2++;

                    b = b->next;
                }

            p = p->next;
        }

    p = products;

    fprintf(f, "BATCHES %d\n", count2);

  

    while (p != NULL)

        {
            batch *b = p->head;

            while (b != NULL)

                {
                   fprintf(f, "%s %d %d %d\n", p->id, b->id, b->quantity, b->cost);

                   b = b->next;
                }
            
            p = p->next;
        }

    fclose(f);
    return 0;
}

int load_file(const char *filename)

{
    FILE *f = fopen(filename, "r");

    if (f == NULL)

        {
            return -1;
        }
    
    char line[256];
    int count = 0;
    int price;
    char id[16];
    char name[64];

    free_all_products();

    fgets(line, sizeof(line), f);

    sscanf(line, "NEXT_BATCH %d", &next_batch_id);

    fgets(line, sizeof(line), f);

    sscanf(line, "PRODUCTS %d", &count);


    for (int i = 0; i < count; i++)

        {
            fgets(line, sizeof(line), f);
            sscanf(line, "%15s %d", id, &price);

            fgets(name,sizeof(name), f);
            name[strcspn(name, "\r\n")] = '\0';

            Product *p = create_product(id, name);
                
            p->price = price;
        }

    int promo_count;
    int quantity;
    int cost;
    int bid;

    fgets(line, sizeof(line), f);

    sscanf(line, "PROMO %d", &promo_count);

    if (promo_count == 1)

        {
            fgets(line, sizeof(line), f);
            
            sscanf(line, "%15s %d %15s %d", promo_a, &promo_n, promo_b, &promo_p);

            promo_active = 1;
        }

    else

        {
            promo_active = 0;
        }

    fgets(line, sizeof(line), f);

    sscanf(line, "TOTALS %d %d %d", &revenue, &cogs, &giftcost);

    fgets(line, sizeof(line), f);

    sscanf(line, "BATCHES %d", &count);

    for (int i = 0; i < count; i++)

        {
            fgets(line, sizeof(line), f);

            sscanf(line, "%15s %d %d %d", id, &bid, &quantity, &cost);

            Product *p = find_product(id);

            add_batch(p, bid, quantity, cost);
        }

    for (int i = 0; i < 10; i++)

        {
            shopping_carts[i].open = 0;
        }
    
    fclose(f);

    return 0;

}