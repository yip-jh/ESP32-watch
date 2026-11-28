#pragma once

struct XY {
    int x;
    int y;

    XY operator+(const XY& other) const {
        return {x + other.x, y + other.y};
    }

    XY operator-(const XY& other) const {
        return {x - other.x, y - other.y};
    }

    XY& operator+=(const XY& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    XY& operator-=(const XY& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    bool operator==(const XY& other) const {
        return (x == other.x && y == other.y);
    }
};

struct WH {
    int w;
    int h;
};

using Offset     = XY;
using Coords     = XY;
using Dimensions = WH;
