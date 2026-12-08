#include <stdio.h>
#include <stdlib.h>
#include "contact.h"
int main(void) {
	struct contact *head = NULL;
	int choice;
	while(1){
		printf("1 添加 / 2打印 / 3 查找 / 4 删除 / 5 保存 / 6 读取 /7 改号码/ 0 退出\n");
		scanf("%d",&choice);
		char name[32], phone[16],newphone[16];
		struct contact *r;
		int i;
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
	    case 7:
	    	scanf("%31s %15s",name,newphone);
	    	i=modify_contact(head,name,newphone);
	    	if(i==1)printf("修改成功\n");
	    	if(i==0)printf("未找到\n");
	    	break;
		case 0:
            return 0;
        default:            
        printf("没有这个选项\n");
        break;
		}
	}
	free_contacts(head);
	return 0;
}

