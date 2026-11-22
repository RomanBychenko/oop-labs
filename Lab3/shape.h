#pragma once

#include <windows.h>

// Базовий абстрактний клас графічних об'єктів
class Shape
{
protected:
    long xs1 = 0;
    long ys1 = 0;
    long xs2 = 0;
    long ys2 = 0;

    RECT GetBounds() const;

    virtual void DrawGeometry(HDC hdc) = 0;

    void DrawWithStyle(HDC hdc, int penStyle, HBRUSH brush);

public:
    virtual ~Shape() = default;

    void Set(long x1, long y1, long x2, long y2);

    virtual void Show(HDC hdc) = 0;

    void ShowPreview(HDC hdc);
};

// Крапка
class PointShape : public Shape
{
protected:
    void DrawGeometry(HDC hdc) override;

public:
    void Show(HDC hdc) override;
};

// Лінія
class LineShape : public Shape
{
protected:
    void DrawGeometry(HDC hdc) override;

public:
    void Show(HDC hdc) override;
};

// Прямокутник
class RectShape : public Shape
{
protected:
    void DrawGeometry(HDC hdc) override;

public:
    void Show(HDC hdc) override;
};

// Еліпс
class EllipseShape : public Shape
{
protected:
    void DrawGeometry(HDC hdc) override;

public:
    void Show(HDC hdc) override;
};
