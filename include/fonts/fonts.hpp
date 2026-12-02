#pragma once

namespace font {

#include "fonts/ObelMono_Regular7pt7b.h"
#include "fonts/ObelMono_Black7pt7b.h"
#include "fonts/ObelMono_Italic7pt7b.h"
#include "fonts/ObelMono_BlackItalic7pt7b.h"

    namespace obel_7pt {
        inline constexpr const GFXfont* normal     = &ObelMono_Regular7pt7b;
        inline constexpr const GFXfont* bold       = &ObelMono_Black7pt7b;
        inline constexpr const GFXfont* italic     = &ObelMono_Italic7pt7b;
        inline constexpr const GFXfont* boldItalic = &ObelMono_BlackItalic7pt7b;
    }

#include "fonts/ObelMono_Regular36pt7b.h"
#include "fonts/ObelMono_Black36pt7b.h"
#include "fonts/ObelMono_Italic36pt7b.h"
#include "fonts/ObelMono_BlackItalic36pt7b.h"

    namespace obel_36pt {
        inline constexpr const GFXfont* normal     = &ObelMono_Regular36pt7b;
        inline constexpr const GFXfont* bold       = &ObelMono_Black36pt7b;
        inline constexpr const GFXfont* italic     = &ObelMono_Italic36pt7b;
        inline constexpr const GFXfont* boldItalic = &ObelMono_BlackItalic36pt7b;
    }
}
