
#pragma once

#include <windows.h>
#include <commctrl.h>

// Клас панелі інструментів
class Toolbar
{
private:
    HWND hToolbar = nullptr;
    HIMAGELIST hImages = nullptr;

public:
    Toolbar() = default;
    ~Toolbar();

    Toolbar(const Toolbar&) = delete;
    Toolbar& operator=(const Toolbar&) = delete;

    bool Create(HWND hParent, HINSTANCE hInstance);

    void Resize();
    void Destroy();
};
