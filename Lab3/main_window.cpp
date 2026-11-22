
#include "main_window.h"
#include "Lab3.h"
#include <windowsx.h>

// Запуск програми
int MainWindow::Run(
    HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance;

    LoadStringW(hInst, IDS_APP_TITLE,
        szTitle, 100);

    LoadStringW(hInst, IDC_LAB3,
        szWindowClass, 100);

    if (!RegisterWindowClass())
        return 1;

    if (!InitInstance(nCmdShow))
        return 1;

    HACCEL hAccelTable = LoadAcceleratorsW(
        hInst, MAKEINTRESOURCEW(IDC_LAB3));

    MSG msg = {};
    BOOL result;

    // Цикл обробки повідомлень Windows
    while ((result = GetMessageW(
        &msg, nullptr, 0, 0)) > 0)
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
ATOM MainWindow::RegisterWindowClass()
{
    WNDCLASSEXW wcex = {};

    wcex.cbSize = sizeof(WNDCLASSEXW);
    wcex.style = CS_HREDRAW | CS_VREDRAW;

    wcex.lpfnWndProc = MainWindow::WndProc;

    wcex.hInstance = hInst;

    wcex.hIcon = LoadIconW(
        hInst, MAKEINTRESOURCEW(IDI_LAB3));

    wcex.hCursor = LoadCursorW(
        nullptr, IDC_ARROW);

    wcex.hbrBackground =
        (HBRUSH)(COLOR_WINDOW + 1);

    wcex.lpszMenuName =
        MAKEINTRESOURCEW(IDC_LAB3);

    wcex.lpszClassName = szWindowClass;

    wcex.hIconSm = LoadIconW(
        hInst, MAKEINTRESOURCEW(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

// Створення головного вікна
BOOL MainWindow::InitInstance(int nCmdShow)
{
    HWND hWnd = CreateWindowW(
        szWindowClass,
        szTitle,
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        900,
        650,
        nullptr,
        nullptr,
        hInst,
        this);

    if (!hWnd)
        return FALSE;

    if (!CreateObjectsMenu(hWnd))
    {
        DestroyWindow(hWnd);
        return FALSE;
    }

    // Початковий інструмент - крапка
    shapeEditor.StartPointEditor(hWnd);

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

// Створення меню графічних об'єктів
bool MainWindow::CreateObjectsMenu(HWND hWnd)
{
    HMENU mainMenu = GetMenu(hWnd);
    HMENU objectsMenu = CreatePopupMenu();

    if (!mainMenu || !objectsMenu)
    {
        if (objectsMenu)
            DestroyMenu(objectsMenu);

        return false;
    }

    if (!AppendMenuW(objectsMenu, MF_STRING,
        IDM_POINT, L"Крапка") ||
        !AppendMenuW(objectsMenu, MF_STRING,
            IDM_LINE, L"Лінія") ||
        !AppendMenuW(objectsMenu, MF_STRING,
            IDM_RECT, L"Прямокутник") ||
        !AppendMenuW(objectsMenu, MF_STRING,
            IDM_ELLIPSE, L"Еліпс"))
    {
        DestroyMenu(objectsMenu);
        return false;
    }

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
        return false;
    }

    DrawMenuBar(hWnd);

    return true;
}

// Статична callback-функція головного вікна
LRESULT CALLBACK MainWindow::WndProc(
    HWND hWnd, UINT message,
    WPARAM wParam, LPARAM lParam)
{
    if (message == WM_NCCREATE)
    {
        CREATESTRUCTW* createInfo =
            reinterpret_cast<CREATESTRUCTW*>(lParam);

        MainWindow* window =
            static_cast<MainWindow*>(
                createInfo->lpCreateParams);

        SetWindowLongPtrW(
            hWnd,
            GWLP_USERDATA,
            reinterpret_cast<LONG_PTR>(window));
    }

    MainWindow* window =
        reinterpret_cast<MainWindow*>(
            GetWindowLongPtrW(
                hWnd, GWLP_USERDATA));

    if (window)
    {
        LRESULT result = window->HandleMessage(
            hWnd, message, wParam, lParam);

        if (message == WM_NCDESTROY)
        {
            SetWindowLongPtrW(
                hWnd, GWLP_USERDATA, 0);
        }

        return result;
    }

    return DefWindowProcW(
        hWnd, message, wParam, lParam);
}

// Розподіл повідомлень Windows
LRESULT MainWindow::HandleMessage(
    HWND hWnd, UINT message,
    WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        return toolbar.Create(hWnd, hInst) ? 0 : -1;

    case WM_SIZE:
        toolbar.Resize();
        return 0;

    case WM_COMMAND:
        if (OnCommand(hWnd, LOWORD(wParam)))
            return 0;
        break;

    case WM_LBUTTONDOWN:
    {
        POINT point = {
            GET_X_LPARAM(lParam),
            GET_Y_LPARAM(lParam)
        };

        shapeEditor.OnLBdown(hWnd, point);
        return 0;
    }

    case WM_MOUSEMOVE:
    {
        POINT point = {
            GET_X_LPARAM(lParam),
            GET_Y_LPARAM(lParam)
        };

        shapeEditor.OnMouseMove(hWnd, point);
        return 0;
    }

    case WM_LBUTTONUP:
    {
        POINT point = {
            GET_X_LPARAM(lParam),
            GET_Y_LPARAM(lParam)
        };

        shapeEditor.OnLBup(hWnd, point);
        return 0;
    }

    case WM_PAINT:
        OnPaint(hWnd);
        return 0;

    case WM_CAPTURECHANGED:
        shapeEditor.OnCancel(hWnd);
        return 0;

    case WM_CANCELMODE:
        shapeEditor.OnCancel(hWnd);
        break;

    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE)
        {
            shapeEditor.OnCancel(hWnd);
            return 0;
        }
        break;

    case WM_DESTROY:
        OnDestroy(hWnd);
        return 0;
    }

    return DefWindowProcW(
        hWnd, message, wParam, lParam);
}

// Обробка команд меню
bool MainWindow::OnCommand(
    HWND hWnd, int command)
{
    switch (command)
    {
    case IDM_POINT:
        shapeEditor.StartPointEditor(hWnd);
        return true;

    case IDM_LINE:
        shapeEditor.StartLineEditor(hWnd);
        return true;

    case IDM_RECT:
        shapeEditor.StartRectEditor(hWnd);
        return true;

    case IDM_ELLIPSE:
        shapeEditor.StartEllipseEditor(hWnd);
        return true;

    case IDM_ABOUT:
        DialogBoxW(
            hInst,
            MAKEINTRESOURCEW(IDD_ABOUTBOX),
            hWnd,
            MainWindow::About);
        return true;

    case IDM_EXIT:
        DestroyWindow(hWnd);
        return true;
    }

    return false;
}

// Перемальовування вікна
void MainWindow::OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps = {};
    HDC hdc = BeginPaint(hWnd, &ps);

    shapeEditor.OnPaint(hdc);

    EndPaint(hWnd, &ps);
}

// Завершення роботи програми
void MainWindow::OnDestroy(HWND hWnd)
{
    shapeEditor.OnCancel(hWnd);

    toolbar.Destroy();

    PostQuitMessage(0);
}

// Обробка вікна "Про програму"
INT_PTR CALLBACK MainWindow::About(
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
