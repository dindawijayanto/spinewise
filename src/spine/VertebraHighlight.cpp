#include "spine/VertebraHighlight.h"
#include <cmath>
#include <algorithm>

namespace Spinewise {

    bool SpineHighlightState::isVertebraAffected(int id) const {
        if (id < 0 || id >= static_cast<int>(vertebraHighlights.size())) return false;
        return vertebraHighlights[id].isAffected;
    }

    bool SpineHighlightState::isApex(int id) const {
        if (id < 0 || id >= static_cast<int>(vertebraHighlights.size())) return false;
        return vertebraHighlights[id].isApex;
    }

    VertebraHighlightType SpineHighlightState::getHighlightType(int id) const {
        if (id < 0 || id >= static_cast<int>(vertebraHighlights.size())) return VertebraHighlightType::None;
        return vertebraHighlights[id].type;
    }

    SpineHighlightState SpineHighlightEvaluator::evaluate(
        const SpineParams& params,
        const std::vector<Vertebra>& vertebrae,
        const HighlightParams& highlightParams)
    {
        SpineHighlightState state;
        const size_t count = vertebrae.size();
        state.vertebraHighlights.resize(count);

        for (size_t i = 0; i < count; ++i) {
            state.vertebraHighlights[i].vertebraId = vertebrae[i].id;
            state.vertebraHighlights[i].name = vertebrae[i].name;
            state.vertebraHighlights[i].type = VertebraHighlightType::None;
            state.vertebraHighlights[i].isAffected = false;
            state.vertebraHighlights[i].isApex = false;

            // Default base color matching SpineLabScreen (Lumbar cyan, Thoracic bone white, Cervical amber)
            if (vertebrae[i].id <= 4)
                state.vertebraHighlights[i].color = kLumbarAnatomicalColor;
            else if (vertebrae[i].id <= 16)
                state.vertebraHighlights[i].color = glm::vec3(0.9f, 0.9f, 0.95f);
            else
                state.vertebraHighlights[i].color = kCervicalAnatomicalColor;
        }

        // 1. Placeholder / manual testing mode
        if (highlightParams.usePlaceholderData) {
            state.primaryConvexDirection = highlightParams.placeholderConvexDirection;
            state.primaryConcaveDirection = (highlightParams.placeholderConvexDirection == Direction::Right)
                ? Direction::Left : Direction::Right;

            for (int id : highlightParams.placeholderAffectedIds) {
                if (id >= 0 && id < static_cast<int>(count)) {
                    state.vertebraHighlights[id].isAffected = true;
                    state.vertebraHighlights[id].type = VertebraHighlightType::Affected;
                    if (highlightParams.enableVertebraHighlight) {
                        state.vertebraHighlights[id].color = highlightParams.affectedColor;
                    }
                }
            }

            int apexId = highlightParams.placeholderApexId;
            if (apexId >= 0 && apexId < static_cast<int>(count)) {
                state.primaryApexId = apexId;
                state.primaryApexName = vertebrae[apexId].name;
                state.vertebraHighlights[apexId].isApex = true;
                state.vertebraHighlights[apexId].type = VertebraHighlightType::Apex;
                if (highlightParams.enableApexHighlight) {
                    state.vertebraHighlights[apexId].color = highlightParams.apexColor;
                }
            }
            state.affectedRangeText = "Placeholder (Mode Testing)";
            return state;
        }

        // 2. Real deformation-driven highlight evaluation
        state.primaryConvexDirection = params.primaryDirection;
        state.primaryConcaveDirection = (params.primaryDirection == Direction::Right)
            ? Direction::Left : Direction::Right;

        const bool primaryActive = params.primaryCobb > 0.001f;
        const bool secondaryActive = params.pattern == CurvePattern::S && params.secondaryCobb > 0.001f;

        if (!primaryActive && !secondaryActive) {
            state.affectedRangeText = "Tidak Ada Kurva Skoliosis";
            return state;
        }

        // Determine affected range for Primary Curve
        const VertebraRange primaryRange = primaryCurveRange(params.primaryRegion);
        const int pStart = primaryRange.start;
        const int pEnd = primaryRange.end;

        if (primaryActive) {
            for (int i = pStart; i <= pEnd; ++i) {
                if (i >= 0 && i < static_cast<int>(count)) {
                    state.vertebraHighlights[i].isAffected = true;
                    state.vertebraHighlights[i].type = VertebraHighlightType::Affected;
                }
            }

            constexpr float kMinDisplacementThreshold = 1e-4f;
            float maxDisplacement = kMinDisplacementThreshold;
            int primaryApex = -1;
            for (int i = pStart; i <= pEnd; ++i) {
                if (i >= 0 && i < static_cast<int>(count)) {
                    float disp = std::abs(vertebrae[i].targetPosition.x - vertebrae[i].basePosition.x);
                    if (disp > maxDisplacement) {
                        maxDisplacement = disp;
                        primaryApex = i;
                    }
                }
            }

            if (primaryApex >= 0 && primaryApex < static_cast<int>(count)) {
                state.primaryApexId = primaryApex;
                state.primaryApexName = vertebrae[primaryApex].name;
                state.vertebraHighlights[primaryApex].isApex = true;
                state.vertebraHighlights[primaryApex].type = VertebraHighlightType::Apex;
            }
        }

        // Secondary curve handling for S-shaped pattern (menjamin tidak ada overlap dengan primary region)
        if (params.pattern == CurvePattern::S && params.secondaryCobb > 0.001f) {
            const VertebraRange secondaryRange = secondaryCurveRange(params.primaryRegion);
            const int sStart = secondaryRange.start;
            const int sEnd = secondaryRange.end;

            for (int i = sStart; i <= sEnd; ++i) {
                if (i >= 0 && i < static_cast<int>(count)) {
                    state.vertebraHighlights[i].isAffected = true;
                    if (state.vertebraHighlights[i].type == VertebraHighlightType::None) {
                        state.vertebraHighlights[i].type = VertebraHighlightType::Affected;
                    }
                }
            }

            constexpr float kMinDisplacementThreshold = 1e-4f;
            float maxSDisp = kMinDisplacementThreshold;
            int secondaryApex = -1;
            for (int i = sStart; i <= sEnd; ++i) {
                if (i >= 0 && i < static_cast<int>(count)) {
                    float disp = std::abs(vertebrae[i].targetPosition.x - vertebrae[i].basePosition.x);
                    if (disp > maxSDisp) {
                        maxSDisp = disp;
                        secondaryApex = i;
                    }
                }
            }

            if (secondaryApex >= 0 && secondaryApex < static_cast<int>(count)) {
                state.secondaryApexId = secondaryApex;
                state.secondaryApexName = vertebrae[secondaryApex].name;
                state.vertebraHighlights[secondaryApex].isApex = true;
                state.vertebraHighlights[secondaryApex].type = VertebraHighlightType::Apex;
            }
        }

        // Assign colors based on final priority (Apex > Affected > Base)
        for (size_t i = 0; i < count; ++i) {
            auto& vInfo = state.vertebraHighlights[i];
            if (vInfo.isApex && highlightParams.enableApexHighlight) {
                vInfo.color = highlightParams.apexColor;
            } else if (vInfo.isAffected && highlightParams.enableVertebraHighlight) {
                vInfo.color = highlightParams.affectedColor;
            }
        }

        // Format affected range text
        if (primaryActive) {
            if (pStart < static_cast<int>(count) && pEnd < static_cast<int>(count)) {
                state.affectedRangeText = vertebrae[pEnd].name + " - " + vertebrae[pStart].name;
            }
        } else if (secondaryActive) {
            const VertebraRange secondaryRange = secondaryCurveRange(params.primaryRegion);
            state.affectedRangeText = vertebrae[secondaryRange.end].name + " - " + vertebrae[secondaryRange.start].name;
        }

        return state;
    }

} // namespace Spinewise
