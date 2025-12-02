#define _CRT_SECURE_NO_WARNINGS
#include "structs.h"

#include <conio.h>		// _getch() 함수 사용을 위한 헤더 파일 포함
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include "utils.h"
#include "user.h"
#include "book.h"
#include "borrow.h"

void mainMenu(void);

int main(void) {

    int choice;
    int isLoggedIn = 0;

    loadUsers();
    loadBooks();
    loadBorrows();

    while (1) {
        system("cls");
        printf("\n========================================\n");
        printf("        도서관 대출 관리 시스템\n");
        printf("========================================\n");

        if (!isLoggedIn) {
            printf("1. 회원가입\n");
            printf("2. 로그인\n");
            printf("0. 종료\n");
            printf("========================================\n");
            printf("선택: ");
            scanf("%d", &choice);
            clearInputBuffer();

            switch (choice) {
            case 1:
                signUp();
                break;
            case 2:
                if (login()) {
                    isLoggedIn = 1;
                }
                break;
            case 0:
                printf("\n프로그램을 종료합니다.\n");
                return 0;
            default:
                printf("\n잘못된 선택입니다.\n");
            }
        }
        else {
            mainMenu();
            isLoggedIn = 0; // mainMenu에서 로그아웃되면 다시 로그인 화면으로
        }

        if (!isLoggedIn) {
            printf("\n계속하려면 Enter를 누르세요...");
            getchar();
        }
    }

    return 0;
}

void mainMenu(void) {
    int choice;

    while (1) {
        system("cls");

        printf("\n========================================\n");
        printf("        도서관 대출 관리 시스템\n");
        printf("========================================\n");

        if (currentUserIndex < 0) {
            printf("로그인 정보가 없습니다.\n");
            return;
        }

        USER* u = &users[currentUserIndex];
        printf("사용자: %s님\n", u->userName);
        printf("현재 대출 도서: %d권\n", u->borrowedBookCount);
        if (hasOverdueForCurrentUser()) {
            printf("    연체 도서가 있습니다!\n");
        }
        printf("========================================\n");
        printf("1. 도서 대출\n");
        printf("2. 도서 반납\n");
        printf("3. 대출 연장 신청(미구현 안내)\n");
        printf("4. 대출 현황 출력\n");
        printf("5. 회원 탈퇴\n");
        printf("6. 로그아웃\n");
        printf("0. 종료\n");
        printf("========================================\n");
        printf("선택: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {
        case 1:
            borrowBook();
            break;
        case 2:
            returnBook();
            break;
        case 3:
            extendBorrow();
            break;
        case 4:
            showBorrowStatus();
            break;
        case 5:
            deleteAccount();
            if (currentUserIndex < 0) {
                // 탈퇴 후
                return;
            }
            break;
        case 6:
            currentUserIndex = -1;
            printf("\n로그아웃 되었습니다.\n");
            return;
        case 0:
            printf("\n프로그램을 종료합니다.\n");
            exit(0);
        default:
            printf("\n잘못된 선택입니다.\n");
        }

        printf("\n계속하려면 Enter를 누르세요...");
        getchar();
    }
}
