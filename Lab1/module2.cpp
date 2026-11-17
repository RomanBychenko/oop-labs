#include "module2.h"
#include "module2.rh"

// Обробка повідомлень діалогового вікна
static INT_PTR CALLBACK TextDialogProc(
    HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
        SetWindowLongPtrW(hDlg, DWLP_USER, lParam);
        return TRUE;

    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDOK:
        {
            HWND hEdit = GetDlgItem(hDlg, IDC_TEXT_EDIT_MOD2);
            int length = GetWindowTextLengthW(hEdit);

            std::wstring text(length + 1, L'\0');

            int copied = GetDlgItemTextW(hDlg,
                IDC_TEXT_EDIT_MOD2,
                &text[0], length + 1);

            text.resize(copied);

            auto* result = reinterpret_cast<std::wstring*>(
                GetWindowLongPtrW(hDlg, DWLP_USER));

            if (result)
                *result = text;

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
int ShowTextDialog(HWND hWnd, std::wstring& result)
{
    HINSTANCE hInstance = reinterpret_cast<HINSTANCE>(
        GetWindowLongPtrW(hWnd, GWLP_HINSTANCE));

    return static_cast<int>(DialogBoxParamW(
        hInstance,
        MAKEINTRESOURCEW(IDD_TEXT_MOD2),
        hWnd,
        TextDialogProc,
        reinterpret_cast<LPARAM>(&result)));
}
