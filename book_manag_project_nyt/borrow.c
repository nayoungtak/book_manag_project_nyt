#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "borrow.h"
#include "book.h"
#include "user.h"
#include <stdlib.h>
#include <string.h>

//대여 관련 함수

BORROW* borrows = NULL;
int borrowCount = 0;

static int borrowCapacity = 0;
#define INITIAL_BORROW_CAPACITY 500

static void ensureBorrowCapacity(void) {
    if (borrowCapacity == 0) {
        borrowCapacity = INITIAL_BORROW_CAPACITY;
        borrows = (BORROW*)malloc(sizeof(BORROW) * borrowCapacity);
    }
    else if (borrowCount >= borrowCapacity) {
        borrowCapacity *= 2;
        borrows = (BORROW*)realloc(borrows, sizeof(BORROW) * borrowCapacity);
    }
}

static void dateToStr(Date d, char* buf, size_t sz) {
    formatDate(d, buf, sz);
}

static Date strToDate(const char* s) {
    return parseDate(s);
}

void loadBorrows(void) {
    FILE* fp = fopen("borrow.txt", "r");
    if (fp == NULL) {
        return;
    }

    borrowCount = 0;
    char bookId[MAX_BOOK_ID_LENGTH];
    char userId[MAX_USER_ID_LENGTH];
    char dateStr[32];
    int  overdueFlag;
    int  extensionFlag;

    while (1) {
        ensureBorrowCapacity();
        if (!borrows) break;

        int r = fscanf(fp, "%s %s %s %d %d",
            bookId, userId, dateStr,
            &overdueFlag, &extensionFlag);
        if (r != 5) break;

        BORROW* b = &borrows[borrowCount];
        memset(b, 0, sizeof(BORROW));

        // BOOK/LOGIN 안에 ID 문자열만 채움
        strncpy(b->bookID.bookID, bookId, MAX_BOOK_ID_LENGTH);
        b->bookID.bookID[MAX_BOOK_ID_LENGTH - 1] = '\0';

        strncpy(b->userID.loginID, userId, MAX_USER_ID_LENGTH);
        b->userID.loginID[MAX_USER_ID_LENGTH - 1] = '\0';

        b->borrowDate = strToDate(dateStr);

        // 간단하게 overdueFlag가 1이면 overdueDay = 1 로 설정
        b->overdueDay = (overdueFlag != 0) ? 1 : 0;

        // dueDate/returnDate 는 일단 비워둠
        b->dueDate.year = b->dueDate.month = b->dueDate.day = 0;
        b->returnDate = b->dueDate;

        borrowCount++;
    }

    fclose(fp);
}

void saveBorrows(void) {
    FILE* fp = fopen("borrow.txt", "w");
    if (fp == NULL) {
        printf("borrow.txt 파일을 열 수 없습니다.\n");
        return;
    }

    char dateStr[32];
    for (int i = 0; i < borrowCount; i++) {
        BORROW* b = &borrows[i];
        dateToStr(b->borrowDate, dateStr, sizeof(dateStr));

        int overdueFlag = (b->overdueDay > 0) ? 1 : 0;
        int extensionFlag = 0; // 현재 구조에서는 연장 여부 별도 저장 X

        fprintf(fp, "%s %s %s %d %d\n",
            b->bookID.bookID,
            b->userID.loginID,
            dateStr,
            overdueFlag,
            extensionFlag);
    }

    fclose(fp);
}

int hasOverdueForCurrentUser(void) {
    const char* uid = getCurrentUserId();
    if (!uid) return 0;

    Date today = getCurrentDate();
    for (int i = 0; i < borrowCount; i++) {
        BORROW* b = &borrows[i];
        if (strcmp(b->userID.loginID, uid) == 0) {
            int diff = calculateDaysDiff(b->borrowDate, today);
            // 단순하게 14일 초과 시 연체라고 봄
            if (diff > 14) return 1;
        }
    }
    return 0;
}

void borrowBook(void) {
    system("cls");
    printf("\n========================================\n");
    printf("               도서 대출\n");
    printf("========================================\n");

    if (currentUserIndex < 0) {
        printf("로그인 상태가 아닙니다.\n");
        return;
    }

    // 간단 정책: 한 사람 최대 3권
    if (users[currentUserIndex].borrowedBookCount >= MAX_BORROWED_BOOKS) {
        printf("최대 대출 권수(%d권)를 초과했습니다.\n", MAX_BORROWED_BOOKS);
        return;
    }

    // 연체 여부 간단 체크
    if (hasOverdueForCurrentUser()) {
        printf("연체 도서가 있어 대출이 불가능합니다.\n");
        return;
    }

    printf("\n대출 방법을 선택하세요:\n");
    printf("1. 도서 번호로 대출\n");
    printf("2. 도서 이름으로 검색 후 대출\n");
    printf("선택: ");

    int searchType;
    scanf("%d", &searchType);
    clearInputBuffer();

    char bookId[MAX_BOOK_ID_LENGTH] = { 0 };

    if (searchType == 1) {
        printAvailableBooks();
        printf("\n대출할 도서 번호: ");
        scanf("%s", bookId);
        clearInputBuffer();
    }
    else if (searchType == 2) {
        char keyword[MAX_BOOK_NAME_LENGTH];
        printf("\n검색할 도서 이름 (일부만 입력 가능): ");
        fgets(keyword, sizeof(keyword), stdin);
        keyword[strcspn(keyword, "\n")] = '\0';

        printf("\n검색 결과 (대출 가능한 도서):\n");
        printf("----------------------------------------\n");

        int foundCount = 0;
        for (int i = 0; i < bookCount; i++) {
            if (books[i].bookStatus == BOOK_AVAILABLE &&
                strstr(books[i].bookName, keyword) != NULL) {

                printf("[%s] %s\n", books[i].bookID, books[i].bookName);
                printf("    저자: %s", books[i].writer);
                if (strlen(books[i].translator) > 0 &&
                    strcmp(books[i].translator, "없음") != 0 &&
                    strcmp(books[i].translator, "-") != 0) {
                    printf(" | 옮긴이: %s", books[i].translator);
                }
                printf(" | 출판사: %s\n", books[i].maker);
                printf("----------------------------------------\n");
                foundCount++;
            }
        }

        if (foundCount == 0) {
            printf("'%s'(으)로 검색된 대출 가능한 도서가 없습니다.\n", keyword);
            return;
        }

        printf("\n대출할 도서 번호: ");
        scanf("%s", bookId);
        clearInputBuffer();
    }
    else {
        printf("\n잘못된 선택입니다.\n");
        return;
    }

    int bookIdx = findBookIndex(bookId);
    if (bookIdx == -1) {
        printf("\n해당 도서를 찾을 수 없습니다.\n");
        return;
    }

    if (books[bookIdx].bookStatus == BOOK_NOT_AVAILABLE) {
        printf("\n이미 대출중인 도서입니다.\n");
        return;
    }

    ensureBorrowCapacity();
    if (!borrows) {
        printf("메모리 할당 오류로 대출을 진행할 수 없습니다.\n");
        return;
    }

    BORROW* b = &borrows[borrowCount];
    memset(b, 0, sizeof(BORROW));

    strncpy(b->bookID.bookID, books[bookIdx].bookID, MAX_BOOK_ID_LENGTH);
    b->bookID.bookID[MAX_BOOK_ID_LENGTH - 1] = '\0';

    strncpy(b->userID.loginID, logins[currentUserIndex].loginID, MAX_USER_ID_LENGTH);
    b->userID.loginID[MAX_USER_ID_LENGTH - 1] = '\0';

    b->borrowDate = getCurrentDate();
    b->dueDate = b->borrowDate;  // 필요하다면 14일 더하는 로직 추가 가능
    b->returnDate.year = b->returnDate.month = b->returnDate.day = 0;
    b->overdueDay = 0;

    borrowCount++;
    books[bookIdx].bookStatus = BOOK_NOT_AVAILABLE;

    // USER 구조체의 borrowedBookCount와 목록 업데이트
    USER* u = &users[currentUserIndex];
    if (u->borrowedBookCount < MAX_BORROWED_BOOKS) {
        strncpy(u->borrowedBooks[u->borrowedBookCount],
            books[bookIdx].bookID,
            MAX_BOOK_ID_LENGTH);
        u->borrowedBooks[u->borrowedBookCount][MAX_BOOK_ID_LENGTH - 1] = '\0';
        u->borrowedBookCount++;
    }

    saveBooks();
    saveBorrows();
    saveUsers();

    char dateStr[32];
    dateToStr(b->borrowDate, dateStr, sizeof(dateStr));

    printf("\n대출이 완료되었습니다!\n");
    printf("도서명: %s\n", books[bookIdx].bookName);
    printf("대출일: %s\n", dateStr);
    printf("반납 기한: 14일 이내\n");
}

void returnBook(void) {
    system("cls");
    printf("\n========================================\n");
    printf("               도서 반납\n");
    printf("========================================\n");

    if (currentUserIndex < 0) {
        printf("로그인 상태가 아닙니다.\n");
        return;
    }

    const char* uid = getCurrentUserId();
    if (!uid) {
        printf("로그인 정보 오류입니다.\n");
        return;
    }

    printf("\n내가 대출한 도서:\n");
    printf("----------------------------------------\n");
    int myBorrowCount = 0;
    for (int i = 0; i < borrowCount; i++) {
        if (strcmp(borrows[i].userID.loginID, uid) == 0) {
            int bookIdx = findBookIndex(borrows[i].bookID.bookID);
            if (bookIdx != -1) {
                char dateStr[32];
                dateToStr(borrows[i].borrowDate, dateStr, sizeof(dateStr));

                printf("[%s] %s\n", borrows[i].bookID.bookID, books[bookIdx].bookName);
                printf("    대출일: %s\n", dateStr);
                printf("----------------------------------------\n");
                myBorrowCount++;
            }
        }
    }

    if (myBorrowCount == 0) {
        printf("대출한 도서가 없습니다.\n");
        return;
    }

    char bookId[MAX_BOOK_ID_LENGTH];
    printf("\n반납할 도서 번호: ");
    scanf("%s", bookId);
    clearInputBuffer();

    int borrowIdx = -1;
    for (int i = 0; i < borrowCount; i++) {
        if (strcmp(borrows[i].bookID.bookID, bookId) == 0 &&
            strcmp(borrows[i].userID.loginID, uid) == 0) {
            borrowIdx = i;
            break;
        }
    }

    if (borrowIdx == -1) {
        printf("\n해당 도서의 대출 기록을 찾을 수 없습니다.\n");
        return;
    }

    int bookIdx = findBookIndex(bookId);
    if (bookIdx != -1) {
        books[bookIdx].bookStatus = BOOK_AVAILABLE;
    }

    // USER 의 borrowedBooks 목록에서 제거
    USER* u = &users[currentUserIndex];
    for (int i = 0; i < u->borrowedBookCount; i++) {
        if (strcmp(u->borrowedBooks[i], bookId) == 0) {
            for (int j = i; j < u->borrowedBookCount - 1; j++) {
                strcpy(u->borrowedBooks[j], u->borrowedBooks[j + 1]);
            }
            u->borrowedBooks[u->borrowedBookCount - 1][0] = '\0';
            u->borrowedBookCount--;
            break;
        }
    }

    // borrow 배열에서 해당 기록 삭제
    for (int i = borrowIdx; i < borrowCount - 1; i++) {
        borrows[i] = borrows[i + 1];
    }
    borrowCount--;

    saveBooks();
    saveBorrows();
    saveUsers();

    printf("\n반납이 완료되었습니다!\n");
    if (bookIdx != -1) {
        printf("도서명: %s\n", books[bookIdx].bookName);
    }
}

void showBorrowStatus(void) {
    system("cls");
    printf("\n========================================\n");
    printf("              대출 현황\n");
    printf("========================================\n");

    if (currentUserIndex < 0) {
        printf("로그인 상태가 아닙니다.\n");
        return;
    }

    const char* uid = getCurrentUserId();
    if (!uid) {
        printf("로그인 정보 오류입니다.\n");
        return;
    }

    USER* u = &users[currentUserIndex];
    printf("사용자: %s\n", u->userName);
    printf("총 대출 권수: %d권\n", u->borrowedBookCount);
    printf("========================================\n\n");

    if (u->borrowedBookCount == 0) {
        printf("대출한 도서가 없습니다.\n");
        return;
    }

    Date today = getCurrentDate();

    for (int i = 0; i < borrowCount; i++) {
        BORROW* b = &borrows[i];
        if (strcmp(b->userID.loginID, uid) != 0) continue;

        int bookIdx = findBookIndex(b->bookID.bookID);
        if (bookIdx == -1) continue;

        char borrowStr[32];
        dateToStr(b->borrowDate, borrowStr, sizeof(borrowStr));

        int days = calculateDaysDiff(b->borrowDate, today);
        int remain = 14 - days;

        printf("도서번호: %s\n", books[bookIdx].bookID);
        printf("도서명:   %s\n", books[bookIdx].bookName);
        printf("저자:     %s\n", books[bookIdx].writer);
        printf("대출일:   %s\n", borrowStr);
        printf("경과일:   %d일\n", days);

        if (remain > 0) {
            printf("반납까지: %d일 남음\n", remain);
        }
        else {
            printf("연체:     %d일 경과\n", -remain);
        }
        printf("----------------------------------------\n");
    }
}

void extendBorrow(void) {
    system("cls");
    printf("\n========================================\n");
    printf("           대출 연장 신청 (TODO)\n");
    printf("========================================\n");
    printf("현재 구조체 설계(structs.h)에서는 연장 여부를 REQUEST로 관리해야 해서\n");
    printf("여기서는 '연장 기능 미구현' 상태로 남겨둡니다.\n");
    printf("추후 REQUEST 배열을 사용해 구현하세요.\n");
}
