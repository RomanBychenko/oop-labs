
#pragma once

#include "shape.h"

// Базовий абстрактний клас редактора
class Editor
{
public:
    virtual ~Editor() = default;

    virtual void OnLBdown(HWND hWnd, POINT point) = 0;
    virtual void OnLBup(HWND hWnd, POINT point) = 0;
    virtual void OnMouseMove(HWND hWnd, POINT point) = 0;
    virtual void OnPaint(HDC hdc) = 0;
};

// Спільна логіка введення графічних об'єктів
class ShapeEditor : public Editor
{
private:
    Shape* currentShape = nullptr;
    POINT startPoint = {};
    bool dragging = false;

protected:
    virtual Shape* CreateShape() const = 0;

    virtual void SetCoordinates(
        Shape& shape, POINT start, POINT end) const;

public:
    ShapeEditor() = default;
    ~ShapeEditor() override;

    ShapeEditor(const ShapeEditor&) = delete;
    ShapeEditor& operator=(const ShapeEditor&) = delete;

    void OnLBdown(HWND hWnd, POINT point) override;
    void OnLBup(HWND hWnd, POINT point) override;
    void OnMouseMove(HWND hWnd, POINT point) override;
    void OnPaint(HDC hdc) override;

    Shape* TakeShape();
    void Cancel(HWND hWnd);
};

// Редактор крапки
class PointEditor : public ShapeEditor
{
protected:
    Shape* CreateShape() const override;

    void SetCoordinates(
        Shape& shape, POINT start, POINT end) const override;
};

// Редактор лінії
class LineEditor : public ShapeEditor
{
protected:
    Shape* CreateShape() const override;
};

// Редактор прямокутника
class RectEditor : public ShapeEditor
{
protected:
    Shape* CreateShape() const override;
};

// Редактор еліпса
class EllipseEditor : public ShapeEditor
{
protected:
    Shape* CreateShape() const override;

    void SetCoordinates(
        Shape& shape, POINT start, POINT end) const override;
};
