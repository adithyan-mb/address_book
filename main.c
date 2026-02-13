#include <stdio.h>
#include "contact.h"
#include <stdlib.h>
/* Structure declaration */

int main()
{
    /* Variable and structre defintion */
    char option;
     struct Address_book addressbook={{0},0};

    get_data_from_file(&addressbook);

    while (1)
    {
        
        printf("\nAddress book menu\n"); /* Give a prompt message for a user */
        printf("1.Add contact\n2.Delete contact\n3.Edit contact\n4.search contact\n5.Display contact\n6.Save contact\n7.Exit\n");
        printf("Enter the option : ");
        scanf("%hhd", &option);

        switch (option) /* Based on choosed option */
        {
            case 1:
            {
                create_contact(&addressbook);
                break;
            }

            case 2:
            {
              
                delete_contact(&addressbook);
                break;
            }
            case 3:
               
                edit_contact(&addressbook);
                break;

            case 4:
            {
                
                search_contacts(&addressbook);
                break;
            }
            case 5:
            {
             
                list_contacts(&addressbook);
                break;
            }

            case 6:
                printf("\n\nSaving contacts\n");
                save_contacts(&addressbook);
                break;

            case 7:
                printf("INFO : Save and Exit...\n");
                return 0;
                

            default:
                printf("Invalid option \n");
                break;
            }
    }
    return 0;
}
