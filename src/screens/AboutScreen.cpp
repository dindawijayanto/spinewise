#include "screens/AboutScreen.h"

#include "core/App.h"

#include <imgui.h>

void AboutScreen::drawUI()
{
    const ImGuiViewport* vp = ImGui::GetMainViewport();
    const float winW = vp->Size.x * 0.72f;
    const float winH = vp->Size.y * 0.84f;

    ImGui::SetNextWindowPos(vp->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(winW, winH), ImGuiCond_Always);

    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings;

    if (ImGui::Begin("About & Credits - SPINEWISE", nullptr, flags))
    {
        const auto& edu = m_app.education();

        ImGui::TextColored(ImVec4(0.25f, 0.82f, 0.95f, 1.0f), "%s — Visualisasi Edukasi Anatomi & Skoliosis 3D",
            edu.appTitle.c_str());
        ImGui::Text("Kelompok: %s  |  Mata Kuliah: %s", edu.teamName.c_str(), edu.course.c_str());
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        const float footerHeight = 46.0f;
        if (ImGui::BeginChild("CreditsScrollRegion", ImVec2(0.0f, -footerHeight), true))
        {
            // 1. Anggota Tim
            ImGui::SeparatorText("Anggota Tim Pengembang");
            if (ImGui::BeginTable("MembersTable", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchProp))
            {
                ImGui::TableSetupColumn("Nama Lengkap", ImGuiTableColumnFlags_WidthStretch, 0.42f);
                ImGui::TableSetupColumn("NIM", ImGuiTableColumnFlags_WidthStretch, 0.24f);
                ImGui::TableSetupColumn("Kontribusi", ImGuiTableColumnFlags_WidthStretch, 0.34f);
                ImGui::TableHeadersRow();

                for (const auto& m : edu.members)
                {
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::TextUnformatted(m.name.c_str());
                    ImGui::TableSetColumnIndex(1);
                    ImGui::TextUnformatted(m.nim.c_str());
                    ImGui::TableSetColumnIndex(2);
                    ImGui::TextWrapped("%s", m.role.c_str());
                }
                ImGui::EndTable();
            }

            ImGui::Spacing();
            ImGui::Spacing();

            // 2. Atribusi Aset 3D
            ImGui::SeparatorText("Atribusi Aset 3D");
            for (const auto& asset : edu.assets)
            {
                ImGui::BulletText("%s", asset.name.c_str());
                ImGui::Indent();
                ImGui::Text("Sumber / Pembuat : %s", asset.author.c_str());
                ImGui::TextColored(ImVec4(0.95f, 0.78f, 0.28f, 1.0f), "Lisensi          : %s", asset.license.c_str());
                ImGui::TextWrapped("%s", asset.note.c_str());
                ImGui::Unindent();
                ImGui::Spacing();
            }

            ImGui::Spacing();

            // 3. Lisensi Library Open-Source
            ImGui::SeparatorText("Library Pihak Ketiga & Lisensi");
            if (ImGui::BeginTable("LibrariesTable", 4, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchProp))
            {
                ImGui::TableSetupColumn("Library", ImGuiTableColumnFlags_WidthStretch, 0.22f);
                ImGui::TableSetupColumn("Versi", ImGuiTableColumnFlags_WidthStretch, 0.16f);
                ImGui::TableSetupColumn("Lisensi", ImGuiTableColumnFlags_WidthStretch, 0.26f);
                ImGui::TableSetupColumn("Kegunaan", ImGuiTableColumnFlags_WidthStretch, 0.36f);
                ImGui::TableHeadersRow();

                for (const auto& lib : edu.libraries)
                {
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::TextUnformatted(lib.name.c_str());
                    ImGui::TableSetColumnIndex(1);
                    ImGui::TextUnformatted(lib.version.c_str());
                    ImGui::TableSetColumnIndex(2);
                    ImGui::TextColored(ImVec4(0.45f, 0.88f, 0.62f, 1.0f), "%s", lib.license.c_str());
                    ImGui::TableSetColumnIndex(3);
                    ImGui::TextWrapped("%s", lib.purpose.c_str());
                }
                ImGui::EndTable();
            }

            ImGui::Spacing();
            ImGui::SeparatorText("Disclaimer Edukasi");
            ImGui::TextWrapped("%s", edu.disclaimer.c_str());
        }
        ImGui::EndChild();

        ImGui::Spacing();
        if (ImGui::Button("Kembali ke Menu", ImVec2(-1.0f, 32.0f)))
        {
            m_app.switchTo(ScreenId::Menu);
        }
    }
    ImGui::End();
}