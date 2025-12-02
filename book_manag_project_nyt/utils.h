#ifndef UTILS_H
#define UTILS_H

#include "structs.h"
#include <stddef.h>

/*
 * 공통 유틸 함수 헤더
 */

 // 입력 버퍼 비우기
void clearInputBuffer(void);

// 현재 날짜를 Date 구조체로 반환
Date getCurrentDate(void);

// 두 날짜 사이의 일수 차이 계산 (date2 - date1)
int calculateDaysDiff(Date d1, Date d2);

// Date → "YYYY-MM-DD" 문자열로 변환 (bufSize >= 11 권장)
void formatDate(Date d, char* buf, size_t bufSize);

// "YYYY-MM-DD" 문자열 → Date로 파싱 (실패 시 year=0)
Date parseDate(const char* str);

#endif
