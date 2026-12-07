#pragma once

#include "core/Screen.h"

class AboutScreen : public Screen
{
public:
    explicit AboutScreen(App& app) : Screen(app) {}

    const char* name() const override { return "About & Credits"; }
    void drawUI() override;
};