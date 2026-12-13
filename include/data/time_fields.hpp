#pragma once
#include <ctime>

inline const char* toWeekdayString(int tm_wday) {
    switch (tm_wday) {
        case 0:  return "Sunday";
        case 1:  return "Monday";
        case 2:  return "Tuesday";
        case 3:  return "Wednesday";
        case 4:  return "Thursday";
        case 5:  return "Friday";
        case 6:  return "Saturday";
        default: return "Unknown";
    }
}

inline const char* toMonthString(int tm_mon) {
    switch (tm_mon) {
        case 1:  return "January";
        case 2:  return "February";
        case 3:  return "March";
        case 4:  return "April";
        case 5:  return "May";
        case 6:  return "June";
        case 7:  return "July";
        case 8:  return "August";
        case 9:  return "September";
        case 10: return "October";
        case 11: return "November";
        case 12: return "December";
        default: return "Unknown";
    }
}

inline bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

inline int daysInMonth(int month, int year) {
    switch (month) {
        case 2:  return isLeapYear(year) ? 29 : 28;
        case 4:
        case 6:
        case 9:
        case 11: return 30;
        default: return 31;
    }
}

/// Contains converted values (correcting tm quirks) and other info for direct usage.
/// Constructed from a `tm` struct.
struct TimeFields {
    // Main info (used when adjusting time)
    int seconds {0};
    int minutes {0};
    int hour24 {0};
    int monthDay {1};
    int month {1};
    int year {2000};
    // Extra info (derived from the first 6 fields)
    int weekday {0};
    const char* weekdayString {""};
    const char* monthString {""};
    int hour12 {12};
    bool isAm {true};

    TimeFields() = default;

    static TimeFields fromTm(const tm& t) {
        TimeFields out {};
        out.seconds       = t.tm_sec;
        out.minutes       = t.tm_min;
        out.hour24        = t.tm_hour;
        out.monthDay      = t.tm_mday;
        out.month         = t.tm_mon + 1;
        out.year          = t.tm_year + 1900;
        out.weekday       = t.tm_wday;
        out.weekdayString = toWeekdayString(t.tm_wday);
        out.monthString   = toMonthString(t.tm_mon + 1);
        out.hour12        = t.tm_hour == 0 ? 12 : (t.tm_hour >= 13 ? t.tm_hour - 12 : t.tm_hour);
        out.isAm          = t.tm_hour < 12;
        return out;
    }

    tm toTm() const {
        tm t {};
        t.tm_sec   = seconds;
        t.tm_min   = minutes;
        t.tm_hour  = hour24;
        t.tm_mday  = monthDay;
        t.tm_mon   = month - 1;
        t.tm_year  = year - 1900;
        t.tm_isdst = -1;
        return t;
    }

    /// Reassign the fields of a TimeFields from the 6 main fields
    /// by converting it to a tm struct as is, then back to a TimeFields
    static void regenerate(TimeFields& tf) {
        tm t {tf.toTm()};
        mktime(&t); // Fills in tm_wday and normalizes the temporary tm
        tf = fromTm(t);
    }
};