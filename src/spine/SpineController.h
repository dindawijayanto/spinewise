#pragma once

#include "spine/SpineDeformer.h"
#include "spine/SpineParams.h"

#include <vector>

namespace Spinewise {

    // Owner: Dinda (UI & Integration)
    // Satu-satunya sumber parameter skoliosis aktif di aplikasi.
    // Dimiliki App, dipakai bersama oleh semua screen:
    //   - Spine Lab menulis input panel lewat apply(SpineParams)
    //   - Posture Lab / Menu membaca params() untuk ditampilkan atau dianimasikan
    class SpineController {
    public:
        SpineController() = default;

        // Validasi (clamp 0..70) lalu terapkan ke deformer.
        // secondaryCobb tetap disimpan walau pola C, supaya tidak hilang saat user ganti C <-> S.
        // animate = true memutar transisi normal -> melengkung (1,5 detik).
        void apply(const SpineParams& params, bool animate = false);

        // Putar ulang transisi dari spine normal ke parameter aktif.
        void replayTransition();

        // Kembali ke spine normal (semua Cobb angle 0).
        void reset();

        void update(float dt);

        const SpineParams& params() const { return m_params; }
        const std::vector<Vertebra>& vertebrae() const { return m_deformer.getVertebrae(); }

        // Naik setiap kali parameter berubah, supaya screen lain tahu perlu sinkron ulang.
        unsigned int revision() const { return m_revision; }

    private:
        SpineParams m_params{};
        SpineDeformer m_deformer;
        unsigned int m_revision = 0;
    };

} // namespace Spinewise
