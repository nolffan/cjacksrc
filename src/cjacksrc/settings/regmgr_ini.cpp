// ----------------------------------------------------------------------- //
//
// MODULE  : regmgr_ini.cpp
//
// PURPOSE : MODERN.md APPS-9: CRegMgr (src/libs/RegMgr/regmgr.h), which
//           the game DLLs (CVersionMgr: the CD key, the profile last used,
//           the cheats' and the missions' flags) and the dedicated server
//           keep their values with, on settings.ini (settingsfile.h)
//           instead of the registry. The same class:
//           src/libs/RegMgr/regmgr.cpp compiles this in place of its
//           retail body in the modern build.
//
//           m_sSection is the key's section in the file; m_hSubKey is the
//           registry key opened to read only, or NULL. Values are read
//           from the file first, then from the registry key; they are
//           written to the file only. Nothing makes, writes or deletes a
//           registry key or value.
//
//           Modern build only (CJACKSRC_MODERN).
//
// ----------------------------------------------------------------------- //

#include "settings/settingsfile.h"

// The key's path under the root, and its section: Company\App\Version and
// the subkey, if any.
static void ModernKeyPath(char* pPath, size_t nPathLen, const char* sRoot2, const char* sCompany,
						  const char* sApp, const char* sVersion, const char* sSubKey)
{
	_snprintf(pPath, nPathLen - 1, "%s\\%s\\%s\\%s%s%s", sRoot2 ? sRoot2 : "Software", sCompany, sApp, sVersion,
		(sSubKey && sSubKey[0]) ? "\\" : "", (sSubKey && sSubKey[0]) ? sSubKey : "");
	pPath[nPathLen - 1] = '\0';
}

BOOL CRegMgr::Init(const char* sCompany, const char* sApp, const char* sVersion, const char* sSubKey, HANDLE hRootKey, char* sRoot2)
{
	if (!sCompany || !sApp || !sVersion)
		return FALSE;

	strncpy(m_sApp, sApp, sizeof(m_sApp) - 1);
	m_sApp[sizeof(m_sApp) - 1] = '\0';
	m_sCompany[0] = '\0';
	strncpy(m_sCompany, sCompany, sizeof(m_sCompany) - 1);
	m_sCompany[sizeof(m_sCompany) - 1] = '\0';
	strncpy(m_sVersion, sVersion, sizeof(m_sVersion) - 1);
	m_sVersion[sizeof(m_sVersion) - 1] = '\0';
	m_sRoot2[0] = '\0';
	if (sRoot2)
	{
		strncpy(m_sRoot2, sRoot2, sizeof(m_sRoot2) - 1);
		m_sRoot2[sizeof(m_sRoot2) - 1] = '\0';
	}
	m_hRootKey = (HKEY)hRootKey;
	m_hSoftwareKey = NULL;
	m_hCompanyKey = NULL;
	m_hAppKey = NULL;
	m_hVersionKey = NULL;
	m_hSubKey = NULL;
	m_bInitialized = TRUE;
	if (!SetSubKey(sSubKey))
	{
		m_bInitialized = FALSE;
		return FALSE;
	}
	return TRUE;
}

void CRegMgr::Term()
{
	if (!m_bInitialized) return;
	m_bInitialized = FALSE;
	if (m_hSubKey) RegCloseKey(m_hSubKey);
	m_hSubKey = NULL;
}

BOOL CRegMgr::SetSubKey(const char* sSubKey)
{
	if (!m_bInitialized) return FALSE;

	if (sSubKey) { strncpy(m_sSubKey, sSubKey, sizeof(m_sSubKey) - 1); m_sSubKey[sizeof(m_sSubKey) - 1] = '\0'; }
	else m_sSubKey[0] = '\0';

	char szPath[sizeof(m_sSection) + 16];
	ModernKeyPath(szPath, sizeof(szPath), m_sRoot2[0] ? m_sRoot2 : NULL, m_sCompany, m_sApp, m_sVersion, m_sSubKey);
	strncpy(m_sSection, CjsSection(szPath), sizeof(m_sSection) - 1);
	m_sSection[sizeof(m_sSection) - 1] = '\0';

	if (m_hSubKey) RegCloseKey(m_hSubKey);
	m_hSubKey = CjsOpenRegKey(m_hRootKey, szPath);
	return TRUE;
}

BOOL CRegMgr::Set(const char* sKey, const char* sValue)
{
	if (!m_bInitialized || !sKey || !sValue) return FALSE;
	return CjsWriteString(m_sSection, sKey, sValue);
}

BOOL CRegMgr::Set(const char* sKey, void* pValue, int nLen)
{
	if (!m_bInitialized || !sKey || !pValue) return FALSE;
	return CjsWriteBinary(m_sSection, sKey, pValue, nLen);
}

BOOL CRegMgr::Set(const char* sKey, DWORD nValue)
{
	if (!m_bInitialized || !sKey) return FALSE;
	return CjsWriteNumber(m_sSection, sKey, nValue);
}

// As retail: the value and its size (with its terminating zero); else the
// default and its length, or NULL and 0.
char* CRegMgr::Get(const char* sKey, char* sBuf, UINT32& nBufSize, const char* sDef)
{
	if (m_bInitialized && sKey && sBuf && nBufSize > 0)
	{
		DWORD dwSize = nBufSize;
		int nFile = CjsFileString(m_sSection, sKey, sBuf, &dwSize);
		if (nFile > 0 || (nFile < 0 && CjsRegString(m_hSubKey, sKey, sBuf, &dwSize)))
		{
			nBufSize = dwSize;
			return sBuf;
		}
	}
	if (sDef != NULL && sBuf)
	{
		strcpy(sBuf, sDef);
		nBufSize = strlen(sBuf);
		return sBuf;
	}
	nBufSize = 0;
	return NULL;
}

void* CRegMgr::Get(const char* sKey, void* pBuf, UINT32& nBufSize, void* pDef, UINT32 nDefSize)
{
	if (m_bInitialized && sKey && pBuf && nBufSize > 0)
	{
		DWORD dwSize = nBufSize;
		int nFile = CjsFileBinary(m_sSection, sKey, pBuf, &dwSize);
		if (nFile > 0 || (nFile < 0 && CjsRegBinary(m_hSubKey, sKey, pBuf, &dwSize)))
		{
			nBufSize = dwSize;
			return pBuf;
		}
	}
	if (pDef != NULL && nDefSize > 0 && pBuf)
	{
		memcpy(pBuf, pDef, nDefSize);
		nBufSize = nDefSize;
		return pBuf;
	}
	nBufSize = 0;
	return NULL;
}

DWORD CRegMgr::Get(const char* sKey, DWORD nDef)
{
	if (!m_bInitialized || !sKey) return nDef;
	DWORD nVal;
	int nFile = CjsFileNumber(m_sSection, sKey, &nVal);
	if (nFile > 0) return nVal;
	if (nFile < 0 && CjsRegNumber(m_hSubKey, sKey, &nVal)) return nVal;
	return nDef;
}

// Removes the value from the file. A value in the registry stays, and the
// next read finds it there.
BOOL CRegMgr::Delete(const char* sKey)
{
	if (!m_bInitialized || !sKey) return FALSE;
	return CjsDeleteValue(m_sSection, sKey);
}

// The file's section of the version key (retail deleted the application's
// key, which only works when it has no subkeys); the registry stays.
BOOL CRegMgr::DeleteApp()
{
	if (!m_bInitialized) return FALSE;
	char szPath[sizeof(m_sSection) + 16];
	ModernKeyPath(szPath, sizeof(szPath), m_sRoot2[0] ? m_sRoot2 : NULL, m_sCompany, m_sApp, m_sVersion, NULL);
	return CjsDeleteSection(CjsSection(szPath));
}

BOOL CRegMgr::DeleteSubKey()
{
	if (!m_bInitialized) return FALSE;
	return CjsDeleteSection(m_sSection);
}

BOOL CRegMgr::DeleteUnderSubKey(const char* sSubKey)
{
	if (!m_bInitialized || !sSubKey) return FALSE;
	char szSection[sizeof(m_sSection) + 256];
	_snprintf(szSection, sizeof(szSection) - 1, "%s\\%s", m_sSection, sSubKey);
	szSection[sizeof(szSection) - 1] = '\0';
	return CjsDeleteSection(szSection);
}
