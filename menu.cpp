#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#include "menu.h"
#include "model.h"
#include "card_service.h"
#include "tool.h"
#include <string.h>

//计算字符串长度的函数
int getSize(const char* pInfo) {     //const用来保护数据,承诺不会修改传入的数据
	int nSize = 0;
	while (*(pInfo + nSize) != '\0') {
		nSize++;
	}
	return nSize;
}


void outputMenu(void){ 
    printf("----------菜单----------\n");
    printf("1.添加卡\n");
    printf("2.查询卡\n");
    printf("3.上机\n");
    printf("4.下机\n");
    printf("5.充值\n");
    printf("6.退费\n");
    printf("7.查询统计\n");
    printf("8.注销卡\n"); 
    printf("0.退出\n");
    printf("请选择菜单项编号 (0~8) : "); 
}

void add(void) {
    Card card={0};
    char aName[32]={"\0"};
    char aPwd[32]={"\0"};
    int nNameSize = 0;
    int nPwdSize = 0;
    printf("----------添加卡----------  \n");
    printf("请输入卡号:<长度为1~18>:  ");
    scanf("%s", aName);
    printf("请输入密码:<长度为1~8>:  ");
    scanf("%s", aPwd);

    //判断卡号或密码长度是否超过规定长度
    nNameSize = getSize(aName);
    nPwdSize = getSize(aPwd);
    if (nPwdSize > 8 || nNameSize > 18) {
        printf("卡号或密码超过规定长度\n");
        return;
    }

	//复制卡号和密码到结构体中
    strncpy(card.aName, aName, sizeof(card.aName) - 1); // 使用安全函数复制字符串，确保不会溢出
	card.aName[sizeof(card.aName) - 1] = '\0'; // 确保字符串以'\0'结尾
	strncpy(card.aPwd, aPwd, sizeof(card.aPwd) - 1);
	card.aPwd[sizeof(card.aPwd) - 1] = '\0';

	printf("请输入开卡金额：");
	scanf("%f", &card.fBalance);
	card.fTotalUse = card.fBalance;
	card.nuseCount = 0;
	card.nStatus = 0;
	card.mDel = 0;
	card.tStart = card.tEnd = card.tLast = time(NULL);//获取当前时间

	addCard(card);


    printf("添加成功！\n");

printf("---添加的卡信息如下---\n");
	printf("卡号\t密码\t卡状态\t余额\n");
	printf("%s\t%s\t%d\t%.1f\n", card.aName, card.aPwd, card.nStatus, card.fBalance);

}



void query() {
	char aName[18] = { 0 };//用来接受用户查询卡时输入的卡号
	char aTime[20] = { 0 };//用来接受转化后的字符串
	int nIndex = 0;
	int i = 0;
	Card* pCard = NULL;
	printf("----------查询卡----------\n");
	printf("请输入您要查询的卡号:");
	scanf("%s", aName);
	pCard = queryCards(aName,&nIndex);

	//显示查询到卡的信息
	if (pCard != NULL && nIndex > 0) {
		for (i = 0 ; i < nIndex ; i++) {
			timeToString(pCard[i].tLast, aTime, sizeof(aTime));
			//改行代码必须放在if里面,如果放在外面,如果pCard使NULL,那么该行就运行不了,系统就崩溃
			printf("卡号\t状态\t余额\t累计使用\t使用次数\t上次使用时间\n");
			printf("%s\t%d\t%.1f\t%.1f\t\t%d\t\t%s\n",
				pCard[i].aName,
				pCard[i].nStatus,
				pCard[i].fBalance,
				pCard[i].fTotalUse,
				pCard[i].nuseCount,
				aTime
			);
		}
		
	}
	else {
		printf("您查询的卡号不存在,请检查您的卡号输入是否正确\n");
	}
}

void exitAPP() {
	releaseCardList();
}