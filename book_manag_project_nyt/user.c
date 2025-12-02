#define _CRT_SECURE_NO_WARNINGS
#include "user.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

USER* users = NULL;
LOGIN* logins = NULL;
int    userCount = 0;

// 현재 로그인된 사용자의 인덱스 (없으면 -1)
int currentUserIndex = -1;

static int userCapacity = 0;
#define INITIAL_USER_CAPACITY 100

static void ensureUserCapacity(void) {
    if (userCapacity == 0) {
        userCapacity = INITIAL_USER_CAPACITY;
        users = (USER*)malloc(sizeof(USER) * userCapacity);
        logins = (LOGIN*)malloc(sizeof(LOGIN) * userCapacity);
    }
    else if (userCount >= userCapacity) {
        userCapacity *= 2;
        users = (USER*)realloc(users, sizeof(USER) * userCapacity);
        logins = (LOGIN*)realloc(logins, sizeof(LOGIN) * userCapacity);
    }
}

const char* getCurrentUserId(void) {
    if (currentUserIndex < 0 || currentUserIndex >= userCount) {
        return NULL;
    }
    return logins[currentUserIndex].loginID;
}

void loadUsers(void) {
    FILE* fp = fopen("user.txt", "r");
    if (fp == NULL) {
        // 파일이 없으면 빈 상태로 시작
        return;
    }

    userCount = 0;
    char userId[MAX_USER_ID_LENGTH];
    char password[MAX_USER_PASSWORD_LENGHTH];
    char name[MAX_USER_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    int  tmpBorrowCount, tmpOverdueStatus;

    while (1) {
        ensureUserCapacity();
        if (!users || !logins) break;

        int r = fscanf(fp, "%s %s %s %s %d %d",
            userId, password, name, phone,
            &tmpBorrowCount, &tmpOverdueStatus);
        if (r != 6) break;

        // LOGIN 정보
        logins[userCount].accountType = ACCOUNT_TYPE_USER;  // 기본 USER
        strncpy(logins[userCount].loginID, userId, MAX_USER_ID_LENGTH);
        logins[userCount].loginID[MAX_USER_ID_LENGTH - 1] = '\0';
        strncpy(logins[userCount].loginPW, password, MAX_USER_PASSWORD_LENGHTH);
        logins[userCount].loginPW[MAX_USER_PASSWORD_LENGHTH - 1] = '\0';

        // USER 정보
        strncpy(users[userCount].userName, name, MAX_USER_NAME_LENGTH);
        users[userCount].userName[MAX_USER_NAME_LENGTH - 1] = '\0';
        strncpy(users[userCount].phoneNum, phone, MAX_PHONE_LENGTH);
        users[userCount].phoneNum[MAX_PHONE_LENGTH - 1] = '\0';
        users[userCount].accountType = ACCOUNT_TYPE_USER;
        users[userCount].borrowedBookCount = 0; // 실제 값은 borrow.txt 로부터 다시 계산 가능
        for (int i = 0; i < MAX_BORROWED_BOOKS; i++) {
            users[userCount].borrowedBooks[i][0] = '\0';
        }

        userCount++;
    }

    fclose(fp);
}

void saveUsers(void) {
    FILE* fp = fopen("user.txt", "w");
    if (fp == NULL) {
        printf("user.txt 파일을 열 수 없습니다.\n");
        return;
    }

    // overdueStatus 는 여기서는 0으로 저장 (간단 버전)
    for (int i = 0; i < userCount; i++) {
        fprintf(fp, "%s %s %s %s %d %d\n",
            logins[i].loginID,
            logins[i].loginPW,
            users[i].userName,
            users[i].phoneNum,
            users[i].borrowedBookCount,
            0 /* overdueStatus 간단 처리 */);
    }

    fclose(fp);
}

int isUserExists(const char* userId) {
    if (!userId) return 0;
    for (int i = 0; i < userCount; i++) {
        if (strcmp(logins[i].loginID, userId) == 0) {
            return 1;
        }
    }
    return 0;
}

int findUserIndex(const char* userId) {
    if (!userId) return -1;
    for (int i = 0; i < userCount; i++) {
        if (strcmp(logins[i].loginID, userId) == 0) {
            return i;
        }
    }
    return -1;
}

void signUp(void) {
    system("cls");
    printf("\n========================================\n");
    printf("               회원가입\n");
    printf("========================================\n");

    ensureUserCapacity();
    if (!users || !logins) {
        printf("메모리 할당에 실패했습니다.\n");
        return;
    }

    char userId[MAX_USER_ID_LENGTH];

    printf("아이디: ");
    scanf("%s", userId);
    clearInputBuffer();

    if (isUserExists(userId)) {
        printf("\n이미 존재하는 아이디입니다.\n");
        return;
    }

    char password[MAX_USER_PASSWORD_LENGHTH];
    char name[MAX_USER_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];

    printf("비밀번호: ");
    scanf("%s", password);
    clearInputBuffer();

    printf("이름: ");
    scanf("%s", name);
    clearInputBuffer();

    printf("전화번호(예시:010-0000-0000): ");
    scanf("%s", phone);
    clearInputBuffer();

    // LOGIN
    logins[userCount].accountType = ACCOUNT_TYPE_USER;
    strncpy(logins[userCount].loginID, userId, MAX_USER_ID_LENGTH);
    logins[userCount].loginID[MAX_USER_ID_LENGTH - 1] = '\0';
    strncpy(logins[userCount].loginPW, password, MAX_USER_PASSWORD_LENGHTH);
    logins[userCount].loginPW[MAX_USER_PASSWORD_LENGHTH - 1] = '\0';

    // USER
    strncpy(users[userCount].userName, name, MAX_USER_NAME_LENGTH);
    users[userCount].userName[MAX_USER_NAME_LENGTH - 1] = '\0';
    strncpy(users[userCount].phoneNum, phone, MAX_PHONE_LENGTH);
    users[userCount].phoneNum[MAX_PHONE_LENGTH - 1] = '\0';
    users[userCount].accountType = ACCOUNT_TYPE_USER;
    users[userCount].borrowedBookCount = 0;
    for (int i = 0; i < MAX_BORROWED_BOOKS; i++) {
        users[userCount].borrowedBooks[i][0] = '\0';
    }

    userCount++;
    saveUsers();

    printf("\n회원가입이 완료되었습니다!\n");
}

int login(void) {
    system("cls");
    printf("\n========================================\n");
    printf("                로그인\n");
    printf("========================================\n");

    char userId[MAX_USER_ID_LENGTH];
    char password[MAX_USER_PASSWORD_LENGHTH];

    printf("아이디: ");
    scanf("%s", userId);
    clearInputBuffer();

    printf("비밀번호: ");
    scanf("%s", password);
    clearInputBuffer();

    for (int i = 0; i < userCount; i++) {
        if (strcmp(logins[i].loginID, userId) == 0 &&
            strcmp(logins[i].loginPW, password) == 0) {
            currentUserIndex = i;
            printf("\n로그인 성공! 환영합니다, %s님!\n", users[i].userName);
            printf("\n계속하려면 Enter를 누르세요...");
            getchar();
            return 1;
        }
    }

    printf("\n아이디 또는 비밀번호가 일치하지 않습니다.\n");
    return 0;
}

void deleteAccount(void) {
    system("cls");
    printf("\n========================================\n");
    printf("               회원 탈퇴\n");
    printf("========================================\n");

    if (currentUserIndex < 0 || currentUserIndex >= userCount) {
        printf("로그인 상태가 아닙니다.\n");
        return;
    }

    // 대출 중인 책이 있는지 확인 (USER 구조체의 borrowedBookCount 사용)
    if (users[currentUserIndex].borrowedBookCount > 0) {
        printf("대출 중인 도서가 있어 회원 탈퇴가 불가능합니다.\n");
        printf("모든 도서를 반납한 후 다시 시도해주세요.\n");
        return;
    }

    printf("\n정말로 회원 탈퇴하시겠습니까?\n");
    printf("탈퇴 후 모든 정보가 삭제됩니다.\n");
    printf("계속하시려면 비밀번호를 입력하세요: ");

    char password[MAX_USER_PASSWORD_LENGHTH];
    scanf("%s", password);
    clearInputBuffer();

    if (strcmp(logins[currentUserIndex].loginPW, password) != 0) {
        printf("\n비밀번호가 일치하지 않습니다.\n");
        return;
    }

    printf("\n최종 확인: 정말 탈퇴하시겠습니까? (y/n): ");
    char confirm;
    scanf("%c", &confirm);
    clearInputBuffer();

    if (confirm != 'y' && confirm != 'Y') {
        printf("\n회원 탈퇴가 취소되었습니다.\n");
        return;
    }

    // 배열에서 현재 사용자 삭제
    for (int i = currentUserIndex; i < userCount - 1; i++) {
        users[i] = users[i + 1];
        logins[i] = logins[i + 1];
    }
    userCount--;

    saveUsers();

    printf("\n회원 탈퇴가 완료되었습니다.\n");
    printf("그동안 이용해주셔서 감사합니다.\n");

    currentUserIndex = -1;  // 로그아웃
}
