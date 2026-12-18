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

    enum { IDD = IDD_MAIN };
    CSftBox     m_State;
    CSftBox     m_Abbr;
    CSftBox     m_City;

protected:
    HICON m_hIcon;

    void InitStates(CSftBox& box, int editColumn);
    void InitCities();
    void SortByColumn(CSftBox& box);
    void ShowStatus(const CSftBox& box);

    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual void OnOK();
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

    afx_msg void OnStateChange();
    afx_msg void OnAbbrChange();
    afx_msg void OnStateColumn();
    afx_msg void OnAbbrColumn();
    afx_msg void OnAdd();
    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
