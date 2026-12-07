#include "ui/EducationPanel.h"

#include <imgui.h>

namespace ui
{
    void drawExplanationAndReferences(const Spinewise::EducationContent& edu,
        const Spinewise::SpineParams* activeParams)
    {
        if (ImGui::CollapsingHeader("Penjelasan & Referensi Edukasi", ImGuiTreeNodeFlags_DefaultOpen))
        {
            if (activeParams != nullptr)
            {
                const char* patId = (activeParams->pattern == Spinewise::CurvePattern::C) ? "C" : "S";
                if (const auto* pat = edu.findPattern(patId))
                {
                    ImGui::TextColored(ImVec4(0.25f, 0.82f, 0.95f, 1.0f), "%s", pat->title.c_str());
                    ImGui::TextWrapped("%s", pat->description.c_str());
                    ImGui::Spacing();
                }

                if (const auto* cat = edu.classifyCobb(activeParams->primaryCobb))
                {
                    ImGui::TextColored(ImVec4(0.95f, 0.78f, 0.28f, 1.0f), "Kategori Cobb (%s): %s",
                        cat->range.c_str(), cat->label.c_str());
                    ImGui::TextWrapped("%s", cat->note.c_str());
                    ImGui::Spacing();
                }
            }

            if (ImGui::TreeNode("Daftar Referensi Ilmiah"))
            {
                for (const auto& ref : edu.references)
                {
                    ImGui::Bullet();
                    ImGui::TextWrapped("%s", ref.title.c_str());
                    ImGui::Indent();
                    ImGui::TextDisabled("%s", ref.source.c_str());
                    ImGui::Unindent();
                }
                ImGui::TreePop();
            }

            ImGui::Spacing();
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.75f, 0.75f, 0.75f, 1.0f));
            ImGui::TextWrapped("%s", edu.disclaimer.c_str());
            ImGui::PopStyleColor();
        }
    }
} // namespace ui