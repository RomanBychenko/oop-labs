
#include "shape.h"

// Збереження координат об'єкта
void Shape::Set(long x1, long y1, long x2, long y2)
{
    xs1 = x1;
    ys1 = y1;
    xs2 = x2;
    ys2 = y2;
}

// Визначення меж фігури незалежно від напрямку малювання
RECT Shape::GetBounds() const
{
    RECT bounds;

    bounds.left = (xs1 < xs2) ? xs1 : xs2;
    bounds.top = (ys1 < ys2) ? ys1 : ys2;
    bounds.right = (xs1 > xs2) ? xs1 : xs2;
    bounds.bottom = (ys1 > ys2) ? ys1 : ys2;

    return bounds;
}

// Малювання фігури із заданим стилем пера та пензлем
void Shape::DrawWithStyle(HDC hdc, int penStyle, HBRUSH brush)
{
    HPEN pen = CreatePen(penStyle, 1, RGB(0, 0, 0));

    if (!pen)
        return;

    int savedDC = SaveDC(hdc);

    if (savedDC == 0)
    {
        DeleteObject(pen);
        return;
    }

    SelectObject(hdc, pen);
    SelectObject(hdc, brush);

    SetBkMode(hdc, TRANSPARENT);

    DrawGeometry(hdc);

    RestoreDC(hdc, savedDC);
    DeleteObject(pen);
}

// Гумовий слід - чорна суцільна лінія без заповнення
void Shape::ShowPreview(HDC hdc)
{
    DrawWithStyle(hdc, PS_SOLID,
        (HBRUSH)GetStockObject(NULL_BRUSH));
}

// Крапка
void PointShape::DrawGeometry(HDC hdc)
{
    SetPixel(hdc, xs1, ys1, RGB(0, 0, 0));
}

void PointShape::Show(HDC hdc)
{
    DrawGeometry(hdc);
}

// Лінія
void LineShape::DrawGeometry(HDC hdc)
{
    MoveToEx(hdc, xs1, ys1, nullptr);
    LineTo(hdc, xs2, ys2);
}

void LineShape::Show(HDC hdc)
{
    DrawWithStyle(hdc, PS_SOLID,
        (HBRUSH)GetStockObject(NULL_BRUSH));
}

// Прямокутник
void RectShape::DrawGeometry(HDC hdc)
{
    RECT bounds = GetBounds();

    Rectangle(hdc, bounds.left, bounds.top,
        bounds.right, bounds.bottom);
}

void RectShape::Show(HDC hdc)
{
    DrawWithStyle(hdc, PS_SOLID,
        (HBRUSH)GetStockObject(NULL_BRUSH));
}

// Еліпс
void EllipseShape::DrawGeometry(HDC hdc)
{
    RECT bounds = GetBounds();

    Ellipse(hdc, bounds.left, bounds.top,
        bounds.right, bounds.bottom);
}

void EllipseShape::Show(HDC hdc)
{
    HBRUSH brush = CreateSolidBrush(RGB(255, 192, 203));

    if (!brush)
        return;

    DrawWithStyle(hdc, PS_SOLID, brush);

    DeleteObject(brush);
}
