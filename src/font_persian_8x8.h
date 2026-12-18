/**
 * @file    font_persian_8x8.h
 * @brief   Persian 8x8 contextual glyph tables (isolated/initial/final/medial).
 *
 * Glyph bitmaps adapted from ali77gh/PersianFontDotMatris (MIT License).
 * Index 0 = space, 1..32 = ا ب پ ت ث ج چ ح خ د ذ ر ز ژ س ش ص ض ط ظ ع غ ف ق ک گ ل م ن و ه ی
 */
#ifndef FONT_PERSIAN_8X8_H
#define FONT_PERSIAN_8X8_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define UC1701_FA_GLYPH_COUNT  33U
#define UC1701_FA_GLYPH_H      8U

extern const uint8_t uc1701_fa_isolated[UC1701_FA_GLYPH_COUNT][9];
extern const uint8_t uc1701_fa_initial[UC1701_FA_GLYPH_COUNT][9];
extern const uint8_t uc1701_fa_final[UC1701_FA_GLYPH_COUNT][9];
extern const uint8_t uc1701_fa_medial[UC1701_FA_GLYPH_COUNT][9];

#ifdef __cplusplus
}
#endif

#endif /* FONT_PERSIAN_8X8_H */
