#pragma once
#include "display/anchor.hpp"
#include "display/xywh.hpp"

#include "config.hpp"

#include <algorithm>
#include <utility>

/// A grid defined by a bounding box and a row/column count.
class Grid {
private:
    BoundingBox box {{0, 0}, {0, 0}};
    int rows {1}; ///< Minimum 1, maximum screen height pixels
    int cols {1}; ///< Minimum 1, maximum screen width pixels

    static int clampRowCount(int rowCount) {
        return std::clamp(rowCount, 1, static_cast<int>(config::TFT_HEIGHT));
    }

    static int clampColCount(int colCount) {
        return std::clamp(colCount, 1, static_cast<int>(config::TFT_WIDTH));
    }

    int clampRowIndex(int rowIndex) const {
        return std::clamp(rowIndex, 0, rows - 1);
    }

    int clampColIndex(int colIndex) const {
        return std::clamp(colIndex, 0, cols - 1);
    }

    /// Get the number of items at slot index `index` after an even distribution of
    /// `items` items into `slots` slots with a maximum difference of 1 between slots.
    static int getDistributed(int items, int slots, int index) {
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

public:
    /// Constructor
    Grid(BoundingBox box, int rowCount = 1, int colCount = 1) :
        box {box},
        rows {clampRowCount(rowCount)},
        cols {clampColCount(colCount)} {}

    /// Set this grid's row and column count
    void setSize(int rowCount, int colCount) {
        rows = clampRowCount(rowCount);
        cols = clampColCount(colCount);
    }

    /// Set this grid's bounding box
    void setBoundingBox(BoundingBox boundingBox) {
        box = boundingBox;
    }

    /// Get a cell's bounding box
    BoundingBox getCellBox(int rowIndex, int colIndex) const {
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

    /// Get a coordinate corresponding to an anchor point of a grid cell.
    Point getPoint(int rowIndex, int colIndex, Anchor::Mode anchor = Anchor::Mode::TOP_LEFT) const {
        rowIndex = clampRowIndex(rowIndex);
        colIndex = clampColIndex(colIndex);
        return Anchor::fromBoundingBox(anchor, getCellBox(rowIndex, colIndex)).point;
    }

    /// Create a new grid in the cell at `rowIndex, colIndex` of this grid,
    /// with size `rowCount`, `colCount`.
    Grid createSubGrid(int rowIndex, int colIndex, int rowCount = 1, int colCount = 1) const {
        rowIndex = clampRowIndex(rowIndex);
        colIndex = clampColIndex(colIndex);
        return Grid {getCellBox(rowIndex, colIndex), rowCount, colCount};
    }

    /// Create a new grid from an inclusive range of cells within the current grid,
    /// with size `rowCount`, `colCount`.
    Grid createSubGrid(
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
};
