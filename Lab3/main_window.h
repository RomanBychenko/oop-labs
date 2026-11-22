
#pragma once

#include <windows.h>
#include "shape_editor.h"
#include "toolbar.h"

// Клас головного вікна програми
class MainWindow
{
private:
    HINSTANCE hInst = nullptr;

    WCHAR szTitle[100] = {};
    WCHAR szWindowClass[100] = {};

    ShapeObjectsEditor shapeEditor;
    Toolbar toolbar;

    // Ідентифікатор поточного інструмента
    int currentTool = 0;

    ATOM RegisterWindowClass();
    BOOL InitInstance(int nCmdShow);
    bool CreateObjectsMenu(HWND hWnd);

    bool OnCommand(HWND hWnd, int command);

    LRESULT OnNotify(NMHDR* header);

    void OnInitMenuPopup(
        HWND hWnd, HMENU popupMenu);

    void OnPaint(HWND hWnd);
    void OnDestroy(HWND hWnd);

    LRESULT HandleMessage(
        HWND hWnd, UINT message,
        WPARAM wParam, LPARAM lParam);

    static LRESULT CALLBACK WndProc(
        HWND hWnd, UINT message,
        WPARAM wParam, LPARAM lParam);

    static INT_PTR CALLBACK About(
        HWND hDlg, UINT message,
        WPARAM wParam, LPARAM lParam);

public:
    int Run(HINSTANCE hInstance, int nCmdShow);
};
