
#include "framework.h"
#include "Diab.h"
#include <cstdio>
#include "Resource.h"
#include <vector>
#include <string>
#include "commctrl.h"
#pragma comment(lib, "comctl32.lib")


#define MAX_LOADSTRING 100 //макс длинна буфера для строки
//stuff
std::vector<int> entry;

//

// Глобальные переменные:q
HINSTANCE hInst;  // текущий экземпляр
WCHAR szTitle[MAX_LOADSTRING];  // Текст строки заголовка
WCHAR szWindowClass[MAX_LOADSTRING];// имя класса главного окна

// Отправить объявления функций, включенных в этот модуль кода:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
//LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM); dont need MainDlgProc instead
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    Test(HWND, UINT, WPARAM, LPARAM);
//ATOM - делает операцию неделимой, ничто не сможет вклиниться посередине создания/редактирования
//LRESULT возвращает windows инфо о действиях внутри окна(нажатие кнопки, закрытие окна и т.д.)
//зависит от типа сообщения uMsg
INT_PTR CALLBACK MainDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
    {
        LoadStringW(hInst, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
        SetWindowTextW(hDlg, szTitle);
        ShowWindow(hDlg, SW_MAXIMIZE);
        HWND hList = GetDlgItem(hDlg, IDC_LIST1);
        ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
        LVCOLUMN lvc = { 0 };
        lvc.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
        lvc.pszText = const_cast<LPTSTR>(L"Time and date");
        lvc.cx = 140;
        ListView_InsertColumn(hList, 0, &lvc);

        lvc.pszText = const_cast<LPTSTR>(TEXT("Sugar"));
        lvc.cx = 80;
        ListView_InsertColumn(hList, 1, &lvc);

        lvc.pszText = const_cast<LPTSTR>(TEXT("ХЕ"));
        lvc.cx = 80;
        ListView_InsertColumn(hList, 2, &lvc);

        lvc.pszText = const_cast<LPTSTR>(TEXT("ИЕ"));
        lvc.cx = 80;
        ListView_InsertColumn(hList, 3, &lvc);

        lvc.pszText = const_cast<LPTSTR>(TEXT("Note"));
        lvc.cx = 180;
        ListView_InsertColumn(hList, 4, &lvc);
        return (INT_PTR)TRUE;
    }

    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDCANCEL:
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        case IDC_BUTTON1:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hDlg, About);
            break;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_LISTVIEW_CLASSES | ICC_DATE_CLASSES;

    InitCommonControlsEx(&icex);
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    UNREFERENCED_PARAMETER(nCmdShow);
    hInst = hInstance;
    return (int)DialogBox(hInstance, MAKEINTRESOURCE(IDD_MAIN), nullptr, MainDlgProc);
}

//sw
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    //wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_DIAB));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_DIAB);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Сохранить маркер экземпляра в глобальной переменной

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);


   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    std::wstring entry1, entry2, entry3;
    HWND hWndDTP = GetDlgItem(hDlg, IDC_DATETIMEPICKER2);

    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        DateTime_SetFormat(hWndDTP, L"yyyy-MM-dd HH:mm:ss");
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDADD)
        {
            HWND hMainDlg = GetWindow(hDlg, GW_OWNER);
            HWND hList = GetDlgItem(hMainDlg, IDC_LIST1);
            HWND hEdit = GetDlgItem(hDlg, IDC_TEXTBOX_EDIT);
            HWND hEdit2 = GetDlgItem(hDlg, IDC_TEXTBOX_EDIT2);
            HWND hEdit3 = GetDlgItem(hDlg, IDC_TEXTBOX_EDIT3);
            int len = GetWindowTextLengthW(hEdit);
            if (len > 0)
            {
                entry1.resize(len + 1);
                GetWindowTextW(hEdit, &entry1[0], len + 1);
                entry1.resize(len);
            }
            int len2 = GetWindowTextLengthW(hEdit2);
            if (len2 > 0)
            {
                entry2.resize(len + 1);
                GetWindowTextW(hEdit2, &entry2[0], len2 + 1);
                entry2.resize(len2);
            }
            int len3 = GetWindowTextLengthW(hEdit3);
            if (len3 > 0)
            {
                entry3.resize(len + 1);
                GetWindowTextW(hEdit3, &entry3[0], len3 + 1);
                entry3.resize(len3);
            }
            HWND hWndDTP = GetDlgItem(hDlg, IDC_DATETIMEPICKER2);
            SYSTEMTIME st = { 0 };
            if (DateTime_GetSystemtime(hWndDTP, &st) == GDT_VALID) {
                wchar_t buf[128];
                swprintf_s(buf, L"%02d/%02d/%04d %02d:%02d:%02d",
                    st.wMonth, st.wDay, st.wYear,
                    st.wHour, st.wMinute, st.wSecond);
                LVITEM lvi = { 0 };
                lvi.mask = LVIF_TEXT;
                lvi.iItem = 0;
                lvi.pszText = const_cast<LPTSTR>(buf);
                int rowIndex = ListView_InsertItem(hList, &lvi);
                ListView_SetItemText(hList, rowIndex, 1, const_cast<LPTSTR>(entry1.c_str()));
                ListView_SetItemText(hList, rowIndex, 2, const_cast<LPTSTR>(entry2.c_str()));
                ListView_SetItemText(hList, rowIndex, 3, const_cast<LPTSTR>(entry3.c_str()));
            }

            return (INT_PTR)TRUE;
        }
        else if (LOWORD(wParam) == IDEXIT) {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        else if (LOWORD(wParam) == IDCANCEL) {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }

        break;
    }

    return (INT_PTR)FALSE;
}

//
//  ФУНКЦИЯ: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  ЦЕЛЬ: Обрабатывает сообщения в главном окне.
//
//  WM_COMMAND  - обработать меню приложения
//  WM_PAINT    - Отрисовка главного окна
//  WM_DESTROY  - отправить сообщение о выходе и вернуться
//
//LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
//{
//    switch (message)
//    {
//    case WM_COMMAND:
//        {
//            int wmId = LOWORD(wParam);
//            // Разобрать выбор в меню:
//            switch (wmId)
//            {
//            case IDM_ABOUT:
//                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
//                break;
//            case IDM_EXIT:
//                DestroyWindow(hWnd);
//                break;
//            default:
//                return DefWindowProc(hWnd, message, wParam, lParam);
//            }
//        }
//        break;
//    case WM_PAINT:
//        {
//            PAINTSTRUCT ps;
//            HDC hdc = BeginPaint(hWnd, &ps);
//            // TODO: Добавьте сюда любой код прорисовки, использующий HDC...
//            EndPaint(hWnd, &ps);
//        }
//        break;
//    case WM_DESTROY:
//        PostQuitMessage(0);
//        break;
//    default:
//        return DefWindowProc(hWnd, message, wParam, lParam);
//    }
//    return 0;
//}




//Testing 
//INT_PTR CALLBACK Test(HWND htest, UINT message, WPARAM wParam, LPARAM lParam)
//{
//    UNREFERENCED_PARAMETER(lParam);
//    switch (message)
//    {
//    case WM_INITDIALOG:
//        return (INT_PTR)TRUE;
//
//    case WM_COMMAND:
//        if (LOWORD(wParam) == IDOK)
//        {
//            EndDialog(htest, LOWORD(wParam));
//            return (INT_PTR)TRUE;
//        }
//        else if (LOWORD(wParam) == IDCANCEL) {
//            EndDialog(htest, LOWORD(wParam));
//            return (INT_PTR)TRUE;
//        }
//        break;
//    }
//
//    return (INT_PTR)FALSE;
//}
