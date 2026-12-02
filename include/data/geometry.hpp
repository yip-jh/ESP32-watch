#pragma once

/// An (x,y) coordinate.
struct XY {
    int x;
    int y;

    XY operator+(const XY& other) const { return {x + other.x, y + other.y}; }

    XY operator-(const XY& other) const { return {x - other.x, y - other.y}; }

    XY operator*(float scalar) const { return {static_cast<int>(x * scalar), static_cast<int>(y * scalar)}; }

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

    bool operator==(const XY& other) const { return (x == other.x && y == other.y); }
};

// A width-height pair
struct WH {
    int w;
    int h;
};

using Offset     = XY;
using Origin     = XY;
using Point      = XY;
using Margin     = XY;
using Dimensions = WH;

enum class Position {
    TOP_LEFT,
    TOP,
    TOP_RIGHT,
    LEFT,
    CENTER,
    RIGHT,
    BOTTOM_LEFT,
    BOTTOM,
    BOTTOM_RIGHT,
};

/// A bounding box defined by a top-left origin point and dimensions
class Box {
private:
    Point origin {0, 0};
    Dimensions dimensions {0, 0};

public:
    /// Default constructor
    Box() = default;

    /// Constructor from a top-left origin point and dimensions.
    Box(Point org, Dimensions dims);

    /// Constructor from two opposite corner points (both inclusive).
    Box(Point corner1, Point corner2);

    /// Constructor from a position, point and dimensions.
    /// Creates a box with `position` point at `point` and with the given dimensions.
    Box(Position position, Point point, Dimensions dims);

    /// Get the bounding box's top-left origin point.
    Point getOrigin() const;

    /// Set the bounding box's dimensions. Inverts negative values.
    void setDimensions(Dimensions dims);

    /// Get the bounding box's dimensions.
    Dimensions getDimensions() const;

    /// Get the point at `position` of this box.
    Point pointAt(Position position) const;

    /// Moves this box's origins so that the coordinate at `position` is equal to `point`.
    void move(Position position, Point point);

    /// Moves this box so that the point at `position` is equal (at 0 margin) to that
    /// of the enclosing box, then inset it by `margin`.
    void situate(Position position, Box enclosingBox, Margin margin = {0, 0});
};
