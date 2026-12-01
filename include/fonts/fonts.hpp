#pragma once

#include "fonts/ObelMono_Black7pt7b.h"
#include "fonts/ObelMono_Black36pt7b.h"

#include "fonts/ObelMono_BlackItalic7pt7b.h"
#include "fonts/ObelMono_BlackItalic36pt7b.h"

#include "fonts/ObelMono_Regular7pt7b.h"
#include "fonts/ObelMono_Regular36pt7b.h"

#include "fonts/ObelMono_Italic7pt7b.h"
#include "fonts/ObelMono_Italic36pt7b.h"

/// Contains the four styles for a font size
struct FontFamily {
    const GFXfont* normal;
    const GFXfont* bold;
    const GFXfont* italic;
    const GFXfont* boldItalic;
};

namespace font {
    static constexpr FontFamily obel_7pt = {
        &ObelMono_Regular7pt7b,
        &ObelMono_Black7pt7b,
        &ObelMono_Italic7pt7b,
        &ObelMono_BlackItalic7pt7b,
    };

    static constexpr FontFamily obel_36pt = {
        &ObelMono_Regular36pt7b,
        &ObelMono_Black36pt7b,
        &ObelMono_Italic36pt7b,
        &ObelMono_BlackItalic36pt7b,
    };
}
