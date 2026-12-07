#include "data/EducationData.h"

#include "core/AssetPath.h"

#include <nlohmann/json.hpp>

#include <fstream>

namespace Spinewise
{
    const RegionEducation* EducationContent::findRegion(const std::string& id) const
    {
        for (const auto& r : regions)
        {
            if (r.id == id)
                return &r;
        }
        return nullptr;
    }

    const PatternEducation* EducationContent::findPattern(const std::string& id) const
    {
        for (const auto& p : patterns)
        {
            if (p.id == id)
                return &p;
        }
        return nullptr;
    }

    const CobbCategoryInfo* EducationContent::classifyCobb(float cobbDeg) const
    {
        if (cobbCategories.empty())
            return nullptr;

        if (cobbDeg < 10.0f)
            return &cobbCategories[0];
        if (cobbDeg < 25.0f && cobbCategories.size() > 1)
            return &cobbCategories[1];
        if (cobbDeg <= 40.0f && cobbCategories.size() > 2)
            return &cobbCategories[2];
        return &cobbCategories.back();
    }

    namespace
    {
        void populateFallback(EducationContent& out)
        {
            out.disclaimer = "Visualisasi ini disusun untuk tujuan edukasi konsep anatomi dan biomekanika tulang belakang, "
                "bukan merupakan alat diagnosis maupun panduan terapi medis.";

            out.regions = {
                { "cervical", "Cervical Spine", "C1 - C7 (7 Ruas Leher)",
                  "Bagian paling atas tulang belakang di area leher yang menopang kepala dan melindungi sumsum tulang belakang.",
                  "Melakukan penyesuaian kompensatoris agar posisi kepala tetap sejajar." },
                { "thoracic", "Thoracic Spine", "T1 - T12 (12 Ruas Punggung Atas)",
                  "Segmen terpanjang yang terhubung dengan tulang rusuk (rib cage).",
                  "Lokasi tersering kurva utama skoliosis struktural yang memengaruhi kemiringan bahu." },
                { "lumbar", "Lumbar Spine", "L1 - L5 (5 Ruas Punggung Bawah)",
                  "Ruas tulang belakang bagian bawah di atas sacrum dengan ukuran terbesar untuk menopang beban tubuh.",
                  "Berkaitan langsung dengan kemiringan pelvis dalam menjaga keseimbangan tubuh." }
            };

            out.patterns = {
                { "C", "Kurva C (Single Curve)", "Kelengkungan ke satu arah menyerupai huruf C." },
                { "S", "Kurva S (Double Curve)", "Kurva utama disertai kurva kompensatoris berlawanan arah." }
            };

            out.cobbCategories = {
                { "< 10 deg", "Variasi Postural Normal", "Di bawah ambang klinis skoliosis." },
                { "10 - 24 deg", "Kurva Ringan (Mild)", "Deviasi ringan mulai teramati." },
                { "25 - 40 deg", "Kurva Sedang (Moderate)", "Asimetri bahu atau pinggul lebih tampak." },
                { "> 40 deg", "Kurva Berat (Severe)", "Deviasi struktural signifikan." }
            };

            out.references = {
                { "2016 SOSORT Guidelines: Orthopaedic and Rehabilitation Treatment of Idiopathic Scoliosis", "Negrini et al., 2018" },
                { "Scoliosis Research Society (SRS) - Cobb Angle Standards", "srs.org" },
                { "Z-Anatomy & BodyParts3D Open-Source 3D Human Anatomy Dataset", "DBCLS - CC BY-SA" }
            };

            out.members = {
                { "Dinda Anggraini Wijayanto", "245150207111090", "UI / UX, Menu & Integrasi Panel" },
                { "Rafiqi Abyan Rasyadan", "245150207111099", "Anatomi 3D, Animasi Postur & Konten Edukasi" },
                { "Dealova Nabila Salmah", "245150201111048", "Spine Lab & Deformasi Kurva Skoliosis" },
                { "Diny Eka Zharafah", "245150207111088", "Sistem Rendering, Kamera & Pencahayaan" }
            };

            out.assets = {
                { "Model Kerangka Manusia 3D (Skeletons.obj)", "Z-Anatomy / BodyParts3D (DBCLS)", "CC BY-SA 2.1 JP / 4.0",
                  "Mesh anatomi kerangka manusia yang diorganisasi untuk visualisasi edukasi." }
            };

            out.libraries = {
                { "GLFW", "3.x", "zlib/libpng License", "Windowing, konteks OpenGL, dan input." },
                { "GLAD", "OpenGL 3.3 Core", "MIT / Public Domain (CC0)", "OpenGL function loader." },
                { "GLM", "1.x", "Happy Bunny / MIT License", "Matematika vektor & matriks 3D." },
                { "Dear ImGui", "1.9x", "MIT License", "Immediate-mode GUI." },
                { "tinyobjloader", "2.x", "MIT License", "Wavefront OBJ parser." },
                { "nlohmann/json", "3.x", "MIT License", "JSON parser untuk konten edukasi & credits." }
            };
        }
    } // namespace

    EducationContent loadEducationContent()
    {
        EducationContent content;
        populateFallback(content);

        bool eduOk = false;
        bool credOk = false;

        try
        {
            const std::string eduPath = resolveAssetPath("assets/data/education.json");
            std::ifstream f(eduPath);
            if (f.is_open())
            {
                const nlohmann::json j = nlohmann::json::parse(f);

                if (j.contains("disclaimer") && j["disclaimer"].is_string())
                    content.disclaimer = j["disclaimer"].get<std::string>();

                if (j.contains("regions") && j["regions"].is_array())
                {
                    content.regions.clear();
                    for (const auto& item : j["regions"])
                    {
                        RegionEducation r;
                        r.id = item.value("id", "");
                        r.name = item.value("name", "");
                        r.vertebrae = item.value("vertebrae", "");
                        r.summary = item.value("summary", "");
                        r.biomechanics = item.value("biomechanics", "");
                        content.regions.push_back(std::move(r));
                    }
                }

                if (j.contains("patterns") && j["patterns"].is_array())
                {
                    content.patterns.clear();
                    for (const auto& item : j["patterns"])
                    {
                        PatternEducation p;
                        p.id = item.value("id", "");
                        p.title = item.value("title", "");
                        p.description = item.value("description", "");
                        content.patterns.push_back(std::move(p));
                    }
                }

                if (j.contains("cobbCategories") && j["cobbCategories"].is_array())
                {
                    content.cobbCategories.clear();
                    for (const auto& item : j["cobbCategories"])
                    {
                        CobbCategoryInfo c;
                        c.range = item.value("range", "");
                        c.label = item.value("label", "");
                        c.note = item.value("note", "");
                        content.cobbCategories.push_back(std::move(c));
                    }
                }

                if (j.contains("references") && j["references"].is_array())
                {
                    content.references.clear();
                    for (const auto& item : j["references"])
                    {
                        ReferenceItem ref;
                        ref.title = item.value("title", "");
                        ref.source = item.value("source", "");
                        content.references.push_back(std::move(ref));
                    }
                }
                eduOk = true;
            }
        }
        catch (const std::exception& e)
        {
            content.loadStatus = std::string("Peringatan education.json: ") + e.what();
        }

        try
        {
            const std::string credPath = resolveAssetPath("assets/data/credits.json");
            std::ifstream f(credPath);
            if (f.is_open())
            {
                const nlohmann::json j = nlohmann::json::parse(f);
                content.appTitle = j.value("appTitle", content.appTitle);
                content.course = j.value("course", content.course);
                content.teamName = j.value("teamName", content.teamName);

                if (j.contains("members") && j["members"].is_array())
                {
                    content.members.clear();
                    for (const auto& item : j["members"])
                    {
                        TeamMemberInfo m;
                        m.name = item.value("name", "");
                        m.nim = item.value("nim", "");
                        m.role = item.value("role", "");
                        content.members.push_back(std::move(m));
                    }
                }

                if (j.contains("assets") && j["assets"].is_array())
                {
                    content.assets.clear();
                    for (const auto& item : j["assets"])
                    {
                        AssetCreditInfo a;
                        a.name = item.value("name", "");
                        a.author = item.value("author", "");
                        a.license = item.value("license", "");
                        a.note = item.value("note", "");
                        content.assets.push_back(std::move(a));
                    }
                }

                if (j.contains("libraries") && j["libraries"].is_array())
                {
                    content.libraries.clear();
                    for (const auto& item : j["libraries"])
                    {
                        LibraryCreditInfo lib;
                        lib.name = item.value("name", "");
                        lib.version = item.value("version", "");
                        lib.license = item.value("license", "");
                        lib.purpose = item.value("purpose", "");
                        content.libraries.push_back(std::move(lib));
                    }
                }
                credOk = true;
            }
        }
        catch (const std::exception& e)
        {
            if (!content.loadStatus.empty()) content.loadStatus += " | ";
            content.loadStatus += std::string("Peringatan credits.json: ") + e.what();
        }

        content.loadedFromDisk = (eduOk && credOk);
        if (content.loadedFromDisk)
        {
            content.loadStatus = "Data edukasi & credits dimuat dari JSON lokal.";
        }

        return content;
    }
} // namespace Spinewise