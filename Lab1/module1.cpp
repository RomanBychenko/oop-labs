#include "module1.h"
#include "module1.rh"

// Обробка повідомлень діалогового вікна
static INT_PTR CALLBACK GroupDialogProc(
    HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
    {
        SetWindowLongPtrW(hDlg, DWLP_USER, lParam);

        const wchar_t* groups[] = {
            L"ІМ-о51",
            L"ІМ-51",
            L"ІМ-52",
            L"ІМ-53",
            L"ІМ-54",
            L"ІМ-55"
        };

        for (const auto* group : groups)
        {
            SendDlgItemMessageW(hDlg, IDC_GROUP_LIST_MOD1,
                LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(group));
        }

        SendDlgItemMessageW(hDlg, IDC_GROUP_LIST_MOD1,
            LB_SETCURSEL, 0, 0);

        return TRUE;
    }

    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDOK:
        {
            LRESULT index = SendDlgItemMessageW(hDlg,
                IDC_GROUP_LIST_MOD1, LB_GETCURSEL, 0, 0);

            if (index == LB_ERR)
                return TRUE;

            wchar_t buffer[64] = {};

            SendDlgItemMessageW(hDlg, IDC_GROUP_LIST_MOD1,
                LB_GETTEXT, index,
                reinterpret_cast<LPARAM>(buffer));

            auto* result = reinterpret_cast<std::wstring*>(
                GetWindowLongPtrW(hDlg, DWLP_USER));

            if (result)
                *result = buffer;

            EndDialog(hDlg, 1);
            return TRUE;
        }

        case IDCANCEL:
            EndDialog(hDlg, 0);
            return TRUE;
        }
        break;

    case WM_CLOSE:
        EndDialog(hDlg, 0);
        return TRUE;
    }

    return FALSE;
}

// Відкриття діалогового вікна
int ShowGroupDialog(HWND hWnd, std::wstring& result)
{
    HINSTANCE hInstance = reinterpret_cast<HINSTANCE>(
        GetWindowLongPtrW(hWnd, GWLP_HINSTANCE));

    return static_cast<int>(DialogBoxParamW(
        hInstance,
        MAKEINTRESOURCEW(IDD_GROUP_MOD1),
        hWnd,
        GroupDialogProc,
        reinterpret_cast<LPARAM>(&result)));
}
