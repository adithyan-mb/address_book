#ifndef CONTACT_H
#define CONTACT_H

struct Contact_data
{
    char Name[32];
    char Mobile_number[11];
    char Mail_ID[35];
};


struct Address_book
{
    struct Contact_data contact_details[100];
    int contact_count;
};

/* Function declarations */
void get_data_from_file(struct Address_book *addressbook);
int create_contact(struct Address_book *);
void list_contacts(struct Address_book *);
int search_contacts(struct Address_book *addressbook);
int edit_contact(struct Address_book *addressbook);
int delete_contact(struct Address_book *addressbook);
int save_contacts(struct Address_book *addressbook);

#endif // CONTACT_H
// CONTACT_H        