#ifndef CONTACT_H
#define CONTACT_H

struct contact {                         
    char name[32];
    char phone[16];
    struct contact *next;
};

struct contact *add_contact(struct contact *head, const char *name, const char *phone);
void            print_contacts(struct contact *head);
struct contact *find_contact(struct contact *head, const char *name);
struct contact *delete_contact(struct contact *head, const char *name);
int             save_contacts(struct contact *head, const char *filename);
struct contact *load_contacts(struct contact *head, const char *filename);
void            free_contacts(struct contact *head);
int modify_contact(struct contact *head, const char *name, const char *newphone);
#endif

