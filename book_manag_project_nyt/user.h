#ifndef USER_H
#define USER_H

#include "structs.h"
#include "utils.h"

// structs.h 에서 extern USER* users; extern LOGIN* logins; extern int userCount; 선언
// 여기서는 현재 로그인 중인 사용자 인덱스만 추가
extern int currentUserIndex;

// 사용자/로그인 정보 로드 & 저장
void loadUsers(void);
void saveUsers(void);

// 회원가입, 로그인, 회원탈퇴
void signUp(void);
int  login(void);        // 성공 1, 실패 0
void deleteAccount(void);

// 유틸
int  isUserExists(const char* userId);
int  findUserIndex(const char* userId);

// 현재 로그인한 사용자의 ID (문자열) 반환 (없으면 NULL)
const char* getCurrentUserId(void);

#endif
