#include "data/grid.hpp"

#include "other/config.hpp"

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
    return std::clamp(rowIndex, 0, std::max(0, rows - 1));
}

int Grid::clampColIndex(int colIndex) const {
    return std::clamp(colIndex, 0, std::max(0, cols - 1));
}

int Grid::getDistributedAt(int items, int slots, int index) {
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

int Grid::getCellWidthAt(int index) const {
    if (cols <= 0)
        return 0;
    const int totalWidth = std::max(0, box.getDimensions().w);
    return getDistributedAt(totalWidth, cols, clampColIndex(index));
}

int Grid::getCellHeightAt(int index) const {
    if (rows <= 0)
        return 0;
    const int totalHeight = std::max(0, box.getDimensions().h);
    return getDistributedAt(totalHeight, rows, clampRowIndex(index));
}

// ======== PUBLIC METHODS ========

Grid& Grid::setRows(int rowCount) {
    rows = clampRowCount(rowCount);
    return *this;
}

Grid& Grid::setCols(int colCount) {
    cols = clampColCount(colCount);
    return *this;
}

Box Grid::getBox() const {
    return box;
}

int Grid::getRows() const {
    return rows;
}

int Grid::getCols() const {
    return cols;
}

Grid Grid::getCell(int rowIndex, int colIndex) const {
    rowIndex = clampRowIndex(rowIndex);
    colIndex = clampColIndex(colIndex);

    int offsetX {0};
    for (int c {0}; c < colIndex; ++c)
        offsetX += getCellWidthAt(c);

    int offsetY {0};
    for (int r {0}; r < rowIndex; ++r)
        offsetY += getCellHeightAt(r);

    const Box cellBox {
        box.getOrigin() + Offset {offsetX, offsetY},
        Dimensions {getCellWidthAt(colIndex), getCellHeightAt(rowIndex)},
    };

    return Grid::from(cellBox);
}

Grid Grid::getCells(int rowStartIndex, int colStartIndex, int rowEndIndex, int colEndIndex) const {
    rowStartIndex = clampRowIndex(rowStartIndex);
    rowEndIndex   = clampRowIndex(rowEndIndex);
    colStartIndex = clampColIndex(colStartIndex);
    colEndIndex   = clampColIndex(colEndIndex);

    if (rowEndIndex < rowStartIndex)
        std::swap(rowStartIndex, rowEndIndex);
    if (colEndIndex < colStartIndex)
        std::swap(colStartIndex, colEndIndex);

    const Box startCell = getCell(rowStartIndex, colStartIndex).getBox();
    const Box endCell   = getCell(rowEndIndex, colEndIndex).getBox();

    const Dimensions dimensions {
        endCell.getOrigin().x + endCell.getDimensions().w - startCell.getOrigin().x,
        endCell.getOrigin().y + endCell.getDimensions().h - startCell.getOrigin().y,
    };

    Grid cells = Grid::from(Box {startCell.getOrigin(), dimensions});
    cells.setRows(rowEndIndex - rowStartIndex + 1);
    cells.setCols(colEndIndex - colStartIndex + 1);
    return cells;
}
