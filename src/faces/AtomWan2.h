#ifndef FACES_ATOMWAN2_H_
#define FACES_ATOMWAN2_H_

#include <faces/DogFace.h>
#include <Eyes.hpp>
#include <Eyebrows.hpp>
#include <Face.h>
#include <Drawable.h>
#include <DrawContext.h>
#include <M5Unified.h>

namespace m5avatar {

class AtomWan2Mouth : public Drawable {
   private:
    uint16_t minWidth;
    uint16_t maxWidth;
    uint16_t minHeight;
    uint16_t maxHeight;

   public:
    AtomWan2Mouth() : AtomWan2Mouth(50, 90, 4, 60) {}
    AtomWan2Mouth(uint16_t minWidth, uint16_t maxWidth, uint16_t minHeight,
                 uint16_t maxHeight)
        : minWidth{minWidth}, maxWidth{maxWidth},
          minHeight{minHeight}, maxHeight{maxHeight} {}

    void draw(M5Canvas *spi, BoundingRect rect, DrawContext *ctx) override {
        uint16_t primaryColor = ctx->getColorDepth() == 1 ? 1 : ctx->getColorPalette()->get(COLOR_PRIMARY);
        uint16_t backgroundColor = ctx->getColorDepth() == 1 ? ERACER_COLOR : ctx->getColorPalette()->get(COLOR_BACKGROUND);
        uint32_t cx = rect.getCenterX();
        uint32_t cy = rect.getCenterY();
        // 感度を上げるため openRatio を増幅 (1.5倍) させ、最大1.0に制限する
        float openRatio = ctx->getMouthOpenRatio() * 10.0f;
        if (openRatio > 1.0f) openRatio = 1.0f;

        uint32_t h = minHeight + (maxHeight - minHeight) * openRatio;
        uint32_t w = minWidth + (maxWidth - minWidth) * (1 - openRatio);
        
        if (h > minHeight) {
            spi->fillEllipse(cx, cy, w / 2, h / 2, primaryColor);
            spi->fillEllipse(cx, cy, w / 2 - 4, h / 2 - 4, TFT_RED);
            spi->fillRect(cx - w / 2, cy - h / 2, w, h / 2, backgroundColor);
        }

        spi->fillEllipse(cx, cy - 15, 10, 6, primaryColor); // 鼻
        spi->fillEllipse(cx - 28, cy, 30, 15, primaryColor); // 左側のふくらみ
        spi->fillEllipse(cx + 28, cy, 30, 15, primaryColor); // 右側のふくらみ
        spi->fillEllipse(cx - 29, cy - 4, 27, 15, backgroundColor); // 左側のくり抜き
        spi->fillEllipse(cx + 29, cy - 4, 27, 15, backgroundColor); // 右側のくり抜き
    }
};

class AtomWan2 : public Face {
   public:
    AtomWan2()
        : Face(new AtomWan2Mouth(), new BoundingRect(168, 163), 
               new EllipseEye(16, 16, false), new BoundingRect(93, 90),
               new EllipseEye(16, 16, true), new BoundingRect(96, 230),
               new EllipseEyebrow(0, 0, false), new BoundingRect(67, 96),
               new EllipseEyebrow(0, 0, true), new BoundingRect(72, 230)) {}
};

}  // namespace m5avatar

#endif  // FACES_ATOMWAN2_H_