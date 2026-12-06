#pragma once

#include <algorithm>

namespace Spinewise {
    enum class CurvePattern {
        C,
        S
    };

    enum class Region {
        Thoracic,
        Thoracolumbar,
        Lumbar
    };

    enum class Direction {
        Left,
        Right
    };

    struct VertebraRange {
        int start = 0;
        int end = 0;
    };

    inline VertebraRange primaryCurveRange(Region region) {
        if (region == Region::Lumbar) return {0, 4};
        if (region == Region::Thoracolumbar) return {2, 11};
        return {5, 16};
    }

    inline VertebraRange secondaryCurveRange(Region primaryRegion) {
        if (primaryRegion == Region::Lumbar) return {5, 16};
        if (primaryRegion == Region::Thoracolumbar) return {12, 16};
        return {0, 4};
    }

    struct SpineParams {
        CurvePattern pattern = CurvePattern::C;
        Region       primaryRegion = Region::Thoracic;
        Direction    primaryDirection = Direction::Right;

        float        primaryCobb = 0.0f;

        float        secondaryCobb = 0.0f;

        void clampValues() {
            primaryCobb = std::clamp(primaryCobb, 0.0f, 70.0f);
            secondaryCobb = std::clamp(secondaryCobb, 0.0f, 70.0f);
        }

        bool isScoliosis() const {
            return primaryCobb > 0.001f || (pattern == CurvePattern::S && secondaryCobb > 0.001f);
        }
    };

}