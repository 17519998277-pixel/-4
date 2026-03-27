#ifndef MODEL_H
#define MODEL_H

#include <time.h>
typedef struct Card{
    char aName[18];
    char aPwd[8];
    int  nStatus;
    time_t tStart;
    time_t tEnd;
    float fTotalUse;
    time_t tLast;
    int nuseCount;
    float fBalance;
    int mDel;
} Card;

//声明卡信息链表结点类型
typedef struct CardNode {
	Card data;
	struct CardNode * next;
}CardNode,*lpCardNode;//"*lpCardNode是指向结构体的指针


#endif