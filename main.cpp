#include "menu.h"
#include <stdio.h> 
#include "model.h"
#include "card_service.h"
int main(){
    initCardList(); // 初始化链表
    int nSelection = -1;
    printf("欢迎进入计费管理系统\n");
    printf("\n");
    do{
        printf("----------菜单----------\n");
        outputMenu();
        scanf("%d", &nSelection);
        int c;
        while(( c=getchar()) != '\n'&&c!=EOF);
        switch (nSelection) {
        case 1:
            add();
            break;
        case 2:
            query();
            break;
        case 3:
            printf("上机\n");
            break;
        case 4:
            printf("下机\n");
            break;
        case 5:
            printf("充值\n");
            break;
        case 6:
            printf("退费\n");
            break;
        case 7:
            printf("查询统计\n");
            break;
        case 8:
            printf("注销卡\n");
            break;
        case 0:
            printf("退出\n");
            break;
        default:
            printf("输入的菜单序号错误\n");
            break;
    } 
    }while (nSelection != 0);
    return 0;
}

