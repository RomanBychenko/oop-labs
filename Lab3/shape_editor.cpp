#include "shape_editor.h"
#include "editor.h"
#include "shape.h"

// Створення динамічного масиву вказівників
ShapeObjectsEditor::ShapeObjectsEditor()
{
    pcshape = new Shape * [MAX_SHAPES] {};
}

// Звільнення динамічної пам'яті
ShapeObjectsEditor::~ShapeObjectsEditor()
{
    delete pse;

    for (int i = 0; i < count; i++)
    {
        delete pcshape[i];
    }

    delete[] pcshape;
}

// Перемикання поточного редактора
void ShapeObjectsEditor::SwitchEditor(
    HWND hWnd, ShapeEditor* newEditor,
    const wchar_t* title)
{
    if (pse)
    {
        pse->Cancel(hWnd);
        delete pse;
    }

    pse = newEditor;

    SetWindowTextW(hWnd, title);

    InvalidateRect(hWnd, nullptr, TRUE);
}

// Вибір крапки
void ShapeObjectsEditor::StartPointEditor(HWND hWnd)
{
    SwitchEditor(hWnd, new PointEditor(),
        L"Lab3 — Крапка");
}

// Вибір лінії
void ShapeObjectsEditor::StartLineEditor(HWND hWnd)
{
    SwitchEditor(hWnd, new LineEditor(),
        L"Lab3 — Лінія");
}

// Вибір прямокутника
void ShapeObjectsEditor::StartRectEditor(HWND hWnd)
{
    SwitchEditor(hWnd, new RectEditor(),
        L"Lab3 — Прямокутник");
}

// Вибір еліпса
void ShapeObjectsEditor::StartEllipseEditor(HWND hWnd)
{
    SwitchEditor(hWnd, new EllipseEditor(),
        L"Lab3 — Еліпс");
}

// Початок введення фігури
void ShapeObjectsEditor::OnLBdown(
    HWND hWnd, POINT point)
{
    if (!pse)
        return;

    if (count >= MAX_SHAPES)
    {
        MessageBoxW(hWnd,
            L"Досягнуто максимальну кількість фігур (103).",
            L"Lab3",
            MB_OK | MB_ICONWARNING);

        return;
    }

    pse->OnLBdown(hWnd, point);
}

// Переміщення миші
void ShapeObjectsEditor::OnMouseMove(
    HWND hWnd, POINT point)
{
    if (pse)
    {
        pse->OnMouseMove(hWnd, point);
    }
}

// Завершення введення та збереження фігури
void ShapeObjectsEditor::OnLBup(
    HWND hWnd, POINT point)
{
    if (!pse)
        return;

    pse->OnLBup(hWnd, point);

    Shape* shape = pse->TakeShape();

    if (!shape)
        return;

    if (count < MAX_SHAPES)
    {
        pcshape[count] = shape;
        count++;
    }
    else
    {
        delete shape;
    }

    InvalidateRect(hWnd, nullptr, TRUE);
}

// Відображення всіх збережених фігур
void ShapeObjectsEditor::OnPaint(HDC hdc)
{
    for (int i = 0; i < count; i++)
    {
        pcshape[i]->Show(hdc);
    }

    // Відображення гумового сліду
    if (pse)
    {
        pse->OnPaint(hdc);
    }
}

// Скасування незавершеного малювання
void ShapeObjectsEditor::OnCancel(HWND hWnd)
{
    if (pse)
    {
        pse->Cancel(hWnd);
    }
}
