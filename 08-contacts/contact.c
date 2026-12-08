#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"

struct contact *add_contact(struct contact *head, const char *name, const char *phone)
{struct contact *node=(struct contact*)malloc(sizeof(struct contact));
    if (node == NULL) return head;
    strcpy(node->name ,name);
    strcpy(node->phone ,phone);
    node->next =NULL;
    if (head == NULL) return node; 
    struct contact *p = head;
    while (p->next != NULL) p = p->next;
    p->next = node;
	return head;
}


void print_contacts(struct contact *head)
{   struct contact *p=head;
    if(head==NULL){
		printf("通讯录为空。");
	}
    
    while(p!=NULL){
    	printf("%-12s %-15s\n", p->name, p->phone);
    	p=p->next ;
	}
    return;
}


struct contact *find_contact(struct contact *head, const char *name)
{   struct contact *p = head;  
    while (p != NULL) {      
    if(strcmp(p->name ,name)==0)return p;
    p = p->next;       
}
    
    return NULL;
}
int modify_contact(struct contact *head, const char *name, const char *newphone){
	
	struct contact *p = find_contact(head, name);
	if(p==NULL)	{
	return 0;
	} 
	else {
	strcpy(p->phone ,newphone);
	return 1;
	}
	
}

struct contact *delete_contact(struct contact *head, const char *name)
{   struct contact *p=head;
	struct contact *prev=NULL;
	while (p != NULL && strcmp(p->name, name) != 0){
		prev=p;
		p=p->next ;
	}
	if(p==NULL){
		return head;
	}
	if(strcmp(p->name, name) == 0&&prev==NULL){	
		p=head;
		head=head->next ;	
		}
	if(strcmp(p->name, name) == 0&&prev!=NULL){
		prev->next =p->next ;
	}
	free(p);
	return head;
}


int save_contacts(struct contact *head, const char *filename){
	int n=0;
	FILE *fp = fopen(filename, "w");
    if (fp == NULL) return -1;  
    struct contact *p = head;  
    while (p != NULL) {
    	fprintf(fp,"%31s %15s\n",p->name ,p->phone );
    	p=p->next ;
    	n++;
	}
	fclose(fp);
	return 0;
	return n;
}   
    
    


struct contact *load_contacts(struct contact *head, const char *filename){
    char name[32], phone[16];
	FILE *fp = fopen(filename, "r");
    if (fp == NULL) return head; 
	while (fscanf(fp, "%31s %15s", name, phone) == 2) {
    head = add_contact(head, name, phone);
    } 
    fclose(fp);
    return head;
}


void free_contacts(struct contact *head){
	struct contact *p=head;
	struct contact *q;
	while(p!=NULL){
	    q=p->next ;
		free(p);
		p=q;
	}

}

