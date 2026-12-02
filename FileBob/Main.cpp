#ifdef _WIN32

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <Windows.h>
#include <windowsx.h>
#include <Richedit.h>
#include <commctrl.h>

#define IDC_RICHEDIT10				5

#define ID_FILE_NEW					2000
#define ID_FILE_SAVE_AS				2001
#define ID_FILE_OPEN				2002
#define ID_FILE_EXIT				2003


#define ID_EDIT_UNDO				2007
#define ID_EDIT_CUT					2008
#define ID_EDIT_COPY				2009
#define ID_EDIT_PASTE				2010
#define ID_EDIT_DELETE				2011
#define ID_EDIT_SELECTALL			2012

#define ID_COLOR_BLACK				2013
#define ID_COLOR_RED				2014
#define ID_COLOR_GREEN				2015
#define ID_COLOR_BLUE				2016
#define ID_COLOR_YELLOW				2017
#define ID_COLOR_WHITE				2018

#define ID_HELP_ABOUT				2019

#define ID_FORMAT_BOLD				2020
#define ID_FORMAT_ITALIC			2021
#define ID_FORMAT_UNDERLINE			2022
#define ID_FORMAT_FONT				2023
#define ID_FORMAT_PARAG_LEFT		2024
#define ID_FORMAT_PARAG_RIGHT		2025
#define ID_FORMAT_PARAG_CENTER		2026

#define GetHinstance GetModuleHandle(NULL)
#define MAX_LEN_STR						512

char szClassName[] = "RFT App";
char szAppTitle[] = "Rich Text Editor";

HWND hEdit;
HINSTANCE hRTFLib;
HMENU hMenu;
HMENU hFile;
HMENU MenuEdit;
HMENU MenuColor;
HMENU MenuFormat;
HMENU MenuAbout;
static RECT rc;
static HDC hDC;


void Wnd_OnSetFocus(HWND hwnd)
{
	SetFocus(hwnd);
}

void Wnd_OnSize(HWND hwnd, UINT state, int cx, int cy)
{
	MoveWindow(hwnd, 0, 0, cx, cy, TRUE);
}


DWORD CALLBACK OpenStreamCallBack(DWORD dwCookie, LPBYTE pbBuff, LONG cb, LONG *pcb)
{
	*pcb = _lread((HFILE)dwCookie, pbBuff, cb);

	if(*pcb <= 0)
		*pcb = 0;

	return 0;
}

void FileOpen(HWND hwnd)
{
	OPENFILENAME Ofn;

	char szFile[280];
	char szDirName[280];
	char szFileTitle[280];
	char szFilter[265] = 
	"Rich File Text\0*.rft\0Text Files\0*.txt\0";
	"Any Files\0*.*\0";

	HFILE hFile;
	OFSTRUCT of;
	EDITSTREAM es;

	ZeroMemory(&Ofn, sizeof(Ofn));
	ZeroMemory(&szDirName, sizeof(szDirName));
	ZeroMemory(&szFileTitle, sizeof(szFileTitle));


	GetCurrentDirectory(sizeof(szDirName), szDirName);
	szFile[0] = '\0';

	Ofn.lStructSize = sizeof(Ofn);
	Ofn.hwndOwner = hwnd;
	Ofn.lpstrFilter = szFilter;
	Ofn.lpstrInitialDir = szDirName;
	Ofn.nFilterIndex = 1;
	Ofn.lpstrFile = szFile;
	*(Ofn.lpstrFile) = 0;
	Ofn.nMaxFile = sizeof(szFile);
	Ofn.lpstrFileTitle = szFileTitle;
	*(Ofn.lpstrFileTitle) = 0;
	Ofn.nMaxFileTitle = sizeof(szFileTitle);
	Ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;


	if(GetOpenFileName(&Ofn))
	{
		if(*Ofn.lpstrFile)
		{
			hFile = OpenFile(Ofn.lpstrFile, &of, OF_READ);

			es.dwCookie = (DWORD)hFile;
			es.dwError = 0;
			es.pfnCallback = OpenStreamCallBack;

			_strupr(&Ofn.lpstrFile[Ofn.nFileExtension]);

			if(!strncmp(&Ofn.lpstrFile[Ofn.nFileExtension], "RFT", 3))
				SendMessage(hEdit, EM_STREAMIN, SF_RTF | SFF_PLAINRTF, (LPARAM)&es);
			else
				SendMessage(hEdit, EM_STREAMIN, SF_TEXT, (LPARAM)&es);

			_lclose(hFile);

			SendMessage(hEdit, EM_SETMODIFY, FALSE, 0);
		}
	}
}

DWORD CALLBACK SaveCallback(DWORD dwcookie, LPBYTE pbBuff, LONG cb, LONG *pcb)
{
	cb = _lwrite((HFILE)dwcookie, (LPCCH)pbBuff, cb);
	*pcb = cb;
	return 0;
}

void FileSaveAs(HWND hwnd)
{
	OPENFILENAME ofn;
	
	char szFile[MAX_LEN_STR] = "untitled.rft";
	char szDirName[MAX_LEN_STR];
	char szFileTitle[MAX_LEN_STR];


	char szFilter[MAX_LEN_STR] = "Rich Files Text\0*.rft\0Text Files\0*.txt\0" "Any Files\0*.*\0";

	HFILE hFile;
	OFSTRUCT of;
	EDITSTREAM es;

	ZeroMemory(&ofn, sizeof(ofn));
	ZeroMemory(&szDirName, sizeof(szDirName));
	ZeroMemory(&szFileTitle, sizeof(szFileTitle));

	GetCurrentDirectory(sizeof(szDirName), szDirName);

	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = hwnd;
	ofn.lpstrFilter = szFilter;
	ofn.lpstrInitialDir = szDirName;
	ofn.nFilterIndex = 1;
	ofn.lpstrFile = szFile;
	*(ofn.lpstrFile) = 0;
	ofn.nMaxFile = sizeof(szFile);
	ofn.lpstrFileTitle = szFileTitle;
	*(ofn.lpstrFileTitle) = 0;
	ofn.nMaxFileTitle = sizeof(szFileTitle);
	ofn.lpstrDefExt = "rft";
	ofn.Flags = OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY;

	if(GetSaveFileName(&ofn))
	{
		if(*ofn.lpstrFile)
		{
			hFile = OpenFile(ofn.lpstrFile, &of, OF_CREATE);

			es.dwCookie = hFile;
			es.dwError = 0;
			es.pfnCallback = SaveCallback;

			_strupr(&ofn.lpstrFile[ofn.nFileExtension]);

			if(!strncmp(&ofn.lpstrFile[ofn.nFileExtension], "RFT", 3))
				SendMessage(hEdit, EM_STREAMOUT, SF_RTF | SF_USECODEPAGE, (LPARAM)&es);
			else
				SendMessage(hEdit, EM_STREAMOUT, SF_TEXT, (LPARAM)&es);

			_lclose(hFile);

			SendMessage(hEdit, EM_SETMODIFY, FALSE, 0L);
		}
	}
}


//void Wnd_OnCreateRichEdit(HWND hwnd)
//{
//	RECT rc;
//
//	GetClientRect(hwnd, &rc);
//
//	hEdit = CreateWindowEx(
//		0L,
//		RICHEDIT_CLASS,
//		"",
//		WS_VISIBLE | WS_CHILD | WS_BORDER | WS_HSCROLL | WS_VSCROLL | ES_NOHIDESEL | ES_AUTOVSCROLL | ES_MULTILINE | ES_SAVESEL | ES_SUNKEN,
//		0, 0,
//		rc.right - rc.left, rc.bottom - rc.top,
//		hwnd,
//		nullptr,
//		GetHinstance,
//		nullptr
//	);
//
//}

void Wnd_OnCreateMenu(HWND hwnd)
{
	hMenu = CreateMenu();
	hFile = CreateMenu();
	MenuEdit = CreateMenu();
	MenuColor = CreatePopupMenu();
	MenuFormat = CreateMenu();
	MenuAbout = CreateMenu();


	AppendMenu(hMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(hFile), "&Файл");

	AppendMenu(hFile, MF_STRING, ID_FILE_NEW, "&Новый Файл");
	AppendMenu(hFile, MF_STRING, ID_FILE_SAVE_AS, "&Сохранить как");
	AppendMenu(hFile, MF_STRING, ID_FILE_OPEN, "&Открыть");
	
	AppendMenu(hFile, MF_SEPARATOR, NULL, NULL);
	AppendMenu(hFile, MF_STRING, ID_FILE_EXIT, "&Выход");


	AppendMenu(hMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(MenuEdit), "&Редактор");

	AppendMenu(MenuEdit, MF_STRING, ID_EDIT_UNDO, "&Отменить");
	AppendMenu(MenuEdit, MF_STRING, ID_EDIT_CUT, "&Отрезать");
	AppendMenu(MenuEdit, MF_STRING, ID_EDIT_COPY, "&Скопировать");
	AppendMenu(MenuEdit, MF_STRING, ID_EDIT_PASTE, "&Вставить");
	AppendMenu(MenuEdit, MF_POPUP | MF_STRING, reinterpret_cast<UINT_PTR>(MenuColor), "Цвета");
	AppendMenu(MenuEdit, MF_SEPARATOR, NULL, NULL);
	AppendMenu(MenuEdit, MF_STRING, ID_EDIT_SELECTALL, "&Выбрать все");
	AppendMenu(MenuEdit, MF_STRING, ID_EDIT_DELETE, "&Удалить выбранное");

	AppendMenu(MenuColor, MF_STRING, ID_COLOR_BLACK, "Черный");
	AppendMenu(MenuColor, MF_STRING, ID_COLOR_RED, "Красный");
	AppendMenu(MenuColor, MF_STRING, ID_COLOR_GREEN, "Зеленый");
	AppendMenu(MenuColor, MF_STRING, ID_COLOR_BLUE, "Синий");
	AppendMenu(MenuColor, MF_STRING, ID_COLOR_YELLOW, "Желтый");
	AppendMenu(MenuColor, MF_STRING, ID_COLOR_WHITE, "Белый");
	
	AppendMenu(hMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(MenuFormat), "&Формат");

	AppendMenu(MenuFormat, MF_STRING, ID_FORMAT_BOLD, "&Жирный");
	AppendMenu(MenuFormat, MF_STRING, ID_FORMAT_ITALIC, "&Курсивный");
	AppendMenu(MenuFormat, MF_STRING, ID_FORMAT_UNDERLINE, "&Подчеркивание");
	AppendMenu(MenuFormat, MF_STRING, ID_FORMAT_FONT, "&Шрифт/Размер");
	AppendMenu(MenuFormat, MF_SEPARATOR, NULL, NULL);
	AppendMenu(MenuFormat, MF_STRING, ID_FORMAT_PARAG_LEFT, "&Левая");
	AppendMenu(MenuFormat, MF_STRING, ID_FORMAT_PARAG_RIGHT, "&Правая");
	AppendMenu(MenuFormat, MF_STRING, ID_FORMAT_PARAG_CENTER, "&Середина");

	AppendMenu(hMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(MenuAbout), "&Помощь");
	
	AppendMenu(MenuAbout, MF_STRING, ID_HELP_ABOUT, "&Об Программе");

	SetMenu(hwnd, hMenu);
}


int CALLBACK wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR lpCmdLine, int nCmdShow)
{
	hRTFLib = LoadLibrary("RICHED32.DLL");

	MSG msg{};

	static HWND hwnd{};

	WNDCLASSEX WindowInfo = { sizeof(WNDCLASSEX) };

	if(!hRTFLib)
		return FALSE;
	
	WindowInfo.cbClsExtra = 0;
	WindowInfo.cbWndExtra = 0;	
	WindowInfo.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
	WindowInfo.hInstance = hInstance;
	WindowInfo.style = CS_HREDRAW | CS_VREDRAW;
	WindowInfo.hIcon = LoadIcon(hInstance, IDI_APPLICATION);
	WindowInfo.hIconSm = WindowInfo.hIcon;
	WindowInfo.hCursor = LoadCursor(hInstance, IDC_ARROW);
	WindowInfo.lpfnWndProc = [](HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)->LRESULT 	
	{
		switch(uMsg)
		{
			case WM_CREATE:
			{
				PARAFORMAT2 LineNumber;
				Wnd_OnCreateMenu(hwnd);

				hEdit = CreateWindowEx(
					0L,
					"RICHEDIT",
					" ",
					WS_VISIBLE | WS_CHILD | WS_BORDER | WS_HSCROLL | WS_VSCROLL | ES_AUTOVSCROLL | ES_AUTOHSCROLL | ES_MULTILINE | ES_SAVESEL | ES_SUNKEN | ES_SELECTIONBAR | ES_NOHIDESEL,
					0, 0,
					0, 0,
					hwnd,
					reinterpret_cast<HMENU>(IDC_RICHEDIT10),
					GetHinstance,
					nullptr
				);

				if(hEdit == NULL)
					return false;

				SetFocus(hEdit);

				ZeroMemory(&LineNumber, sizeof(LineNumber));

				LineNumber.cbSize = sizeof(LineNumber);

				SendMessage(hEdit, EM_GETPARAFORMAT, NULL, (LPARAM)&LineNumber);

				LineNumber.dwMask = PFM_NUMBERING | PFM_NUMBERINGSTART | PFM_NUMBERINGTAB | PFM_NUMBERINGSTYLE | PFM_BORDER | PFM_OFFSET | PFM_LINESPACING | PFM_STYLE | PFM_BOX | PFM_NOWIDOWCONTROL;
				LineNumber.wNumberingStart = 1;
				LineNumber.wNumberingStyle = PFNS_PLAIN;
				LineNumber.wNumberingTab = 900;
				LineNumber.wBorderSpace = 200;
				LineNumber.wBorderWidth = 20;
				LineNumber.wBorders = 32;
				LineNumber.wNumbering = PFN_ARABIC;
				LineNumber.dxStartIndent = 0;
				LineNumber.dxRightIndent = 100;
				LineNumber.dxOffset = 1;
				LineNumber.wAlignment = PFA_LEFT;
				LineNumber.cTabCount = 1;
				LineNumber.rgxTabs[1] = '  ';
				LineNumber.dySpaceBefore = 3;
				LineNumber.dySpaceAfter = 3;
				LineNumber.dyLineSpacing = 10;
				LineNumber.sStyle = 10;
				LineNumber.bLineSpacingRule = 5;
				LineNumber.wShadingWeight = 90;
				LineNumber.wShadingStyle = 7;
				LineNumber.wEffects = PFE_NOWIDOWCONTROL;

				

				SendMessage(hEdit, EM_SETPARAFORMAT, NULL, (LPARAM)&LineNumber);

				//SendMessage(hEdit, EM_SETBKGNDCOLOR, NULL, RGB(255, 0, 0));

				break;
			}
			case WM_DESTROY:
			{
				//Wnd_OnDestroy();

				if(hEdit)
					DestroyWindow(hEdit);

				if(hRTFLib)
					FreeLibrary(hRTFLib);

				

				//PostQuitMessage(0);
				std::string Question = "?";
				std::string mFile;
				std::string strSave = u8"Сохранить изменения в файле " + mFile + Question;
				int choice;
				choice = MessageBox(hwnd, (LPCSTR)&strSave, "RFT App", MB_YESNOCANCEL | MB_ICONQUESTION);

				switch(choice)
				{
					case IDYES:
					{
						FileSaveAs(hEdit);

						PostQuitMessage(0);

						break;
					}
					case IDNO:
					{
						PostQuitMessage(0);
						break;
					}
					case IDCANCEL:
					{
						PostQuitMessage(0);
						break;
					}
				}
				
				break;
			}

			case WM_SIZE:
			{
				UINT width = LOWORD(lParam);
				UINT height = HIWORD(lParam);
				MoveWindow(hEdit, 0, 0, width, height, TRUE);
				break;
			}
			case WM_PAINT:
			{
				PAINTSTRUCT ps;

				GetClientRect(hwnd, &rc);

				hDC = BeginPaint(hwnd, &ps);

				EndPaint(hwnd, &ps);

				break;
			}
			case WM_COMMAND:
			{
				CHARFORMAT cf;

				CHOOSEFONT cFont;

				LOGFONT Lf;

				HDC CHdc;

				PARAFORMAT Pf;

				switch(LOWORD(wParam))
				{
					case ID_COLOR_BLACK:
					{
						cf.cbSize = sizeof(cf);

						SendMessage(hEdit, EM_GETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);

						cf.dwMask = CFM_COLOR;
						cf.crTextColor = RGB(0, 0, 0);
						cf.dwEffects = 0;

						SendMessage(hEdit, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
						
						break;
					}
					case ID_COLOR_RED:
					{

						cf.cbSize = sizeof(cf);

						SendMessage(hEdit, EM_GETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);

						cf.dwMask = CFM_COLOR;
						cf.crTextColor = RGB(255, 0, 0);
						cf.dwEffects = 0;

						SendMessage(hEdit, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);


						break;
					}
					case ID_COLOR_GREEN:
					{

						cf.cbSize = sizeof(cf);

						SendMessage(hEdit, EM_GETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);

						cf.dwMask = CFM_COLOR;
						cf.crTextColor = RGB(0, 255, 0);
						cf.dwEffects = 0;

						SendMessage(hEdit, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);

						break;
					}
					case ID_COLOR_BLUE:
					{

						cf.cbSize = sizeof(cf);

						SendMessage(hEdit, EM_GETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);

						cf.dwMask = CFM_COLOR;
						cf.crTextColor = RGB(0, 0, 255);
						cf.dwEffects = 0;

						SendMessage(hEdit, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);

						break;
					}
					case ID_COLOR_YELLOW:
					{

						cf.cbSize = sizeof(cf);

						SendMessage(hEdit, EM_GETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);

						cf.dwMask = CFM_COLOR;
						cf.crTextColor = RGB(255, 255, 0);
						cf.dwEffects = 0;

						SendMessage(hEdit, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);

						break;
					}
					case ID_COLOR_WHITE:
					{

						cf.cbSize = sizeof(cf);

						SendMessage(hEdit, EM_GETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);

						cf.dwMask = CFM_COLOR;
						cf.crTextColor = RGB(255, 255, 255);
						cf.dwEffects = 0;

						SendMessage(hEdit, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);


						break;
					}
					case ID_FORMAT_BOLD:
					{
						cf.cbSize = sizeof(cf);

						SendMessage(hEdit, EM_GETCHARFORMAT, TRUE, (LPARAM)&cf);

						cf.dwMask = CFM_BOLD;

						cf.dwEffects ^= CFE_BOLD;

						SendMessage(hEdit, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);

						break;
					}
					case ID_FORMAT_ITALIC:
					{
						cf.cbSize = sizeof(cf);

						SendMessage(hEdit, EM_GETCHARFORMAT, TRUE, (LPARAM)&cf);

						cf.dwMask = CFM_ITALIC;

						cf.dwEffects ^= CFE_ITALIC;

						SendMessage(hEdit, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);

						break;
					}
					case ID_FORMAT_UNDERLINE:
					{
						cf.cbSize = sizeof(cf);

						SendMessage(hEdit, EM_GETCHARFORMAT, TRUE, (LPARAM)&cf);

						cf.dwMask = CFM_UNDERLINE;

						cf.dwEffects ^= CFE_UNDERLINE;

						SendMessage(hEdit, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);

						break;
					}
					case ID_FORMAT_FONT:
					{
						cf.cbSize = sizeof(cf);

						SendMessage(hEdit, EM_GETCHARFORMAT, TRUE, (LPARAM)&cf);

						ZeroMemory(&cFont, sizeof(cFont));
						ZeroMemory(&Lf, sizeof(Lf));

						CHdc = GetDC(hwnd);

						Lf.lfItalic = static_cast<int>(cf.dwEffects & CFE_ITALIC);
						Lf.lfUnderline = static_cast<int>(cf.dwEffects & CFE_UNDERLINE);

						Lf.lfHeight = -cf.yHeight / 20;

						Lf.lfCharSet = ANSI_CHARSET;

						Lf.lfQuality = DEFAULT_QUALITY;

						Lf.lfPitchAndFamily = cf.bPitchAndFamily;

						lstrcpy(Lf.lfFaceName, cf.szFaceName);

						if(cf.dwEffects & CFE_BOLD)
							Lf.lfWeight = FW_BOLD;
						else
							Lf.lfWeight = FW_NORMAL;

						cFont.lStructSize = sizeof(cFont);
						cFont.Flags = CF_SCREENFONTS | CF_INITTOLOGFONTSTRUCT;
						cFont.hDC = CHdc;
						cFont.hwndOwner = hwnd;
						cFont.lpLogFont = &Lf;
						cFont.rgbColors = RGB(0, 0, 0);
						cFont.nFontType = SCREEN_FONTTYPE;


						if(ChooseFont(&cFont))
						{
							cf.dwMask = CFM_BOLD | CFM_FACE | CFM_ITALIC | CFM_UNDERLINE | CFM_SIZE | CFM_OFFSET;

							cf.yHeight = -Lf.lfHeight * 20;

							cf.dwEffects = 0;

							if(Lf.lfUnderline)
								cf.dwEffects |= CFE_UNDERLINE;

							if(Lf.lfHeight == FW_BOLD)
								cf.dwEffects |= CFE_BOLD;

							if(Lf.lfItalic)
								cf.dwEffects |= CFE_ITALIC;

							cf.bPitchAndFamily = Lf.lfPitchAndFamily;

							lstrcpy(cf.szFaceName, Lf.lfFaceName);

							SendMessage(hEdit, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
						}

						ReleaseDC(hwnd, CHdc);

						break;
					}
					case ID_FORMAT_PARAG_RIGHT:
					{
						Pf.cbSize = sizeof(Pf);
						Pf.dwMask = PFM_ALIGNMENT;
						Pf.wAlignment = PFA_RIGHT;
						SendMessage(hEdit, EM_SETPARAFORMAT, 0, (LPARAM)&Pf);
						break;
					}
					case ID_FORMAT_PARAG_LEFT:
					{
						Pf.cbSize = sizeof(Pf);
						Pf.dwMask = PFM_ALIGNMENT;
						Pf.wAlignment = PFA_LEFT;
						SendMessage(hEdit, EM_SETPARAFORMAT, 0, (LPARAM)&Pf);
						break;
					}
					case ID_FORMAT_PARAG_CENTER:
					{
						Pf.cbSize = sizeof(Pf);
						Pf.dwMask = PFM_ALIGNMENT;
						Pf.wAlignment = PFA_CENTER;
						SendMessage(hEdit, EM_SETPARAFORMAT, 0, (LPARAM)&Pf);
						break;
					}
					case ID_EDIT_UNDO:
					{
						SendMessage(hEdit, EM_UNDO, 0, 0);
						break;
					}
					case ID_EDIT_CUT:
					{
						SendMessage(hEdit, WM_CUT, 0, 0);
						break;
					}
					case ID_EDIT_COPY:
					{
						SendMessage(hEdit, WM_COPY, 0, 0);
						break;
					}
					case ID_EDIT_PASTE:
					{
						SendMessage(hEdit, WM_PASTE, 0, 0);
						break;
					}
					case ID_EDIT_DELETE:
					{
						SendMessage(hEdit, WM_CLEAR, 0, 0);
						break;
					}
					case ID_EDIT_SELECTALL:
					{
						CHARRANGE cr;

						cr.cpMin = 0;
						cr.cpMax = -1;

						SendMessage(hEdit, EM_EXSETSEL, 0, (LPARAM)&cr);

						break;
					}
					case ID_FILE_NEW:
					{
						SetWindowText(hEdit, "\0");
						break;
					}
					case ID_FILE_OPEN:
					{
						FileOpen(hwnd);
						break;
					}
					case ID_FILE_SAVE_AS:
					{
						FileSaveAs(hwnd);
						break;
					}
					case ID_FILE_EXIT:
					{
						PostQuitMessage(0);
						break;
					}
					case ID_HELP_ABOUT:
					{
						MessageBox(hwnd, "Rich Files Text ver 0.1.\n"
										 "Copyright © Fr0w 2026, All Rights Reserved. \n",
								   szAppTitle, MB_OK | MB_ICONINFORMATION);
						break;
					}
				}
			}
			//default:
				//return DefWindowProc(hwnd, uMsg, wParam, lParam);
		}
		return DefWindowProc(hwnd, uMsg, wParam, lParam);
	};

	WindowInfo.lpszMenuName = nullptr;
	WindowInfo.lpszClassName = szClassName;

	if(!RegisterClassEx(&WindowInfo))
	{
		MessageBox(NULL, "failed the Register Class", "Error", MB_OK | MB_ICONERROR);
		return 0;
	}

	hwnd = CreateWindow(
		WindowInfo.lpszClassName,
		"Window Text Editor RTF",
		WS_OVERLAPPEDWINDOW,
		100, 100,
		1920, 1080,
		nullptr,
		nullptr,
		WindowInfo.hInstance,
		nullptr
	);

	if(!hwnd)
	{
		MessageBox(NULL, "failed the Create Window HWND", "Error", MB_OK | MB_ICONERROR);
		return 0;
	}

	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);

	while(GetMessage(&msg, NULL, 0, 0) > 0)
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}


	return static_cast<int>(msg.wParam);
}



#endif