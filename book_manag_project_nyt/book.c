#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "book.h"
#include <stdlib.h>
#include <string.h>

//책 관련 함수


BOOK* books = NULL;
int   bookCount = 0;

static int bookCapacity = 0;
#define INITIAL_BOOK_CAPACITY 200

static void ensureBookCapacity(void) {
    if (bookCapacity == 0) {
        bookCapacity = INITIAL_BOOK_CAPACITY;
        books = (BOOK*)malloc(sizeof(BOOK) * bookCapacity);
    }
    else if (bookCount >= bookCapacity) {
        bookCapacity *= 2;
        books = (BOOK*)realloc(books, sizeof(BOOK) * bookCapacity);
    }
}

void loadBooks(void) {
    FILE* fp = fopen("book.txt", "r");
    if (fp == NULL) {
        return;
    }

    bookCount = 0;
    char line[512];

    while (1) {
        ensureBookCapacity();
        if (!books) break;

        // 1줄: bookId
        // 2줄: title
        // 3줄: author
        // 4줄: editor
        // 5줄: publisher
        // 6줄: borrowStatus(int: 0 가능, 1 대출중)
        if (fscanf(fp, "%s", books[bookCount].bookID) != 1) {
            break;
        }
        fgetc(fp); // 남은 개행 제거

        // 제목
        if (!fgets(books[bookCount].bookName, MAX_BOOK_NAME_LENGTH, fp)) break;
        books[bookCount].bookName[strcspn(books[bookCount].bookName, "\n")] = '\0';

        // 저자
        if (!fgets(books[bookCount].writer, MAX_WRITER_LENGTH, fp)) break;
        books[bookCount].writer[strcspn(books[bookCount].writer, "\n")] = '\0';

        // 번역가/옮긴이
        if (!fgets(books[bookCount].translator, MAX_TRANSLATOR_LENGTH, fp)) break;
        books[bookCount].translator[strcspn(books[bookCount].translator, "\n")] = '\0';

        // 출판사
        if (!fgets(books[bookCount].maker, MAX_MAKER_LENGTH, fp)) break;
        books[bookCount].maker[strcspn(books[bookCount].maker, "\n")] = '\0';

        int oldStatus = 0;
        if (fscanf(fp, "%d", &oldStatus) != 1) break;
        fgetc(fp); // 개행

        books[bookCount].bookStatus =
            (oldStatus == 0) ? BOOK_AVAILABLE : BOOK_NOT_AVAILABLE;

        bookCount++;
    }

    fclose(fp);
}

void saveBooks(void) {
    FILE* fp = fopen("book.txt", "w");
    if (fp == NULL) {
        printf("book.txt 파일을 열 수 없습니다.\n");
        return;
    }

    for (int i = 0; i < bookCount; i++) {
        int oldStatus = (books[i].bookStatus == BOOK_AVAILABLE) ? 0 : 1;

        fprintf(fp, "%s\n%s\n%s\n%s\n%s\n%d\n",
            books[i].bookID,
            books[i].bookName,
            books[i].writer,
            books[i].translator,
            books[i].maker,
            oldStatus);
    }

    fclose(fp);
}

int findBookIndex(const char* bookId) {
    if (!bookId) return -1;
    for (int i = 0; i < bookCount; i++) {
        if (strcmp(books[i].bookID, bookId) == 0) {
            return i;
        }
    }
    return -1;
}

void printAvailableBooks(void) {
    printf("\n대출 가능한 도서 목록:\n");
    printf("========================================\n");
    int cnt = 0;
    for (int i = 0; i < bookCount; i++) {
        if (books[i].bookStatus == BOOK_AVAILABLE) {
            printf("[%s] %s\n", books[i].bookID, books[i].bookName);
            printf("    저자: %s", books[i].writer);
            if (strlen(books[i].translator) > 0 &&
                strcmp(books[i].translator, "없음") != 0 &&
                strcmp(books[i].translator, "-") != 0) {
                printf(" | 옮긴이: %s", books[i].translator);
            }
            printf(" | 출판사: %s\n", books[i].maker);
            printf("----------------------------------------\n");
            cnt++;
        }
    }
    if (cnt == 0) {
        printf("대출 가능한 도서가 없습니다.\n");
    }
}
