#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "store.h"



int main (void)

{
  char line[256];
  char command[32];
  char filename[256];

  while (fgets(line,  sizeof(line), stdin) != NULL)

    {
      if (sscanf(line,"%31s", command) != 1)

        {
          continue;
        }

      
      if (strcmp(command, "QUIT") == 0)

        {
          printf("BYE\n");
          break;
        }

      else if (strcmp(command, "IMPORT") == 0)

        {

          sscanf(line, "%31s %255s", command, filename);

          int res = import_file(filename);

            if (res == -1)

              {
                printf("ERR FILE_OPEN\n");
              }

            else

              {
                printf("OK IMPORT %d\n", res);
              }
        }
      
      else if (strcmp(command, "QUERY") == 0)

        {
          sscanf(line, "%31s %255s", command, filename);

          query_product(filename);

        }

      else if (strcmp(command, "PRICE") == 0)

        {
          int price;

          sscanf(line, "%31s %255s %d", command, filename, &price);

          set_price(filename, price);

        }

      else if (strcmp(command, "REPORT") == 0)

        {
          report();
        }

      else if (strcmp(command, "SAVE") == 0)

        {
          sscanf(line, "%31s %255s", command, filename);

          int res = save_file(filename);

          if (res == -1)

            {
              printf("ERR FILE_OPEN\n");

            }

          else 

            {
              printf("OK SAVE\n");
            }

        }
      
      else if (strcmp(command, "LOAD") == 0)

        {
          sscanf(line, "%31s %255s", command, filename);

          int res = load_file(filename);

          if (res == -1)

            {
              printf("ERR FILE_OPEN\n");

            }

          else 

            {
              printf("OK LOAD\n");
            }

        }

    }

  free_all_products();
  return 0;

}