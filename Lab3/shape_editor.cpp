
#include "shape_editor.h"
#include "editor.h"
#include "shape.h"

// Створення головного редактора
ShapeObjectsEditor::ShapeObjectsEditor()
{
}

// Звільнення динамічних об'єктів
ShapeObjectsEditor::~ShapeObjectsEditor()
{
    delete pse;

    for (int i = 0; i < count; i++)
    {
        delete pcshape[i];
    }
}

// Перемикання поточного редактора
void ShapeObjectsEditor::SwitchEditor(
    HWND hWnd, ShapeEditor* newEditor)
{
    if (pse)
    {
        pse->Cancel(hWnd);
        delete pse;
    }

    pse = newEditor;

    InvalidateRect(hWnd, nullptr, TRUE);
}

// Вибір крапки
void ShapeObjectsEditor::StartPointEditor(HWND hWnd)
{
    SwitchEditor(hWnd, new PointEditor());
}

// Вибір лінії
void ShapeObjectsEditor::StartLineEditor(HWND hWnd)
{
    SwitchEditor(hWnd, new LineEditor());
}

// Вибір прямокутника
void ShapeObjectsEditor::StartRectEditor(HWND hWnd)
{
    SwitchEditor(hWnd, new RectEditor());
}

// Вибір еліпса
void ShapeObjectsEditor::StartEllipseEditor(HWND hWnd)
{
    SwitchEditor(hWnd, new EllipseEditor());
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
            L"Досягнуто максимальну кількість фігур (104).",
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
