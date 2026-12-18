# SftBox/DLL Samples

C and C++/MFC sample projects for **SftBox/DLL 6.0**, a Win32 combo box control with a multi-column, hierarchical dropdown list, for applications written in C, C++ and MFC.

![SftBox/DLL with its parts labeled: the static portion, column headers with a sort indicator, row headers, tree lines, item and cell pictures, grid lines, the dropdown button and the sizing box](images/sftbox-dll.png)

**[Product page and free trial](https://softelvdm.com/Store/Product-Detail/Name/SftBox%20DLL%206%200?ProductId=3127)** · **[Documentation](https://softelvdm.com/Documentation/SftBox%20DLL%206%200)**

## What SftBox/DLL does

- Simple, dropdown and dropdown list combo boxes
- Multiple columns with optional column headers, shown in the dropdown portion, the static portion or both, with resizable and reorderable columns and sorting by any column
- Hierarchical items with tree lines and expand/collapse buttons
- Pictures for items, cells, column headers, row headers and the dropdown button: bitmaps, icons, image lists, color samples and GDI+ images
- An edit control portion with autocompletion and several search modes, using any column as edit and search column
- Font combo boxes, drag and drop, a virtual data source for large numbers of items, and tooltips for truncated text
- The SftBox/DLL Wizard designs and tests a combo box without programming and generates the C or C++/MFC code for it
- Dark mode through `SftBox_SetDarkMode` (`SFTBOX_DARKMODE_AUTO` follows the Windows light/dark setting, the default is `SFTBOX_DARKMODE_OFF`), Windows High Contrast, Per-Monitor DPI, and UI Automation for screen readers
- C and C++ with Visual Studio, with the MFC class supplied as source code, for 64-bit, 32-bit and ARM64 applications on Windows 10 and later, and static libraries for 32-bit and 64-bit applications
- Applications you build with SftBox/DLL ship royalty-free, with only the DLL redistributed

## Samples

| Sample | C | MFC | Shows |
| --- | --- | --- | --- |
| Colors | [C/Colors](C/Colors) | [MFC/Colors](MFC/Colors) | Color selection with a color sample for each item, a multi-column dropdown portion with column headers and a sizing box, and a color dialog opened by the first item |
| DataInput | [C/DataInput](C/DataInput) | [MFC/DataInput](MFC/DataInput) | Multi-column combo boxes for data entry with autocompletion, a selectable edit and search column, sorting by column header and a list of recently entered text |
| DragDrop | [C/DragDrop](C/DragDrop) | [MFC/DragDrop](MFC/DragDrop) | Drag and drop between two simple combo boxes: items are moved, text selected in the edit control portion is copied |
| Fonts | [C/Fonts](C/Fonts) | [MFC/Fonts](MFC/Fonts) | Font name, style and size selection for the display or a printer, with each font name shown in its own font |
| ItemImages | [C/ItemImages](C/ItemImages) | [MFC/ItemImages](MFC/ItemImages) | A hierarchy with item pictures, tree lines and expand/collapse buttons, and a picture on the dropdown button |

The documentation's [Samples](https://softelvdm.com/Documentation/SftBox%20DLL%206%200/Topic/g_samples) topic has a page for each sample.

## Building the samples

1. Install SftBox/DLL from the [product page](https://softelvdm.com/Store/Product-Detail/Name/SftBox%20DLL%206%200?ProductId=3127); the free trial works. Setup installs the product in `C:\Program Files (x86)\Softelvdm\SftBox DLL 6.0`, where the sample projects find its `Include` and `Lib` folders, and installs the DLLs in the Windows system folder, so the samples run as built.
2. Open a sample's `.sln` file in Visual Studio 2022 or later and run it. Each project builds 32-bit (Win32) and 64-bit (x64) applications.

If the product is installed in another folder, set the `SftBoxDLLDir` environment variable to that folder, or change the default in `Directory.Build.props`.

## AI coding assistants

GitHub Copilot, Claude Code and other assistants that support remote MCP servers can search and read the SftBox/DLL documentation through `https://softelvdm.com/mcp` after you sign in once with a softelvdm.com account. The documentation is also published as [llms.txt](https://softelvdm.com/llms.txt).

## License

The sample code in this repository is available under the [MIT License](LICENSE), so you can copy it into your own applications. SftBox/DLL itself is commercial software, licensed under the [Softel vdm License Agreement](https://softelvdm.com/Purchase/License%20Agreement).
