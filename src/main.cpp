#include "core/App.h"

#include <filesystem>
#include <system_error>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

namespace
{
// Shader dan aset dimuat dengan path relatif ("shaders/...", "assets/...").
// Kalau .exe dijalankan lewat shortcut atau dari folder lain, working directory bisa
// berbeda dari folder .exe. Pindahkan ke folder .exe selama shaders/ ada di sana.
void useExecutableDirAsWorkingDir()
{
#ifdef _WIN32
    wchar_t buffer[MAX_PATH];
    const DWORD len = GetModuleFileNameW(nullptr, buffer, MAX_PATH);
    if (len == 0 || len >= MAX_PATH)
        return;

    namespace fs = std::filesystem;
    const fs::path exeDir = fs::path(buffer).parent_path();
    std::error_code ec;
    if (fs::exists(exeDir / "shaders", ec))
        fs::current_path(exeDir, ec);
#endif
}
} // namespace

int main()
{
    useExecutableDirAsWorkingDir();

    App app;
    return app.run();
}
