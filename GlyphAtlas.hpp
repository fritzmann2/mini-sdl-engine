#pragma once

#include <array>
#include <cstddef>
#include "FontData.hpp"

namespace GlyphAtlas {

inline constexpr std::size_t glyphCount =
    sizeof(FontData::glyphs) / sizeof(FontData::glyphs[0]);

// Jede Glyphe bekommt 8 Spalten. Der letzte Platz gehört dem Fragezeichen.
inline constexpr std::size_t slotWidth = 8;
inline constexpr std::size_t fallbackIndex = glyphCount;
inline constexpr std::size_t atlasWidth = (glyphCount + 1) * slotWidth;
inline constexpr int atlasHeight = FontData::rowCount;

constexpr auto makeGlyphAtlas()
{
    std::array<unsigned char, atlasWidth * atlasHeight * 4> pixels{};

    for (std::size_t slot = 0; slot <= fallbackIndex; ++slot) {
        const auto& glyph = slot == fallbackIndex
            ? FontData::fallbackGlyph
            : FontData::glyphs[slot];

        for (int row = 0; row < atlasHeight; ++row) {
            // Zeile zuerst, wenn du sie mit v = 0 zeichnest.
            const int y = atlasHeight - 1 - row;

            for (int col = 0; col < glyph.width; ++col) {
                if (!glyph.pixel(row, col)) {
                    continue;
                }

                // Position innerhalb der gesamten Textur.
                const std::size_t x = slot * slotWidth + col;

                // Vier Bytes pro Texel. Das Byte bei +3 ist Alpha.s
                const std::size_t alphaIndex = (y * atlasWidth + x) * 4 + 3;

                // RGB bleibt schwarz. Alpha 255 macht den Texel sichtbar.
                pixels[alphaIndex] = 255;
            }
        }
    }

    return pixels;
}

// Durch constexpr muss der Compiler das fertige Pixelbild berechnen können.
inline constexpr auto atlasPixels = makeGlyphAtlas();

} // namespace GlyphAtlas