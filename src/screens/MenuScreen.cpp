#include "screens/MenuScreen.h"

#include "core/App.h"

#include <imgui.h>

namespace
{
const char* patternLabel(Spinewise::CurvePattern p)
{
    return p == Spinewise::CurvePattern::C ? "C-shaped" : "S-shaped";
}

const char* regionLabel(Spinewise::Region r)
{
    switch (r)
    {
    case Spinewise::Region::Thoracic:      return "Thoracic";
    case Spinewise::Region::Thoracolumbar: return "Thoracolumbar";
    case Spinewise::Region::Lumbar:        return "Lumbar";
    }
    return "-";
}

// Tombol menu besar + deskripsi singkat di bawahnya
bool menuEntry(const char* label, const char* description)
{
    const bool clicked = ImGui::Button(label, ImVec2(-1.0f, 40.0f));
    ImGui::TextDisabled("%s", description);
    ImGui::Spacing();
    return clicked;
}
} // namespace

void MenuScreen::drawUI()
{
    const ImGuiViewport* vp = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(vp->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(420.0f, 0.0f), ImGuiCond_Always);

    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings;
    if (ImGui::Begin("SPINEWISE", nullptr, flags))
    {
        ImGui::TextWrapped("Aplikasi edukasi 3D interaktif tentang anatomi tulang belakang dan skoliosis.");
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        if (menuEntry("Skeleton Explorer", "Lihat letak tulang belakang di kerangka tubuh."))
            m_app.switchTo(ScreenId::SkeletonExplorer);
        if (menuEntry("Spine Lab", "Atur pola, region, arah, dan Cobb angle kurva."))
            m_app.switchTo(ScreenId::SpineLab);
        if (menuEntry("Posture Lab", "Animasi pengaruh kurva ke bahu dan pelvis."))
            m_app.switchTo(ScreenId::PostureLab);

        // Parameter aktif dari SpineController (dipakai bersama Spine Lab & Posture Lab)
        ImGui::SeparatorText("Parameter aktif");
        const Spinewise::SpineParams& p = m_app.spine().params();
        if (p.primaryCobb <= 0.0f && !(p.pattern == Spinewise::CurvePattern::S && p.secondaryCobb > 0.0f))
        {
            ImGui::TextDisabled("Spine normal. Atur kurva di Spine Lab.");
        }
        else
        {
            ImGui::Text("%s, %s %s, %.0f deg", patternLabel(p.pattern), regionLabel(p.primaryRegion),
                        p.primaryDirection == Spinewise::Direction::Left ? "kiri" : "kanan", p.primaryCobb);
            if (p.pattern == Spinewise::CurvePattern::S)
                ImGui::Text("Kurva sekunder: %.0f deg", p.secondaryCobb);
            if (ImGui::SmallButton("Reset ke normal"))
                m_app.spine().reset();
        }

        ImGui::Spacing();
        if (ImGui::Button("About & Credits", ImVec2(-1.0f, 36.0f)))
        {
            m_app.switchTo(ScreenId::About);
        }

        ImGui::Spacing();
        if (ImGui::Button("Keluar", ImVec2(-1.0f, 36.0f)))
        {
            m_app.quit();
        }

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::TextWrapped("%s", m_app.education().disclaimer.c_str());
    }
    ImGui::End();
}
