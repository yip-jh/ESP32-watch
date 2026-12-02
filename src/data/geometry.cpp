#include "data/geometry.hpp"

#include <algorithm>
#include <cstdlib>

// ======== CONSTRUCTORS ========

Box::Box(Point org, Dimensions dims) : origin {org} {
    setDimensions(dims);
}

Box::Box(Point corner1, Point corner2) {
    origin     = {std::min(corner1.x, corner2.x), std::min(corner1.y, corner2.y)};
    dimensions = {std::abs(corner2.x - corner1.x + 1), std::abs(corner2.y - corner1.y + 1)};
}

Box::Box(Position position, Point point, Dimensions dims) {
    setDimensions(dims);
    move(position, point);
}

// ======== GETTERS / SETTERS ========

Point Box::getOrigin() const {
    return origin;
}

void Box::setDimensions(Dimensions dims) {
    dimensions = {std::abs(dims.w), std::abs(dims.h)};
}

Dimensions Box::getDimensions() const {
    return dimensions;
}

// ======== PUBLIC METHODS ========

Point Box::pointAt(Position position) const {
    auto getXOffset = [&]() {
        switch (position) {
            case Position::TOP_LEFT:
            case Position::LEFT:
            case Position::BOTTOM_LEFT:  return 0;
            case Position::TOP:
            case Position::CENTER:
            case Position::BOTTOM:       return dimensions.w / 2;
            case Position::TOP_RIGHT:
            case Position::RIGHT:
            case Position::BOTTOM_RIGHT: return dimensions.w;
        }
        return 0;
    };

    auto getYOffset = [&]() {
        switch (position) {
            case Position::TOP_LEFT:
            case Position::TOP:
            case Position::TOP_RIGHT:    return 0;
            case Position::LEFT:
            case Position::CENTER:
            case Position::RIGHT:        return dimensions.h / 2;
            case Position::BOTTOM_LEFT:
            case Position::BOTTOM:
            case Position::BOTTOM_RIGHT: return dimensions.h;
        }
        return 0;
    };

    const Offset offset = {getXOffset(), getYOffset()};
    return origin + offset;
}

void Box::move(Position position, Point point) {
    const Point current = pointAt(position);
    origin += point - current;
}

void Box::situate(Position position, Box enclosingBox, Margin margin) {
    auto getXOffset = [&]() {
        switch (position) {
            case Position::TOP_LEFT:
            case Position::LEFT:
            case Position::BOTTOM_LEFT:  return margin.x;
            case Position::TOP:
            case Position::CENTER:
            case Position::BOTTOM:       return 0;
            case Position::TOP_RIGHT:
            case Position::RIGHT:
            case Position::BOTTOM_RIGHT: return -margin.x;
        }
        return 0;
    };

    auto getYOffset = [&]() {
        switch (position) {
            case Position::TOP_LEFT:
            case Position::TOP:
            case Position::TOP_RIGHT:    return margin.y;
            case Position::LEFT:
            case Position::CENTER:
            case Position::RIGHT:        return 0;
            case Position::BOTTOM_LEFT:
            case Position::BOTTOM:
            case Position::BOTTOM_RIGHT: return -margin.y;
        }
        return 0;
    };

    const Offset marginOffset = {getXOffset(), getYOffset()};
    const Point target        = enclosingBox.pointAt(position) + marginOffset;
    move(position, target);
}
