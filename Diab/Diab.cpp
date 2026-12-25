#include "framework.h"
#include "Diab.h"
#include <cstdio>
#include "Resource.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <vector>
#include <string>
#include "commctrl.h"
#pragma comment(lib, "comctl32.lib")
#include <shellapi.h>


#define MAX_LOADSTRING 100 //макс длинна буфера для строки
//stuff
struct DiabRecord {
    std::wstring dateTime;
    std::wstring sugar;
    std::wstring xe;
    std::wstring ie;
    std::wstring note;
};

const std::string DATA_FILE = "records.csv";
std::vector<int> entry;

//

// Глобальные переменные:
HINSTANCE hInst;  // текущий экземпляр
WCHAR szTitle[MAX_LOADSTRING];  // Текст строки заголовка
WCHAR szWindowClass[MAX_LOADSTRING];// имя класса главного окна

// Отправить объявления функций, включенных в этот модуль кода:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);

INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);
//ATOM - делает операцию неделимой, ничто не сможет вклиниться посередине создания/редактирования
//LRESULT возвращает windows инфо о действиях внутри окна(нажатие кнопки, закрытие окна и т.д.)
//зависит от типа сообщения uMsg

//ЗАПИСЬ В ФАЙЛ

//UTF-16 -> UTF-8
std::string WStringToUtf8(const std::wstring& wstr) {
    if (wstr.empty()) return std::string();
    int sizeNeeded = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), nullptr, 0, nullptr, nullptr);
    std::string strTo(sizeNeeded, 0);
    WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), &strTo[0], sizeNeeded, nullptr, nullptr);
    return strTo;
}

//UTF-8 -> UTF-16
std::wstring Utf8ToWString(const std::string& str) {
    if (str.empty()) return std::wstring();
    int sizeNeeded = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), nullptr, 0);
    std::wstring wstrTo(sizeNeeded, 0);
    MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), &wstrTo[0], sizeNeeded);
    return wstrTo;
}

void InsertRecordToList(HWND hList, const DiabRecord& rec) {
    LVITEMW lvi = { 0 };
    lvi.mask = LVIF_TEXT;
    lvi.iItem = 0;
    lvi.pszText = const_cast<LPWSTR>(rec.dateTime.c_str());

    int rowIndex = ListView_InsertItem(hList, &lvi);
    if (rowIndex != -1) {
        ListView_SetItemText(hList, rowIndex, 1, const_cast<LPWSTR>(rec.sugar.c_str()));
        ListView_SetItemText(hList, rowIndex, 2, const_cast<LPWSTR>(rec.xe.c_str()));
        ListView_SetItemText(hList, rowIndex, 3, const_cast<LPWSTR>(rec.ie.c_str()));
        ListView_SetItemText(hList, rowIndex, 4, const_cast<LPWSTR>(rec.note.c_str()));
    }
}

void SaveRecordToFile(const DiabRecord& rec) {
    // Заменяем ';' и переносы строк в комментарии, чтобы не сломать структуру CSV
    std::wstring safeNote = rec.note;
    std::replace(safeNote.begin(), safeNote.end(), L';', L',');
    std::replace(safeNote.begin(), safeNote.end(), L'\n', L' ');
    std::replace(safeNote.begin(), safeNote.end(), L'\r', L' ');

    std::ofstream file(DATA_FILE, std::ios::app);
    if (file.is_open()) {
        file << WStringToUtf8(rec.dateTime) << ";"
            << WStringToUtf8(rec.sugar) << ";"
            << WStringToUtf8(rec.xe) << ";"
            << WStringToUtf8(rec.ie) << ";"
            << WStringToUtf8(safeNote) << "\n";
    }
}

void LoadLastRecords(HWND hList, size_t count = 10) {
    std::ifstream file(DATA_FILE);
    if (!file.is_open()) return;
    std::vector<DiabRecord> allRecords;
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string item;
        std::vector<std::string> tokens;
        while (std::getline(ss, item, ';')) {
            tokens.push_back(item);
        }
        if (tokens.size() >= 4) {
            DiabRecord rec;
            rec.dateTime = Utf8ToWString(tokens[0]);
            rec.sugar = Utf8ToWString(tokens[1]);
            rec.xe = Utf8ToWString(tokens[2]);
            rec.ie = Utf8ToWString(tokens[3]);
            rec.note = (tokens.size() >= 5) ? Utf8ToWString(tokens[4]) : L"";
            allRecords.push_back(rec);
        }
    }
    size_t startIdx = (allRecords.size() > count) ? (allRecords.size() - count) : 0;
    for (size_t i = startIdx; i < allRecords.size(); ++i) {
        InsertRecordToList(hList, allRecords[i]);
    }
}

std::wstring GetEditText(HWND hDlg, int controlID) {
    HWND hEdit = GetDlgItem(hDlg, controlID);
    int len = GetWindowTextLengthW(hEdit);
    if (len <= 0) return L"";
    std::wstring text(len + 1, L'\0');
    GetWindowTextW(hEdit, &text[0], len + 1);
    text.resize(len);
    return text;
}

//Главное окно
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
        lvc.pszText = const_cast<LPTSTR>(L"Дата и время");
        lvc.cx = 140;
        ListView_InsertColumn(hList, 0, &lvc);

        lvc.pszText = const_cast<LPTSTR>(TEXT("Сахар"));
        lvc.cx = 80;
        ListView_InsertColumn(hList, 1, &lvc);

        lvc.pszText = const_cast<LPTSTR>(TEXT("ХЕ"));
        lvc.cx = 80;
        ListView_InsertColumn(hList, 2, &lvc);

        lvc.pszText = const_cast<LPTSTR>(TEXT("ИЕ"));
        lvc.cx = 80;
        ListView_InsertColumn(hList, 3, &lvc);

        lvc.pszText = const_cast<LPTSTR>(TEXT("Комментарий"));
        lvc.cx = 186;
        ListView_InsertColumn(hList, 4, &lvc);

        LoadLastRecords(hList, 10);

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
        case IDC_BUTTON5: {
            DWORD attrib = GetFileAttributesW(L"records.csv");
            if (attrib == INVALID_FILE_ATTRIBUTES) {
                MessageBoxW(hDlg, L"Записей еще нет. Сначала добавьте хотя бы одну запись.", L"Информация", MB_OK | MB_ICONINFORMATION);
                break;
            }
            HINSTANCE res = ShellExecuteW(
                hDlg,
                L"open",
                L"excel.exe",
                L"records.csv",
                nullptr,
                SW_SHOWNORMAL
            );
            if ((INT_PTR)res <= 32) {
                MessageBoxW(hDlg, L"Не удалось открыть файл records.csv.", L"Ошибка", MB_OK | MB_ICONERROR);
            }
            break;
        }//Files

        }//WCOMMAND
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
    std::wstring entry1, entry2, entry3,comm;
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
            HWND hWndDTP = GetDlgItem(hDlg, IDC_DATETIMEPICKER2);
            SYSTEMTIME st = { 0 };
            if (DateTime_GetSystemtime(hWndDTP, &st) == GDT_VALID) {
                wchar_t buf[128];
                swprintf_s(buf, L"%02d/%02d/%04d %02d:%02d:%02d",
                    st.wMonth, st.wDay, st.wYear,
                    st.wHour, st.wMinute, st.wSecond);
                DiabRecord newRec;
                newRec.dateTime = buf;
                newRec.sugar = GetEditText(hDlg, IDC_TEXTBOX_EDIT);
                newRec.xe = GetEditText(hDlg, IDC_TEXTBOX_EDIT2);
                newRec.ie = GetEditText(hDlg, IDC_TEXTBOX_EDIT3);
                newRec.note = GetEditText(hDlg, IDC_TEXTBOX_EDIT4);

                InsertRecordToList(hList, newRec);
                SaveRecordToFile(newRec);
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
