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
    CSftBox     m_Folders;
    CSftBox     m_Devices;

protected:
    enum {
        ICON_FOLDER, ICON_FOLDEROPEN, ICON_DOCUMENT, ICON_IMAGE, ICON_AUDIO, ICON_VIDEO,
        ICON_DRIVE, ICON_CDROM, ICON_NETWORK, ICON_PRINTER, ICON_FIND,
        ICON_COUNT
    };

    HICON m_hIcon;
    HICON m_ahIcons[ICON_COUNT];        // pictures used by the combo boxes

    void InitFolders();
    void InitDevices();

    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual void OnOK();
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

    afx_msg void OnFoldersExpandCollapse();

    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
