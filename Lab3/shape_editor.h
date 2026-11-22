
#pragma once

#include <windows.h>

class Shape;
class ShapeEditor;

// Головний клас графічного редактора
class ShapeObjectsEditor
{
private:
    static constexpr int MAX_SHAPES = 104;

    Shape* pcshape[MAX_SHAPES] = {};
    int count = 0;

    ShapeEditor* pse = nullptr;

    void SwitchEditor(HWND hWnd,
        ShapeEditor* newEditor, const wchar_t* title);

public:
    ShapeObjectsEditor();
    ~ShapeObjectsEditor();

    ShapeObjectsEditor(const ShapeObjectsEditor&) = delete;
    ShapeObjectsEditor& operator=(const ShapeObjectsEditor&) = delete;

    void StartPointEditor(HWND hWnd);
    void StartLineEditor(HWND hWnd);
    void StartRectEditor(HWND hWnd);
    void StartEllipseEditor(HWND hWnd);

    void OnLBdown(HWND hWnd, POINT point);
    void OnLBup(HWND hWnd, POINT point);
    void OnMouseMove(HWND hWnd, POINT point);
    void OnPaint(HDC hdc);

    void OnCancel(HWND hWnd);
};
