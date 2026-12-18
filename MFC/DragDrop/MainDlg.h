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
    CSftBox     m_Available;
    CSftBox     m_Selected;

protected:
    HICON m_hIcon;

    void InitList(CSftBox& box, LPCTSTR* alpszItems, int count);
    void BeginDrag(CSftBox& source);
    void Dragging(CSftBox& source, CSftBox& target);
    void EndDrag(CSftBox& source, CSftBox& target);

    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual void OnOK();
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

    afx_msg void OnAvailableBeginDrag();
    afx_msg void OnAvailableDragging();
    afx_msg void OnAvailableEndDrag();
    afx_msg void OnAvailableCancelDrag();
    afx_msg void OnSelectedBeginDrag();
    afx_msg void OnSelectedDragging();
    afx_msg void OnSelectedEndDrag();
    afx_msg void OnSelectedCancelDrag();
    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
