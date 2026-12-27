/****************************************************************************/
/* SftBox/DLL 6.0 - ComboBox Control for Windows                            */
/* Copyright (C) 1997, 2026  Softel vdm, Inc. All Rights Reserved.          */
/****************************************************************************/

#include "resource.h"

/////////////////////////////////////////////////////////////////////////////
// Pictures

enum {
    ICON_FOLDER, ICON_FOLDEROPEN, ICON_DOCUMENT, ICON_IMAGE, ICON_AUDIO, ICON_VIDEO,
    ICON_DRIVE, ICON_CDROM, ICON_NETWORK, ICON_PRINTER, ICON_FIND,
    ICON_COUNT
};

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
    HICON m_hIcon;
    HICON m_ahIcons[ICON_COUNT];        // pictures used by the combo boxes

    void LoadIcons(int dpi);
    static void FreeIcons(HICON* ahIcons);
    void InitFolders();
    void SetFolderPictures();
    void InitDevices();
    void SetDevicePictures();

    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual void OnOK();
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

    afx_msg void OnFoldersExpandCollapse();
    afx_msg void OnDpiChanged();

    DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
