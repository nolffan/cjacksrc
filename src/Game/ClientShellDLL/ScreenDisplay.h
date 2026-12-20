// ----------------------------------------------------------------------- //
//
// MODULE  : ScreenDisplay.h
//
// PURPOSE : Interface screen for setting display options
//
// (c) 1999-2001 Monolith Productions, Inc.  All Rights Reserved
//
// ----------------------------------------------------------------------- //

#ifndef _SCREEN_DISPLAY_H_
#define _SCREEN_DISPLAY_H_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "BaseScreen.h"


typedef struct ScreenDisplayResolution_t
{
    uint32 m_dwWidth;       // Screen width
    uint32 m_dwHeight;      // Screen height
    uint32 m_dwBitDepth;    // Screen bitdepth
} ScreenDisplayResolution;

typedef struct ScreenDisplayRenderer_t
{
    bool	m_bHWTnL;

	char	m_renderDll[200];		// The DLL name for the renderer
	char	m_internalName[200];	// This is what the DLLs use to identify a card
	char	m_description[200];		// The description of the renderer

	// An array of video resolutions
	CMoArray<ScreenDisplayResolution>	m_resolutionArray;
} ScreenDisplayRenderer;



class CScreenDisplay : public CBaseScreen
{
public:
	CScreenDisplay();
	virtual ~CScreenDisplay();

	// Build the screen
    LTBOOL   Build();

	// Handle input
    LTBOOL   OnLButtonUp(int x, int y);
    LTBOOL   OnRButtonUp(int x, int y);
    LTBOOL   OnLeft();
    LTBOOL   OnRight();
    LTBOOL   OnEnter();

	void	Escape();
    void    OnFocus(LTBOOL bFocus);

	void	ConfirmHardwareCursor(LTBOOL bReturn);

protected:
    uint32  OnCommand(uint32 dwCommand, uint32 dwParam1, uint32 dwParam2);

	// Build the array of resolutions
	void	GetRendererData();

	// Setup the resolution control based on the currently selected resolution
	void	SetupResolutionCtrl();

	// Sort the render resolution based on screen width and height
	void	SortRenderModes();

	// Gets a RMode structure based on resolution index
	RMode	GetRendererModeStruct(int nResolutionIndex);

	// Returns the currently selected resolution
	ScreenDisplayResolution	GetCurrentSelectedResolution();

	// Set the resolution for the resolution control.  If it cannot be found the
	// next highest resolution is selected.
	void	SetCurrentCtrlResolution(ScreenDisplayResolution resolution);

#ifdef CJACKSRC_MODERN
	// MODERN.md CL-32, CL-35, CL-36, CL-40, EN-35: the window mode, the 4:3
	// cinematics, the field of view, the frame rate limit and antialiasing
	void	ModernReadOptions();
	bool	ModernPrepareWindowMode(CUserProfile *pProfile);
	void	ModernApplyOptions(bool bNewWindow);
#endif


private:
	LTBOOL							m_bEscape;
	LTBOOL							m_bHardwareCursor;
	LTBOOL							m_bVSync;
	int								m_nGamma;

	CLTGUICycleCtrl					*m_pResolutionCtrl;		// The resolution control

	ScreenDisplayRenderer			m_rendererData;

	CLTGUISlider					*m_pGamma;
	CLTGUICycleCtrl					*m_pHardwareCursor;

#ifdef CJACKSRC_MODERN
	CLTGUICycleCtrl					*m_pModernWindowMode;	// MODERN.md CL-32
	uint8							m_nModernWindowMode;
	LTBOOL							m_bModernCinematics43;	// CL-35
	uint8							m_nModernFrameLimit;	// CL-40: index into kModernFrameLimits
	uint8							m_nModernFrameLimitRead;	// what it was on entry
	int								m_nModernFovY;			// CL-36: FovY, in degrees
	uint8							m_nModernAntiAlias;		// EN-35: index into kModernAntiAlias
#endif



};

#endif // _SCREEN_DISPLAY_H_