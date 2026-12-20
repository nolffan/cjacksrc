// ----------------------------------------------------------------------- //
//
// MODULE  : regmgr32_ini.cpp
//
// PURPOSE : MODERN.md APPS-9: CRegMgr32 (src/libs/RegMgr32/regmgr32.h),
//           which the launcher and the dedicated server keep their values
//           with, on settings.ini (settingsfile.h) instead of the
//           registry. The same class: src/libs/RegMgr32/regmgr32.cpp
//           compiles this in place of its retail body in the modern
//           build.
//
//           m_csKey is the key in use (the full path, as retail); m_hKey
//           is that registry key opened to read only, or NULL. A key "is
//           there" (OpenKey) when the file has its section or the registry
//           has the key. Values are read from the file first, then from
//           the registry key; they are written to the file only. Nothing
//           makes, writes or deletes a registry key or value.
//
//           Modern build only (CJACKSRC_MODERN).
//
// ----------------------------------------------------------------------- //

#include "settings/settingsfile.h"

BOOL CRegMgr32::Init()
{
	if (m_bIsInited)
		return FALSE;

	m_hKey = NULL;
	m_bIsInited = TRUE;
	return TRUE;
}

void CRegMgr32::Term()
{
	if (m_bIsInited)
	{
		CloseCurrentKey();
		m_bIsInited = FALSE;
	}
}

BOOL CRegMgr32::CloseCurrentKey()
{
	if (!m_bIsInited)
		return FALSE;

	if (m_hKey)
	{
		RegCloseKey(m_hKey);
		m_hKey = NULL;
	}
	m_csKey.Empty();
	return TRUE;
}

BOOL CRegMgr32::OpenKey(HKEY hRootKey, char *szKey1, char *szKey2, char *szKey3, char *szKey4,
						char *szKey5, char *szKey6, char *szKey7, char *szKey8, char *szKey9)
{
	if (!m_bIsInited || !hRootKey || !szKey1)
		return FALSE;

	CloseCurrentKey();

	m_csKey = CombineKeys(szKey1, szKey2, szKey3, szKey4, szKey5, szKey6, szKey7, szKey8, szKey9);
	m_hKey = CjsOpenRegKey(hRootKey, m_csKey);

	return m_hKey != NULL || CjsHasSection(CjsSection(m_csKey));
}

// As retail: FALSE when the key is there already, and then no key is in
// use. Nothing is made: the first value written makes the file's section.
BOOL CRegMgr32::CreateKey(HKEY hRootKey, char *szKey1, char *szKey2, char *szKey3, char *szKey4,
						  char *szKey5, char *szKey6, char *szKey7, char *szKey8, char *szKey9)
{
	if (!m_bIsInited || !hRootKey || !szKey1)
		return FALSE;

	if (!OpenKey(hRootKey, szKey1, szKey2, szKey3, szKey4, szKey5, szKey6, szKey7, szKey8, szKey9))
		return !m_csKey.IsEmpty();

	CloseCurrentKey();
	return FALSE;
}

// Removes the file's section; the registry stays as it is.
BOOL CRegMgr32::DeleteKey(HKEY hRootKey, char *szKey1, char *szKey2, char *szKey3, char *szKey4,
						  char *szKey5, char *szKey6, char *szKey7, char *szKey8, char *szKey9)
{
	if (!m_bIsInited || !hRootKey || !szKey1)
		return FALSE;

	CloseCurrentKey();

	CString csKey = CombineKeys(szKey1, szKey2, szKey3, szKey4, szKey5, szKey6, szKey7, szKey8, szKey9);
	return CjsDeleteSection(CjsSection(csKey));
}

// ----------------------------------------------------------------------- //
//  The values of the key in use
// ----------------------------------------------------------------------- //

BOOL CRegMgr32::SetField(char *sField, char *sValue)
{
	if (!m_bIsInited || m_csKey.IsEmpty() || !sField || !sValue)
		return FALSE;
	return CjsWriteString(CjsSection(m_csKey), sField, sValue);
}

BOOL CRegMgr32::SetField(char *sField, void *pValue, int nLen)
{
	if (!m_bIsInited || m_csKey.IsEmpty() || !sField || !pValue)
		return FALSE;
	return CjsWriteBinary(CjsSection(m_csKey), sField, pValue, nLen);
}

BOOL CRegMgr32::SetField(char *sField, DWORD dwValue)
{
	if (!m_bIsInited || m_csKey.IsEmpty() || !sField)
		return FALSE;
	return CjsWriteNumber(CjsSection(m_csKey), sField, dwValue);
}

BOOL CRegMgr32::GetField(char *sField, char *sValue, DWORD &dwSize)
{
	if (!m_bIsInited || m_csKey.IsEmpty() || !sField || !sValue || !dwSize)
		return FALSE;

	int nFile = CjsFileString(CjsSection(m_csKey), sField, sValue, &dwSize);
	if (nFile >= 0)
		return nFile;
	return CjsRegString(m_hKey, sField, sValue, &dwSize);
}

BOOL CRegMgr32::GetField(char *sField, void *pValue, DWORD &dwSize)
{
	if (!m_bIsInited || m_csKey.IsEmpty() || !sField || !pValue || !dwSize)
		return FALSE;

	int nFile = CjsFileBinary(CjsSection(m_csKey), sField, pValue, &dwSize);
	if (nFile >= 0)
		return nFile;
	return CjsRegBinary(m_hKey, sField, pValue, &dwSize);
}

BOOL CRegMgr32::GetField(char *sField, DWORD *pdwValue)
{
	if (!m_bIsInited || m_csKey.IsEmpty() || !sField || !pdwValue)
		return FALSE;

	int nFile = CjsFileNumber(CjsSection(m_csKey), sField, pdwValue);
	if (nFile >= 0)
		return nFile;
	return CjsRegNumber(m_hKey, sField, pdwValue);
}

// Removes the value from the file. A value in the registry stays, and the
// next read finds it there.
BOOL CRegMgr32::DeleteField(char *sField)
{
	if (!m_bIsInited || m_csKey.IsEmpty() || !sField)
		return FALSE;
	return CjsDeleteValue(CjsSection(m_csKey), sField);
}

// ----------------------------------------------------------------------- //
//  The values of a key named in the call
// ----------------------------------------------------------------------- //

BOOL CRegMgr32::SetField(char *sField, char *sValue, HKEY hRootKey, char *szKey1, char *szKey2, char *szKey3, char *szKey4,
						 char *szKey5, char *szKey6, char *szKey7, char *szKey8, char *szKey9)
{
	if (!sField || !sValue || !hRootKey || !szKey1) return FALSE;
	CString csKey = CombineKeys(szKey1, szKey2, szKey3, szKey4, szKey5, szKey6, szKey7, szKey8, szKey9);
	return CjsWriteString(CjsSection(csKey), sField, sValue);
}

BOOL CRegMgr32::SetField(char *sField, void *pValue, int nLen, HKEY hRootKey, char *szKey1, char *szKey2, char *szKey3, char *szKey4,
						 char *szKey5, char *szKey6, char *szKey7, char *szKey8, char *szKey9)
{
	if (!sField || !pValue || !hRootKey || !szKey1) return FALSE;
	CString csKey = CombineKeys(szKey1, szKey2, szKey3, szKey4, szKey5, szKey6, szKey7, szKey8, szKey9);
	return CjsWriteBinary(CjsSection(csKey), sField, pValue, nLen);
}

BOOL CRegMgr32::SetField(char *sField, DWORD dwValue, HKEY hRootKey, char *szKey1, char *szKey2, char *szKey3, char *szKey4,
						 char *szKey5, char *szKey6, char *szKey7, char *szKey8, char *szKey9)
{
	if (!sField || !hRootKey || !szKey1) return FALSE;
	CString csKey = CombineKeys(szKey1, szKey2, szKey3, szKey4, szKey5, szKey6, szKey7, szKey8, szKey9);
	return CjsWriteNumber(CjsSection(csKey), sField, dwValue);
}

BOOL CRegMgr32::GetField(char *sField, char *sValue, DWORD &dwSize, HKEY hRootKey, char *szKey1, char *szKey2, char *szKey3, char *szKey4,
						 char *szKey5, char *szKey6, char *szKey7, char *szKey8, char *szKey9)
{
	if (!sField || !sValue || !dwSize || !hRootKey || !szKey1) return FALSE;
	CString csKey = CombineKeys(szKey1, szKey2, szKey3, szKey4, szKey5, szKey6, szKey7, szKey8, szKey9);

	int nFile = CjsFileString(CjsSection(csKey), sField, sValue, &dwSize);
	if (nFile >= 0) return nFile;

	HKEY hKey = CjsOpenRegKey(hRootKey, csKey);
	BOOL bOK = CjsRegString(hKey, sField, sValue, &dwSize);
	if (hKey) RegCloseKey(hKey);
	return bOK;
}

BOOL CRegMgr32::GetField(char *sField, void *pValue, DWORD &dwSize, HKEY hRootKey, char *szKey1, char *szKey2, char *szKey3, char *szKey4,
						 char *szKey5, char *szKey6, char *szKey7, char *szKey8, char *szKey9)
{
	if (!sField || !pValue || !dwSize || !hRootKey || !szKey1) return FALSE;
	CString csKey = CombineKeys(szKey1, szKey2, szKey3, szKey4, szKey5, szKey6, szKey7, szKey8, szKey9);

	int nFile = CjsFileBinary(CjsSection(csKey), sField, pValue, &dwSize);
	if (nFile >= 0) return nFile;

	HKEY hKey = CjsOpenRegKey(hRootKey, csKey);
	BOOL bOK = CjsRegBinary(hKey, sField, pValue, &dwSize);
	if (hKey) RegCloseKey(hKey);
	return bOK;
}

BOOL CRegMgr32::GetField(char *sField, DWORD *pdwValue, HKEY hRootKey, char *szKey1, char *szKey2, char *szKey3, char *szKey4,
						 char *szKey5, char *szKey6, char *szKey7, char *szKey8, char *szKey9)
{
	if (!sField || !pdwValue || !hRootKey || !szKey1) return FALSE;
	CString csKey = CombineKeys(szKey1, szKey2, szKey3, szKey4, szKey5, szKey6, szKey7, szKey8, szKey9);

	int nFile = CjsFileNumber(CjsSection(csKey), sField, pdwValue);
	if (nFile >= 0) return nFile;

	HKEY hKey = CjsOpenRegKey(hRootKey, csKey);
	BOOL bOK = CjsRegNumber(hKey, sField, pdwValue);
	if (hKey) RegCloseKey(hKey);
	return bOK;
}

BOOL CRegMgr32::DeleteField(char *sField, HKEY hRootKey, char *szKey1, char *szKey2, char *szKey3, char *szKey4,
							char *szKey5, char *szKey6, char *szKey7, char *szKey8, char *szKey9)
{
	if (!sField || !hRootKey || !szKey1) return FALSE;
	CString csKey = CombineKeys(szKey1, szKey2, szKey3, szKey4, szKey5, szKey6, szKey7, szKey8, szKey9);
	return CjsDeleteValue(CjsSection(csKey), sField);
}

// ----------------------------------------------------------------------- //
//  As retail: the key strings joined with '\'
// ----------------------------------------------------------------------- //

CString CRegMgr32::CombineKeys(char *szKey1, char *szKey2, char *szKey3, char *szKey4,
							   char *szKey5, char *szKey6, char *szKey7, char *szKey8, char *szKey9)
{
	char* apKeys[9] = { szKey1, szKey2, szKey3, szKey4, szKey5, szKey6, szKey7, szKey8, szKey9 };
	CString buf;
	for (int i = 0; i < 9 && apKeys[i]; i++)
	{
		if (i) buf += '\\';
		buf += apKeys[i];
	}
	return buf;
}
