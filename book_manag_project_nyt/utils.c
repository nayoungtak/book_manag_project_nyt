#define _CRT_SECURE_NO_WARNINGS
#include "utils.h"
#include <stdio.h>
#include <time.h>

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard */
    }
}

Date getCurrentDate(void) {
    time_t t = time(NULL);
    struct tm tmv;

#if defined(_WIN32) || defined(_WIN64)
    localtime_s(&tmv, &t);
#else
    tmv = *localtime(&t);
#endif

    Date d;
    d.year = (uint16_t)(tmv.tm_year + 1900);
    d.month = (uint8_t)(tmv.tm_mon + 1);
    d.day = (uint8_t)tmv.tm_mday;
    return d;
}

int calculateDaysDiff(Date d1, Date d2) {
    struct tm tm1 = { 0 }, tm2 = { 0 };

    if (date_is_null(d1) || date_is_null(d2)) return 0;

    tm1.tm_year = d1.year - 1900;
    tm1.tm_mon = d1.month - 1;
    tm1.tm_mday = d1.day;

    tm2.tm_year = d2.year - 1900;
    tm2.tm_mon = d2.month - 1;
    tm2.tm_mday = d2.day;

    time_t t1 = mktime(&tm1);
    time_t t2 = mktime(&tm2);
    if (t1 == (time_t)-1 || t2 == (time_t)-1) return 0;

    double diff = difftime(t2, t1) / (60 * 60 * 24);
    return (int)diff;
}

void formatDate(Date d, char* buf, size_t bufSize) {
    if (!buf || bufSize < 1) return;
    if (date_is_null(d)) {
        buf[0] = '\0';
        return;
    }
    if (bufSize < 11) {
        // ÃÖ¼Ò "YYYY-MM-DD" + '\0' = 11
        if (bufSize > 0) buf[0] = '\0';
        return;
    }
    snprintf(buf, bufSize, "%04u-%02u-%02u",
        (unsigned)d.year, (unsigned)d.month, (unsigned)d.day);
}

Date parseDate(const char* str) {
    Date d = { 0, 0, 0 };
    if (!str) return d;

    unsigned y, m, da;
    if (sscanf(str, "%u-%u-%u", &y, &m, &da) == 3) {
        d.year = (uint16_t)y;
        d.month = (uint8_t)m;
        d.day = (uint8_t)da;
    }
    return d;
}
