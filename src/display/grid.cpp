#include "display/grid.hpp"

#include "config.hpp"

#include <algorithm>
#include <utility>

// ======== PRIVATE METHODS ========

int Grid::clampRowCount(int rowCount) {
    return std::clamp(rowCount, 1, static_cast<int>(config::TFT_HEIGHT));
}

int Grid::clampColCount(int colCount) {
    return std::clamp(colCount, 1, static_cast<int>(config::TFT_WIDTH));
}

int Grid::clampRowIndex(int rowIndex) const {
    return std::clamp(rowIndex, 0, rows - 1);
}

int Grid::clampColIndex(int colIndex) const {
    return std::clamp(colIndex, 0, cols - 1);
}

int Grid::getDistributed(int items, int slots, int index) {
    // Reject invalid parameters
    if (items < 0 || slots <= 0 || index < 0 || index >= slots)
        return 0;

    // allocate slots the base amount
    int base      = items / slots;
    int remainder = items % slots;

    // if remaining items is more than half the number of slots, correct remainder by subtraction instead
    // prevents double-add on center slot due to rounding later
    int correction {1};
    if (remainder > slots / 2) {
        ++base;
        correction = -1;
        remainder  = slots - remainder;
    }

    int out = base;

    // if remaining items is odd, leave one in the center 1/2 slots
    // center is either the single center slot, or the right slot of the center 2
    if (remainder % 2 == 1) {
        if (index == slots / 2)
            out += correction;
        remainder -= 1;
    }

    // halve remainder and slots for each side of the mirror
    const int halfRemainder = remainder / 2;
    const int halfSlots     = slots / 2;

    // mirror over first half slots (exclude center), then copy to the other side
    for (int i {0}; i < halfRemainder; ++i) {
        // Index is the distribution float rounded to the nearest integer
        const int idx = (halfSlots * i + halfRemainder / 2) / halfRemainder;
        if (idx == index || slots - 1 - idx == index)
            out += correction;
    }

    return out;
}

// ======== PUBLIC METHODS ========

Grid::Grid(BoundingBox box, int rowCount, int colCount) :
    box {box},
    rows {clampRowCount(rowCount)},
    cols {clampColCount(colCount)} {}

void Grid::setSize(int rowCount, int colCount) {
    rows = clampRowCount(rowCount);
    cols = clampColCount(colCount);
}

void Grid::setBoundingBox(BoundingBox boundingBox) {
    box = boundingBox;
}

BoundingBox Grid::getCellBox(int rowIndex, int colIndex) const {
    rowIndex = clampRowIndex(rowIndex);
    colIndex = clampColIndex(colIndex);

    const int totalWidth  = std::max(0, box.dimensions.w);
    const int totalHeight = std::max(0, box.dimensions.h);

    int offsetX {0};
    for (int c {0}; c < colIndex; ++c)
        offsetX += getDistributed(totalWidth, cols, c);

    int offsetY {0};
    for (int r {0}; r < rowIndex; ++r)
        offsetY += getDistributed(totalHeight, rows, r);

    return {
        box.origin + Offset {offsetX, offsetY},
        Dimensions {getDistributed(totalWidth, cols, colIndex), getDistributed(totalHeight, rows, rowIndex)},
    };
}

Point Grid::getPoint(int rowIndex, int colIndex, Anchor::Mode anchor) const {
    rowIndex = clampRowIndex(rowIndex);
    colIndex = clampColIndex(colIndex);
    return Anchor::fromBoundingBox(anchor, getCellBox(rowIndex, colIndex)).point;
}

Grid Grid::createSubGrid(int rowIndex, int colIndex, int rowCount, int colCount) const {
    rowIndex = clampRowIndex(rowIndex);
    colIndex = clampColIndex(colIndex);
    return Grid {getCellBox(rowIndex, colIndex), rowCount, colCount};
}

Grid Grid::createSubGrid(
    int rowStartIndex, int rowEndIndex, int colStartIndex, int colEndIndex, int rowCount, int colCount) const {
    rowStartIndex = clampRowIndex(rowStartIndex);
    rowEndIndex   = clampRowIndex(rowEndIndex);
    colStartIndex = clampColIndex(colStartIndex);
    colEndIndex   = clampColIndex(colEndIndex);

    if (rowEndIndex < rowStartIndex)
        std::swap(rowStartIndex, rowEndIndex);
    if (colEndIndex < colStartIndex)
        std::swap(colStartIndex, colEndIndex);

    const BoundingBox startCell = getCellBox(rowStartIndex, colStartIndex);
    const BoundingBox endCell   = getCellBox(rowEndIndex, colEndIndex);

    const Dimensions dimensions {
        endCell.origin.x + endCell.dimensions.w - startCell.origin.x,
        endCell.origin.y + endCell.dimensions.h - startCell.origin.y,
    };

    return Grid {{startCell.origin, dimensions}, rowCount, colCount};
}
