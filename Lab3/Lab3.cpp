#include "framework.h"
#include "Lab3.h"
#include "shape_editor.h"
#include <windowsx.h>

#define MAX_LOADSTRING 100

// Глобальні змінні
HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];

// Головний об'єкт графічного редактора
static ShapeObjectsEditor shapeEditor;

// Оголошення функцій
ATOM MyRegisterClass(HINSTANCE hInstance);
BOOL InitInstance(HINSTANCE, int);
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK About(HWND, UINT, WPARAM, LPARAM);

// Головна функція програми
int APIENTRY wWinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine,
    _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    LoadStringW(hInstance, IDS_APP_TITLE,
        szTitle, MAX_LOADSTRING);

    LoadStringW(hInstance, IDC_LAB3,
        szWindowClass, MAX_LOADSTRING);

    if (!MyRegisterClass(hInstance))
        return 1;

    if (!InitInstance(hInstance, nCmdShow))
        return 1;

    HACCEL hAccelTable = LoadAccelerators(
        hInstance, MAKEINTRESOURCE(IDC_LAB3));

    MSG msg = {};
    BOOL result;

    // Цикл обробки повідомлень Windows
    while ((result = GetMessageW(&msg, nullptr, 0, 0)) > 0)
    {
        if (!hAccelTable ||
            !TranslateAcceleratorW(
                msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    if (result == -1)
        return 1;

    return static_cast<int>(msg.wParam);
}

// Реєстрація класу головного вікна
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex = {};

    wcex.cbSize = sizeof(WNDCLASSEXW);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;

    wcex.hIcon = LoadIcon(
        hInstance, MAKEINTRESOURCE(IDI_LAB3));

    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);

    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_LAB3);
    wcex.lpszClassName = szWindowClass;

    wcex.hIconSm = LoadIcon(
        hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

// Створення головного вікна
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance;

    HWND hWnd = CreateWindowW(
        szWindowClass,
        szTitle,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        900,
        650,
        nullptr,
        nullptr,
        hInstance,
        nullptr);

    if (!hWnd)
        return FALSE;

    // Створення меню графічних об'єктів
    HMENU mainMenu = GetMenu(hWnd);
    HMENU objectsMenu = CreatePopupMenu();

    if (!mainMenu || !objectsMenu)
    {
        if (objectsMenu)
            DestroyMenu(objectsMenu);

        DestroyWindow(hWnd);
        return FALSE;
    }

    AppendMenuW(objectsMenu, MF_STRING,
        IDM_POINT, L"Крапка");

    AppendMenuW(objectsMenu, MF_STRING,
        IDM_LINE, L"Лінія");

    AppendMenuW(objectsMenu, MF_STRING,
        IDM_RECT, L"Прямокутник");

    AppendMenuW(objectsMenu, MF_STRING,
        IDM_ELLIPSE, L"Еліпс");

    // Українські назви головного меню
    MENUITEMINFOW menuInfo = {};
    menuInfo.cbSize = sizeof(MENUITEMINFOW);
    menuInfo.fMask = MIIM_STRING;

    wchar_t fileName[] = L"Файл";
    wchar_t helpName[] = L"Довідка";

    menuInfo.dwTypeData = fileName;
    SetMenuItemInfoW(mainMenu, 0, TRUE, &menuInfo);

    menuInfo.dwTypeData = helpName;
    SetMenuItemInfoW(mainMenu, 1, TRUE, &menuInfo);

    // Меню "Об'єкти" між "Файл" та "Довідка"
    if (!InsertMenuW(
        mainMenu,
        1,
        MF_BYPOSITION | MF_POPUP,
        reinterpret_cast<UINT_PTR>(objectsMenu),
        L"Об’єкти"))
    {
        DestroyMenu(objectsMenu);
        DestroyWindow(hWnd);
        return FALSE;
    }

    DrawMenuBar(hWnd);

    // Початковий інструмент - крапка
    shapeEditor.StartPointEditor(hWnd);

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

// Обробка повідомлень головного вікна
LRESULT CALLBACK WndProc(
    HWND hWnd, UINT message,
    WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);

        switch (wmId)
        {
        case IDM_POINT:
            shapeEditor.StartPointEditor(hWnd);
            break;

        case IDM_LINE:
            shapeEditor.StartLineEditor(hWnd);
            break;

        case IDM_RECT:
            shapeEditor.StartRectEditor(hWnd);
            break;

        case IDM_ELLIPSE:
            shapeEditor.StartEllipseEditor(hWnd);
            break;

        case IDM_ABOUT:
            DialogBox(
                hInst,
                MAKEINTRESOURCE(IDD_ABOUTBOX),
                hWnd,
                About);
            break;

        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;

        default:
            return DefWindowProcW(
                hWnd, message, wParam, lParam);
        }
        break;
    }

    // Початок малювання
    case WM_LBUTTONDOWN:
    {
        POINT point = {
            GET_X_LPARAM(lParam),
            GET_Y_LPARAM(lParam)
        };

        shapeEditor.OnLBdown(hWnd, point);
        break;
    }

    // Переміщення миші
    case WM_MOUSEMOVE:
    {
        POINT point = {
            GET_X_LPARAM(lParam),
            GET_Y_LPARAM(lParam)
        };

        shapeEditor.OnMouseMove(hWnd, point);
        break;
    }

    // Завершення малювання
    case WM_LBUTTONUP:
    {
        POINT point = {
            GET_X_LPARAM(lParam),
            GET_Y_LPARAM(lParam)
        };

        shapeEditor.OnLBup(hWnd, point);
        break;
    }

    // Перемальовування вікна
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);

        shapeEditor.OnPaint(hdc);

        EndPaint(hWnd, &ps);
        break;
    }

    // Втрата захоплення миші
    case WM_CAPTURECHANGED:
        shapeEditor.OnCancel(hWnd);
        break;

        // Скасування поточного малювання
    case WM_CANCELMODE:
        shapeEditor.OnCancel(hWnd);
        return DefWindowProcW(
            hWnd, message, wParam, lParam);

        // Скасування малювання клавішею Escape
    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE)
        {
            shapeEditor.OnCancel(hWnd);
            break;
        }

        return DefWindowProcW(
            hWnd, message, wParam, lParam);

        // Завершення роботи програми
    case WM_DESTROY:
        shapeEditor.OnCancel(hWnd);
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcW(
            hWnd, message, wParam, lParam);
    }

    return 0;
}

// Обробка діалогового вікна "Про програму"
INT_PTR CALLBACK About(
    HWND hDlg, UINT message,
    WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);

    switch (message)
    {
    case WM_INITDIALOG:
        return TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK ||
            LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return TRUE;
        }
        break;
    }

    return FALSE;
}
