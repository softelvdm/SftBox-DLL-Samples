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
    CSftBox     m_Background;
    CSftBox     m_Text;

protected:
    HICON m_hIcon;
    CBrush m_PreviewBrush;              // preview background
    COLORREF m_aCustomColors[16];       // custom colors of the color dialog

    void InitColorList(CSftBox& box, COLORREF custom, COLORREF selected);
    void SetColorSample(CSftBox& box, LONG index, COLORREF color);
    COLORREF GetSelectedColor(const CSftBox& box) const;
    void ChooseCustomColor(CSftBox& box);
    void UpdatePreview();

    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual void OnOK();
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

    afx_msg void OnBackgroundSelEndOK();
    afx_msg void OnTextSelEndOK();
    afx_msg void OnSelChange();
    afx_msg void OnSysColorChange();
    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
