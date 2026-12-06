#include <stdio.h>
#include <stdlib.h>
#include "contact.h"
int main(void) {
	struct contact *head = NULL;
	int choice;
	while(1){
		printf("1 添加 / 2打印 / 3 查找 / 4 删除 / 5 保存 / 6 读取 / 0 退出\n");
		scanf("%d",&choice);
		char name[32], phone[16];
		struct contact *r;
		switch(choice){
		case 1:
			scanf("%31s %15s",name,phone);
			head = add_contact(head, name, phone);
			break;
		case 2:
			print_contacts(head);
			break;
		case 3:
			scanf("%31s",name);
			r = find_contact(head, name);
			if(r==NULL)	printf("没找到\n"); 
			else{printf("%s %s\n",r->name ,r->phone );
			}
			break;
		case 4:
			scanf("%31s",name);
			head = delete_contact(head, name);
			break;
		case 5:
			save_contacts(head, "contacts.txt");
			break;
		case 6:
			head = load_contacts(head, "contacts.txt");
			break;
	    case 0:
            free_contacts(head);
            return 0;
        default:            
        printf("没有这个选项\n");
        break;
		}
	}
	free_contacts(head);
	return 0;
}

