
#include "toolbar.h"
#include "Resource.h"

#pragma comment(lib, "comctl32.lib")

// Деструктор панелі інструментів
Toolbar::~Toolbar()
{
    Destroy();
}

// Створення панелі інструментів
bool Toolbar::Create(
    HWND hParent, HINSTANCE hInstance)
{
    INITCOMMONCONTROLSEX controls = {};

    controls.dwSize = sizeof(INITCOMMONCONTROLSEX);
    controls.dwICC = ICC_BAR_CLASSES;

    if (!InitCommonControlsEx(&controls))
        return false;

    // Створення дочірнього вікна Toolbar
    hToolbar = CreateWindowExW(
        0,
        TOOLBARCLASSNAMEW,
        nullptr,
        WS_CHILD | WS_VISIBLE |
        TBSTYLE_FLAT | TBSTYLE_TOOLTIPS | CCS_TOP,
        0, 0, 0, 0,
        hParent,
        reinterpret_cast<HMENU>(
            static_cast<INT_PTR>(IDC_SHAPE_TOOLBAR)),
        hInstance,
        nullptr
    );

    if (!hToolbar)
        return false;

    // Використання Unicode
    SendMessageW(
        hToolbar,
        TB_SETUNICODEFORMAT,
        TRUE,
        0
    );

    // Передавання розміру структури кнопки
    SendMessageW(
        hToolbar,
        TB_BUTTONSTRUCTSIZE,
        sizeof(TBBUTTON),
        0
    );

    // Завантаження власних зображень
    hImages = ImageList_LoadImageW(
        hInstance,
        MAKEINTRESOURCEW(IDB_TOOLBAR),
        24,
        1,
        RGB(255, 0, 255),
        IMAGE_BITMAP,
        LR_CREATEDIBSECTION
    );

    if (!hImages ||
        ImageList_GetImageCount(hImages) != 4)
    {
        Destroy();
        return false;
    }

    // Підключення зображень до Toolbar
    SendMessageW(
        hToolbar,
        TB_SETIMAGELIST,
        0,
        reinterpret_cast<LPARAM>(hImages)
    );

    // Розміри зображень та кнопок
    SendMessageW(
        hToolbar,
        TB_SETBITMAPSIZE,
        0,
        MAKELPARAM(24, 24)
    );

    SendMessageW(
        hToolbar,
        TB_SETBUTTONSIZE,
        0,
        MAKELPARAM(32, 32)
    );

    // Команди відповідають пунктам меню
    const int commands[4] = {
        IDM_POINT,
        IDM_LINE,
        IDM_RECT,
        IDM_ELLIPSE
    };

    TBBUTTON buttons[4] = {};

    // Налаштування чотирьох кнопок
    for (int i = 0; i < 4; i++)
    {
        buttons[i].iBitmap = i;
        buttons[i].idCommand = commands[i];
        buttons[i].fsState = TBSTATE_ENABLED;
        buttons[i].fsStyle = BTNS_CHECKGROUP;
        buttons[i].iString = -1;
    }

    // Додавання кнопок
    if (!SendMessageW(
        hToolbar,
        TB_ADDBUTTONS,
        4,
        reinterpret_cast<LPARAM>(buttons)))
    {
        Destroy();
        return false;
    }

    Resize();

    return true;
}

// Позначення активної кнопки
void Toolbar::SetActiveTool(int command)
{
    if (!hToolbar)
        return;

    const int commands[4] = {
        IDM_POINT,
        IDM_LINE,
        IDM_RECT,
        IDM_ELLIPSE
    };

    // Зняття позначок з інших кнопок
    for (int i = 0; i < 4; i++)
    {
        if (commands[i] != command)
        {
            SendMessageW(
                hToolbar,
                TB_CHECKBUTTON,
                commands[i],
                MAKELPARAM(FALSE, 0)
            );
        }
    }

    // Позначення вибраної кнопки
    SendMessageW(
        hToolbar,
        TB_CHECKBUTTON,
        command,
        MAKELPARAM(TRUE, 0)
    );
}

// Оновлення розмірів панелі
void Toolbar::Resize()
{
    if (hToolbar)
    {
        SendMessageW(
            hToolbar,
            TB_AUTOSIZE,
            0,
            0
        );
    }
}

// Звільнення ресурсів
void Toolbar::Destroy()
{
    if (hToolbar)
    {
        if (IsWindow(hToolbar))
            DestroyWindow(hToolbar);

        hToolbar = nullptr;
    }

    if (hImages)
    {
        ImageList_Destroy(hImages);
        hImages = nullptr;
    }
}
