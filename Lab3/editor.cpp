#include "editor.h"

// Звільнення незавершеного об'єкта
ShapeEditor::~ShapeEditor()
{
    delete currentShape;
}

// Стандартне введення за двома точками
void ShapeEditor::SetCoordinates(
    Shape& shape, POINT start, POINT end) const
{
    shape.Set(start.x, start.y, end.x, end.y);
}

// Натискання лівої кнопки миші
void ShapeEditor::OnLBdown(HWND hWnd, POINT point)
{
    if (currentShape)
        return;

    startPoint = point;

    currentShape = CreateShape();

    SetCoordinates(*currentShape, startPoint, point);

    dragging = true;

    SetCapture(hWnd);

    if (GetCapture() != hWnd)
    {
        Cancel(hWnd);
        return;
    }

    InvalidateRect(hWnd, nullptr, TRUE);
}

// Переміщення миші
void ShapeEditor::OnMouseMove(HWND hWnd, POINT point)
{
    if (!dragging || !currentShape)
        return;

    SetCoordinates(*currentShape, startPoint, point);

    InvalidateRect(hWnd, nullptr, TRUE);
}

// Відпускання лівої кнопки миші
void ShapeEditor::OnLBup(HWND hWnd, POINT point)
{
    if (!dragging || !currentShape)
        return;

    SetCoordinates(*currentShape, startPoint, point);

    dragging = false;

    if (GetCapture() == hWnd)
        ReleaseCapture();

    InvalidateRect(hWnd, nullptr, TRUE);
}

// Відображення гумового сліду
void ShapeEditor::OnPaint(HDC hdc)
{
    if (dragging && currentShape)
    {
        currentShape->ShowPreview(hdc);
    }
}

// Передавання готової фігури головному редактору
Shape* ShapeEditor::TakeShape()
{
    if (dragging)
        return nullptr;

    Shape* result = currentShape;

    currentShape = nullptr;

    return result;
}

// Скасування незавершеного малювання
void ShapeEditor::Cancel(HWND hWnd)
{
    if (!dragging)
        return;

    dragging = false;

    delete currentShape;
    currentShape = nullptr;

    if (GetCapture() == hWnd)
        ReleaseCapture();

    InvalidateRect(hWnd, nullptr, TRUE);
}

// Створення крапки
Shape* PointEditor::CreateShape() const
{
    return new PointShape();
}

// Крапка визначається однією координатою
void PointEditor::SetCoordinates(
    Shape& shape, POINT start, POINT) const
{
    shape.Set(start.x, start.y, start.x, start.y);
}

// Створення лінії
Shape* LineEditor::CreateShape() const
{
    return new LineShape();
}

// Створення прямокутника
Shape* RectEditor::CreateShape() const
{
    return new RectShape();
}

// Введення прямокутника від центру до кута
void RectEditor::SetCoordinates(
    Shape& shape, POINT start, POINT end) const
{
    long dx = end.x - start.x;
    long dy = end.y - start.y;

    shape.Set(
        start.x - dx,
        start.y - dy,
        end.x,
        end.y
    );
}

// Створення еліпса
Shape* EllipseEditor::CreateShape() const
{
    return new EllipseShape();
}
