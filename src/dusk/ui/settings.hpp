#pragma once
#include "window.hpp"

namespace dusk::ui {

class RemixWindow : public Window {
public:
    RemixWindow();
};

class SettingsWindow : public Window {
public:
    SettingsWindow(bool prelaunch = false);

    void update() override;
    void hide(bool close) override;

protected:
    bool mPrelaunch;
};

}  // namespace dusk::ui
