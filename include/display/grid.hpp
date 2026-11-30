#pragma once
#include "display/anchor.hpp"
#include "display/xywh.hpp"

#include "config.hpp"
#include "helpers.hpp"

#include <algorithm>
#include <array>
#include <numeric>
#include <utility>

/// A grid defined by a bounding box and a row/column count.
class Grid {
private:
    BoundingBox box {{0, 0}, {0, 0}};
    int rows {1}; ///< Minimum 1, maximum screen height pixels
    int cols {1}; ///< Minimum 1, maximum screen width pixels

    std::array<int, config::TFT_WIDTH> cellWidths {};
    std::array<int, config::TFT_HEIGHT> cellHeights {};
    std::array<int, config::TFT_WIDTH> cellXOffsets {};
    std::array<int, config::TFT_HEIGHT> cellYOffsets {};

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

    void assignCellBoxes() {
        distribute(std::max(0, box.dimensions.w), cols, cellWidths);
        distribute(std::max(0, box.dimensions.h), rows, cellHeights);

        // Cache cell offsets
        std::partial_sum(cellWidths.begin(), cellWidths.end(), cellXOffsets.begin());
        std::partial_sum(cellHeights.begin(), cellHeights.end(), cellYOffsets.begin());
    }

public:
    /// Constructor
    Grid(BoundingBox box, int rowCount = 1, int colCount = 1) :
        box {box},
        rows {clampRowCount(rowCount)},
        cols {clampColCount(colCount)} {
        assignCellBoxes();
    }

    /// Set this grid's row and column count
    void setSize(int rowCount, int colCount) {
        rows = clampRowCount(rowCount);
        cols = clampColCount(colCount);
        assignCellBoxes();
    }

    /// Set this grid's bounding box
    void setBoundingBox(BoundingBox boundingBox) {
        box = boundingBox;
        assignCellBoxes();
    }

    /// Get a cell's bounding box
    BoundingBox getCellBox(int rowIndex, int colIndex) const {
        const Offset offset {
            cellXOffsets[colIndex] - cellWidths[colIndex],
            cellYOffsets[rowIndex] - cellHeights[rowIndex],
        };

        return {
            box.origin + offset,
            Dimensions {cellWidths[colIndex], cellHeights[rowIndex]},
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
