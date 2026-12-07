#pragma once

#include <string>
#include <vector>

namespace Spinewise
{
    struct RegionEducation
    {
        std::string id;
        std::string name;
        std::string vertebrae;
        std::string summary;
        std::string biomechanics;
    };

    struct PatternEducation
    {
        std::string id;
        std::string title;
        std::string description;
    };

    struct CobbCategoryInfo
    {
        std::string range;
        std::string label;
        std::string note;
    };

    struct ReferenceItem
    {
        std::string title;
        std::string source;
    };

    struct TeamMemberInfo
    {
        std::string name;
        std::string nim;
        std::string role;
    };

    struct AssetCreditInfo
    {
        std::string name;
        std::string author;
        std::string license;
        std::string note;
    };

    struct LibraryCreditInfo
    {
        std::string name;
        std::string version;
        std::string license;
        std::string purpose;
    };

    struct EducationContent
    {
        std::string disclaimer;
        std::vector<RegionEducation> regions;
        std::vector<PatternEducation> patterns;
        std::vector<CobbCategoryInfo> cobbCategories;
        std::vector<ReferenceItem> references;

        std::string appTitle = "SPINEWISE";
        std::string course = "Komputer Grafis - A";
        std::string teamName = "Ayo Bikin Roblox";
        std::vector<TeamMemberInfo> members;
        std::vector<AssetCreditInfo> assets;
        std::vector<LibraryCreditInfo> libraries;

        bool loadedFromDisk = false;
        std::string loadStatus;

        const RegionEducation* findRegion(const std::string& id) const;
        const PatternEducation* findPattern(const std::string& id) const;
        const CobbCategoryInfo* classifyCobb(float cobbDeg) const;
    };

    EducationContent loadEducationContent();
} // namespace Spinewise