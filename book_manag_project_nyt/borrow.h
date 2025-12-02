#ifndef BORROW_H
#define BORROW_H
#pragma once
#include "structs.h"
#include "utils.h"

/*
* 대출, 반납 등의 기능 함수를 정의하는 헤더 파일
*/

// structs.h 에 extern BORROW* borrows; extern int borrowCount; 선언되어 있음

void loadBorrows(void);
void saveBorrows(void);

void borrowBook(void);
void returnBook(void);
void showBorrowStatus(void);

// (연장 신청 기능은 구조상 REQUEST를 써야 해서 일단 TODO로 남겨둠)
void extendBorrow(void); // 현재는 "미구현" 메시지 출력 정도로 구현

// 유틸: 현재 로그인한 사용자의 연체 여부를 간단히 체크
int hasOverdueForCurrentUser(void);

#endif

