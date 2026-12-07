#pragma once

#include "data/EducationData.h"
#include "spine/SpineParams.h"

namespace ui
{
    // Menampilkan penjelasan biomekanika berdasarkan parameter aktif + daftar referensi JSON.
    void drawExplanationAndReferences(const Spinewise::EducationContent& edu,
        const Spinewise::SpineParams* activeParams = nullptr);
} // namespace ui