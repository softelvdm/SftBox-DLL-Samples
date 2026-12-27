/****************************************************************************/
/* SftBox/DLL 6.0 - ComboBox Control for Windows                            */
/* Copyright (C) 1997, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "resource.h"

/////////////////////////////////////////////////////////////////////////////
// CMainDlg dialog

class CMainDlg : public CDialog
{
public:
    CMainDlg(CWnd* pParent = NULL);
    virtual ~CMainDlg();

    enum { IDD = IDD_MAIN };
    CSftBox     m_Fonts;                // Fonts
    CSftBox     m_Style;                // Font styles
    CSftBox     m_Sizes;                // Font sizes

protected:
    HICON m_hIcon;

    HDC m_hDC;                          // Current printer
    HGLOBAL m_hDevMode;
    HGLOBAL m_hDevNames;

    int m_SizeSelected;                 // last explicitly selected font size
    BOOL m_fFontsDescending;            // sort direction of the font names
    BOOL m_fSizesDescending;            // sort direction of the font sizes

    void ClearHDC();
    void InitControls();
    void EqualizeHeights();
    void AddFonts();
    void SetSampleFonts();
    void AddStyles(LPCTSTR lpszFont);
    void AddSizes(LPCTSTR lpszFont);
    void SortFonts();
    void SortSizes();
    void SetSortIndicator(CSftBox& box, BOOL fDescending);
    void PaintSample();

    static void CALLBACK FontsDeleteCallback(HWND hwnd, LONG index, SFTBOX_DWORD_PTR itemData, SFTBOX_DWORD_PTR UserData);

    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual void OnOK();
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

    afx_msg void OnPaint();
    afx_msg void OnFontsSelChange();
    afx_msg void OnFontsColumn();
    afx_msg void OnFontsSelEnd();
    afx_msg void OnStyleSelChange();
    afx_msg void OnSizesSelChange();
    afx_msg void OnSizesEditChange();
    afx_msg void OnSizesColumn();
    afx_msg void OnPrinter();
    afx_msg LRESULT OnDpiChanged(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnAppDpiChanged(WPARAM wParam, LPARAM lParam);
    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
