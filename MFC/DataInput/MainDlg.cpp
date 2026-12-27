/****************************************************************************/
/* SftBox/DLL 6.0 - ComboBox Control for Windows                            */
/* Copyright (C) 1997, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/
/* SftBox/DLL 6.0 sample. Guide: https://softelvdm.com/Vault/Softelvdm.com/llms/SftBox-DLL-6.0.txt, API reference: https://softelvdm.com/Vault/Softelvdm.com/llms/SftBox-DLL-6.0-reference.txt - see AGENTS.md. */

#include "stdafx.h"
#include "MainDlg.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Data

struct STATE {
    LPCTSTR lpszName;
    LPCTSTR lpszAbbr;
    LPCTSTR lpszCapital;
};

static const STATE m_aStates[] = {
    { _T("Alabama"), _T("AL"), _T("Montgomery") },
    { _T("Alaska"), _T("AK"), _T("Juneau") },
    { _T("Arizona"), _T("AZ"), _T("Phoenix") },
    { _T("Arkansas"), _T("AR"), _T("Little Rock") },
    { _T("California"), _T("CA"), _T("Sacramento") },
    { _T("Colorado"), _T("CO"), _T("Denver") },
    { _T("Connecticut"), _T("CT"), _T("Hartford") },
    { _T("Delaware"), _T("DE"), _T("Dover") },
    { _T("Florida"), _T("FL"), _T("Tallahassee") },
    { _T("Georgia"), _T("GA"), _T("Atlanta") },
    { _T("Hawaii"), _T("HI"), _T("Honolulu") },
    { _T("Idaho"), _T("ID"), _T("Boise") },
    { _T("Illinois"), _T("IL"), _T("Springfield") },
    { _T("Indiana"), _T("IN"), _T("Indianapolis") },
    { _T("Iowa"), _T("IA"), _T("Des Moines") },
    { _T("Kansas"), _T("KS"), _T("Topeka") },
    { _T("Kentucky"), _T("KY"), _T("Frankfort") },
    { _T("Louisiana"), _T("LA"), _T("Baton Rouge") },
    { _T("Maine"), _T("ME"), _T("Augusta") },
    { _T("Maryland"), _T("MD"), _T("Annapolis") },
    { _T("Massachusetts"), _T("MA"), _T("Boston") },
    { _T("Michigan"), _T("MI"), _T("Lansing") },
    { _T("Minnesota"), _T("MN"), _T("Saint Paul") },
    { _T("Mississippi"), _T("MS"), _T("Jackson") },
    { _T("Missouri"), _T("MO"), _T("Jefferson City") },
    { _T("Montana"), _T("MT"), _T("Helena") },
    { _T("Nebraska"), _T("NE"), _T("Lincoln") },
    { _T("Nevada"), _T("NV"), _T("Carson City") },
    { _T("New Hampshire"), _T("NH"), _T("Concord") },
    { _T("New Jersey"), _T("NJ"), _T("Trenton") },
    { _T("New Mexico"), _T("NM"), _T("Santa Fe") },
    { _T("New York"), _T("NY"), _T("Albany") },
    { _T("North Carolina"), _T("NC"), _T("Raleigh") },
    { _T("North Dakota"), _T("ND"), _T("Bismarck") },
    { _T("Ohio"), _T("OH"), _T("Columbus") },
    { _T("Oklahoma"), _T("OK"), _T("Oklahoma City") },
    { _T("Oregon"), _T("OR"), _T("Salem") },
    { _T("Pennsylvania"), _T("PA"), _T("Harrisburg") },
    { _T("Rhode Island"), _T("RI"), _T("Providence") },
    { _T("South Carolina"), _T("SC"), _T("Columbia") },
    { _T("South Dakota"), _T("SD"), _T("Pierre") },
    { _T("Tennessee"), _T("TN"), _T("Nashville") },
    { _T("Texas"), _T("TX"), _T("Austin") },
    { _T("Utah"), _T("UT"), _T("Salt Lake City") },
    { _T("Vermont"), _T("VT"), _T("Montpelier") },
    { _T("Virginia"), _T("VA"), _T("Richmond") },
    { _T("Washington"), _T("WA"), _T("Olympia") },
    { _T("West Virginia"), _T("WV"), _T("Charleston") },
    { _T("Wisconsin"), _T("WI"), _T("Madison") },
    { _T("Wyoming"), _T("WY"), _T("Cheyenne") },
};
#define STATE_COUNT (sizeof(m_aStates) / sizeof(m_aStates[0]))

#define COL_NAME        0
#define COL_ABBR        1
#define COL_CAPITAL     2
#define COL_COUNT       3

#define MAX_HISTORY     8               // entries kept in the city combo box

static void InitColumn(LPSFTBOX_COLUMN lpCol, int position, int width, LPCTSTR lpszTitle)
{
    memset(lpCol, 0, sizeof(SFTBOX_COLUMN));
    lpCol->width = width;
    lpCol->style = ES_LEFT;
    lpCol->styleTitle = ES_LEFT;
    lpCol->lpszTitle = (LPTSTR) lpszTitle;
    lpCol->colorBg = lpCol->colorFg = lpCol->colorBgSel = lpCol->colorFgSel = SFTBOX_NOCOLOR;
    lpCol->colorBgEnd = lpCol->colorBgSelEnd = SFTBOX_NOCOLOR;
    lpCol->colorProgress = lpCol->colorProgressEnd = SFTBOX_NOCOLOR;
    lpCol->realPos = lpCol->dispPos = position;
}

/////////////////////////////////////////////////////////////////////////////
// Sorting

static int CALLBACK SortAscending(HWND hwnd, LPCTSTR lpszString1, LPCTSTR lpszString2, SFTBOX_DWORD_PTR itemData1, SFTBOX_DWORD_PTR itemData2)
{
    return lstrcmpi(lpszString1, lpszString2);
}

static int CALLBACK SortDescending(HWND hwnd, LPCTSTR lpszString1, LPCTSTR lpszString2, SFTBOX_DWORD_PTR itemData1, SFTBOX_DWORD_PTR itemData2)
{
    return lstrcmpi(lpszString2, lpszString1);
}

/////////////////////////////////////////////////////////////////////////////
// CMainDlg dialog

BEGIN_MESSAGE_MAP(CMainDlg, CDialog)
    ON_CONTROL(SFTBOXN_SELCHANGE, IDC_STATE, OnStateChange)
    ON_CONTROL(SFTBOXN_EDITCHANGE, IDC_STATE, OnStateChange)
    ON_CONTROL(SFTBOXN_LBUTTONDOWN_COLUMN, IDC_STATE, OnStateColumn)
    ON_CONTROL(SFTBOXN_SELCHANGE, IDC_ABBR, OnAbbrChange)
    ON_CONTROL(SFTBOXN_EDITCHANGE, IDC_ABBR, OnAbbrChange)
    ON_CONTROL(SFTBOXN_LBUTTONDOWN_COLUMN, IDC_ABBR, OnAbbrColumn)
    ON_BN_CLICKED(IDC_ADD, OnAdd)
END_MESSAGE_MAP()

CMainDlg::CMainDlg(CWnd* pParent) : CDialog(CMainDlg::IDD, pParent)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMainDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_STATE, m_State);
    DDX_Control(pDX, IDC_ABBR, m_Abbr);
    DDX_Control(pDX, IDC_CITY, m_City);
}

void CMainDlg::InitStates(CSftBox& box, int editColumn)
{
    SFTBOX_COLUMN aCols[COL_COUNT];

    InitColumn(&aCols[COL_NAME], COL_NAME, 100, _T("State"));
    InitColumn(&aCols[COL_ABBR], COL_ABBR, 40, _T("Abbr."));
    InitColumn(&aCols[COL_CAPITAL], COL_CAPITAL, 100, _T("Capital"));
    box.SetColumns(COL_COUNT, aCols);

    box.SetShowHeaderDropDown(TRUE);    // Column titles in the dropdown, as buttons
    box.SetHeaderStyle(SFTBOX_COLSTYLE_BUTTONTEXT);
    box.EnableSortIndicators(TRUE, TRUE);// A clicked column title shows the sort direction
    box.SetShowGrid(TRUE);
    box.SetGridStyle(SFTBOX_GRID_VERT);
    box.SetDroppedHeight(10);           // Show up to 10 items
    box.SetDropDownOptimalWidth(TRUE);  // The dropdown is as wide as its columns
    box.SetDisableNoScroll(TRUE);       // Scroll bars always shown, needed for the sizing box
    box.SetShowResizer(TRUE);           // The user can resize the dropdown
    box.SetDarkMode(SFTBOX_DARKMODE_AUTO);
    box.SetPixelScaling(SFTBOX_PIXELSCALING_STRETCH);// Column widths are for 96 DPI

    // The edit portion shows and searches this column.
    box.SetEditSearchColumn(editColumn);
    // Typing completes the text with the first matching item.
    box.SetEditSearchMode(SFTBOX_SEARCH_AUTOCOMPLETE);
    if (editColumn == COL_ABBR)
        box.LimitText(2);

    for (int i = 0 ; i < STATE_COUNT ; ++i) {
        LONG index = box.AddString(m_aStates[i].lpszName);
        box.SetText(index, COL_ABBR, m_aStates[i].lpszAbbr);
        box.SetText(index, COL_CAPITAL, m_aStates[i].lpszCapital);
    }

    box.MakeColumnOptimal(-1, 0);       // Make all columns optimal
    box.RecalcHorizontalExtent(0);
}

void CMainDlg::InitCities()
{
    m_City.SetDroppedHeight(MAX_HISTORY);
    m_City.SetEditSearchMode(SFTBOX_SEARCH_AUTOCOMPLETE);
    m_City.LimitText(40);
    m_City.SetDarkMode(SFTBOX_DARKMODE_AUTO);

    m_City.AddString(_T("Orlando"));
    m_City.AddString(_T("Miami"));
    m_City.AddString(_T("Tampa"));
}

void CMainDlg::SortByColumn(CSftBox& box)
{
    // The sort column and direction of each control are kept in its user data,
    // matching the sort indicator the control shows in the column title.
    int column = box.GetHeaderButton();
    SFTBOX_DWORD_PTR state = box.GetUserData();
    int lastColumn = (int) LOWORD(state) - 1;
    BOOL fDescending = HIWORD(state) != 0;

    if (column < 0)
        return;
    fDescending = (column == lastColumn) ? !fDescending : FALSE;
    box.SortItems(-1, column, fDescending ? SortDescending : SortAscending);
    box.SetUserData(MAKELONG(column + 1, fDescending));
}

void CMainDlg::ShowStatus(const CSftBox& box)
{
    CString status;
    LONG index = box.GetCurSel();

    if (index < 0) {
        // The text in the edit portion doesn't match an item
        CString text;
        box.GetWindowText(text);
        status.Format(_T("\"%s\" is not in the list."), (LPCTSTR) text);
    } else {
        TCHAR szName[80], szAbbr[20], szCapital[80];
        box.GetText(index, COL_NAME, szName);
        box.GetText(index, COL_ABBR, szAbbr);
        box.GetText(index, COL_CAPITAL, szCapital);
        status.Format(_T("%s (%s), capital %s"), szName, szAbbr, szCapital);
    }
    SetDlgItemText(IDC_STATUS, status);
}

BOOL CMainDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    SetIcon(m_hIcon, TRUE);   // Set big icon
    SetIcon(m_hIcon, FALSE);  // Set small icon

    InitStates(m_State, COL_NAME);
    InitStates(m_Abbr, COL_ABBR);
    InitCities();
    m_State.SelectStringExact(-1, COL_NAME, _T("Florida"), FALSE);
    m_Abbr.SelectStringExact(-1, COL_ABBR, _T("FL"), FALSE);
    m_City.SetCurSel(0);
    ShowStatus(m_State);

    // Dark mode
    SftDarkMode_ApplyToDialog(m_hWnd);

    return TRUE;
}

LRESULT CMainDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    LRESULT result;
    if (SftDarkMode_HandleWindowMessage(m_hWnd, message, wParam, lParam, &result))
        return result;
    return CDialog::WindowProc(message, wParam, lParam);
}

void CMainDlg::OnStateChange()          // an item was selected or the text changed
{
    ShowStatus(m_State);
}

void CMainDlg::OnAbbrChange()
{
    ShowStatus(m_Abbr);
}

void CMainDlg::OnStateColumn()          // a column title in the dropdown was clicked
{
    SortByColumn(m_State);
}

void CMainDlg::OnAbbrColumn()
{
    SortByColumn(m_Abbr);
}

void CMainDlg::OnAdd()
{
    // Add the text typed to the top of the list, unless it is already there
    CString city;
    LONG index;

    m_City.GetWindowText(city);
    if (city.IsEmpty())
        return;

    index = m_City.FindStringExact(-1, 0, city, FALSE);
    if (index > 0)
        index = m_City.MoveItem(index, 0);
    else if (index < 0) {
        index = m_City.InsertString(0, city);
        if (m_City.GetCount() > MAX_HISTORY)
            m_City.DeleteString(m_City.GetCount() - 1);
    }
    m_City.SetCurSel(index);
}

void CMainDlg::OnOK()
{
    // Enter must not close the sample
}
