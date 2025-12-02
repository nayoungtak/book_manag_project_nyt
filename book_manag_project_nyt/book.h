#ifndef BOOK_H
#define BOOK_H
#pragma once
#include "structs.h"


// books/bookCount 는 structs.h 에 extern 으로 이미 선언되어 있음
// 여기서는 함수만 선언

// book.txt 에서 도서 정보 로드
void loadBooks(void);

// 도서 정보 저장
void saveBooks(void);

// bookID 문자열로 인덱스 찾기 (없으면 -1)
int findBookIndex(const char* bookId);

// 대출 가능한 도서 목록 출력
void printAvailableBooks(void);

#endif