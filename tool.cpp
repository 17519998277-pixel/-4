#include "tool.h"
#include <stdio.h>
#include <string.h>

// 将 time_t 类型转换为字符串，字符串格式为“年-月-日 时:分”
void timeToString(time_t t, char* pBuf, size_t bufSize) {
    if (pBuf == NULL || bufSize == 0) {
        return; // 防空指针
    }

    struct tm timeInfo;
    // 安全版本（Linux）：把time_t转成本地时间的tm结构体
    if (localtime_r(&t, &timeInfo) == NULL) {
        strncpy(pBuf, "时间错误", bufSize - 1);
        pBuf[bufSize - 1] = '\0'; // 确保字符串结束符
        return;
    }

    // 格式化：年-月-日 时:分（tm_year是从1900年开始算，所以要+1900；tm_mon是0-11，所以+1）
    snprintf(pBuf, bufSize, "%d-%02d-%02d %02d:%02d",
             timeInfo.tm_year + 1900,
             timeInfo.tm_mon + 1,
             timeInfo.tm_mday,
             timeInfo.tm_hour,
             timeInfo.tm_min);
}