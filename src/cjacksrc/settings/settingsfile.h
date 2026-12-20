/*
 * settingsfile.h -- the modern build's settings file (MODERN.md APPS-9).
 *
 * The launcher, the game DLLs, the dedicated server and GameSpy.dll keep
 * their values in a registry key. Under Wine and Proton the registry
 * belongs to a prefix, and a new prefix loses it. The modern build keeps
 * them in settings.ini beside the running program (the game directory),
 * as nolfsrc's launcher.ini (its M-P1-28) and avp2src's (its M-35):
 *
 *   - one section for each registry key, the key without "SOFTWARE\"
 *     (for example [Monolith Productions\Contract Jack\1.0]);
 *   - strings in quotes, numbers in decimal, binary values as "hex:" and
 *     their bytes.
 *
 * Read: the file first. When the file does not have the value, the
 * registry key the caller names, if there is one, read only. Else the
 * caller's default. Write: the file only. Nothing here makes, writes or
 * deletes a registry key or value.
 *
 * Plain C, so that nonport.c (GameSpy) can use it too. Each function is
 * static: every file that includes this has its own copy.
 *
 * Modern build only (CJACKSRC_MODERN).
 */
#ifndef CJACKSRC_SETTINGSFILE_H
#define CJACKSRC_SETTINGSFILE_H

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CJS_SETTINGS_NAME	"settings.ini"
#define CJS_MISSING			"\x01"	/* GetPrivateProfileString's default: no such value */
#define CJS_HEX				"hex:"
#define CJS_HEX_LEN			4
#define CJS_VALUE_MAX		4096

/* settings.ini beside the running program */
static const char* CjsSettingsFile(void)
{
	static char s_szFile[MAX_PATH] = "";
	if (!s_szFile[0])
	{
		char szDir[MAX_PATH];
		DWORD n = GetModuleFileNameA(NULL, szDir, sizeof(szDir));
		char* pSlash = (n && n < sizeof(szDir)) ? strrchr(szDir, '\\') : NULL;
		if (pSlash && (size_t)(pSlash - szDir) + 1 + sizeof(CJS_SETTINGS_NAME) <= sizeof(s_szFile))
		{
			pSlash[1] = '\0';
			strcpy(s_szFile, szDir);
			strcat(s_szFile, CJS_SETTINGS_NAME);
		}
		else
		{
			strcpy(s_szFile, CJS_SETTINGS_NAME);
		}
	}
	return s_szFile;
}

/* The section of a registry key path: the path without "SOFTWARE\". */
static const char* CjsSection(const char* pKey)
{
	if (pKey && _strnicmp(pKey, "SOFTWARE\\", 9) == 0)
		return pKey + 9;
	return pKey ? pKey : "";
}

/* TRUE when the file has a section of this name. */
static BOOL CjsHasSection(const char* pSection)
{
	char szKeys[16];
	return GetPrivateProfileStringA(pSection, NULL, "", szKeys, sizeof(szKeys), CjsSettingsFile()) > 0;
}

/* A value as the file holds it; FALSE when there is none. */
static BOOL CjsReadRaw(const char* pSection, const char* pName, char* pBuf, DWORD nBufLen)
{
	GetPrivateProfileStringA(pSection, pName, CJS_MISSING, pBuf, nBufLen, CjsSettingsFile());
	return strcmp(pBuf, CJS_MISSING) != 0;
}

static BOOL CjsWriteString(const char* pSection, const char* pName, const char* pValue)
{
	/* in quotes, so that spaces at the start and at the end stay */
	char szQuoted[CJS_VALUE_MAX + 3];
	size_t nLen = strlen(pValue);
	if (nLen > CJS_VALUE_MAX)
		return FALSE;
	szQuoted[0] = '"';
	memcpy(szQuoted + 1, pValue, nLen);
	szQuoted[nLen + 1] = '"';
	szQuoted[nLen + 2] = '\0';
	return WritePrivateProfileStringA(pSection, pName, szQuoted, CjsSettingsFile());
}

static BOOL CjsWriteNumber(const char* pSection, const char* pName, DWORD nValue)
{
	char szNum[16];
	sprintf(szNum, "%lu", (unsigned long)nValue);
	return WritePrivateProfileStringA(pSection, pName, szNum, CjsSettingsFile());
}

static BOOL CjsWriteBinary(const char* pSection, const char* pName, const void* pValue, int nLen)
{
	char szHex[CJS_HEX_LEN + 2 * (CJS_VALUE_MAX / 2) + 1];
	int i;
	if (nLen < 0 || nLen > CJS_VALUE_MAX / 2)
		return FALSE;
	strcpy(szHex, CJS_HEX);
	for (i = 0; i < nLen; i++)
		sprintf(szHex + CJS_HEX_LEN + 2 * i, "%02x", ((const unsigned char*)pValue)[i]);
	return WritePrivateProfileStringA(pSection, pName, szHex, CjsSettingsFile());
}

static BOOL CjsDeleteValue(const char* pSection, const char* pName)
{
	return WritePrivateProfileStringA(pSection, pName, NULL, CjsSettingsFile());
}

static BOOL CjsDeleteSection(const char* pSection)
{
	return WritePrivateProfileStringA(pSection, NULL, NULL, CjsSettingsFile());
}

/*
 * The three kinds of value, from the file. Each answers 1 (the value, of
 * this kind), 0 (the file has the name, but not a value of this kind or
 * size: as a registry value of another type) or -1 (the file does not have
 * the name). The sizes are as RegQueryValueEx gives them (a string's with
 * its terminating zero).
 */
static int CjsFileString(const char* pSection, const char* pName, char* pValue, DWORD* pdwSize)
{
	char szValue[CJS_VALUE_MAX];
	DWORD nNeed;
	if (!CjsReadRaw(pSection, pName, szValue, sizeof(szValue))) return -1;
	if (strncmp(szValue, CJS_HEX, CJS_HEX_LEN) == 0) return 0;
	nNeed = (DWORD)strlen(szValue) + 1;
	if (nNeed > *pdwSize) return 0;	/* (the registry: ERROR_MORE_DATA) */
	strcpy(pValue, szValue);
	*pdwSize = nNeed;
	return 1;
}

static int CjsFileBinary(const char* pSection, const char* pName, void* pValue, DWORD* pdwSize)
{
	char szValue[CJS_VALUE_MAX];
	DWORD nLen, i;
	if (!CjsReadRaw(pSection, pName, szValue, sizeof(szValue))) return -1;
	if (strncmp(szValue, CJS_HEX, CJS_HEX_LEN) != 0) return 0;
	nLen = (DWORD)(strlen(szValue) - CJS_HEX_LEN) / 2;
	if (nLen > *pdwSize) return 0;
	for (i = 0; i < nLen; i++)
	{
		char szByte[3];
		szByte[0] = szValue[CJS_HEX_LEN + 2 * i];
		szByte[1] = szValue[CJS_HEX_LEN + 2 * i + 1];
		szByte[2] = '\0';
		((unsigned char*)pValue)[i] = (unsigned char)strtoul(szByte, NULL, 16);
	}
	*pdwSize = nLen;
	return 1;
}

static int CjsFileNumber(const char* pSection, const char* pName, DWORD* pdwValue)
{
	char szValue[64];
	char* pEnd = NULL;
	DWORD nValue;
	if (!CjsReadRaw(pSection, pName, szValue, sizeof(szValue))) return -1;
	if (!szValue[0] || szValue[0] == '"' || strncmp(szValue, CJS_HEX, CJS_HEX_LEN) == 0) return 0;
	nValue = strtoul(szValue, &pEnd, 10);
	if (!pEnd || *pEnd) return 0;
	*pdwValue = nValue;
	return 1;
}

/* The registry key, opened to read only (NULL: none). */
static HKEY CjsOpenRegKey(HKEY hRootKey, const char* pKey)
{
	HKEY hKey = NULL;
	if (!hRootKey || !pKey || RegOpenKeyExA(hRootKey, pKey, 0, KEY_READ, &hKey) != ERROR_SUCCESS)
		return NULL;
	return hKey;
}

static BOOL CjsRegString(HKEY hKey, const char* pName, char* pValue, DWORD* pdwSize)
{
	DWORD dwType;
	if (!hKey || !*pdwSize) return FALSE;
	return RegQueryValueExA(hKey, pName, 0, &dwType, (unsigned char*)pValue, pdwSize) == ERROR_SUCCESS && dwType == REG_SZ;
}

static BOOL CjsRegBinary(HKEY hKey, const char* pName, void* pValue, DWORD* pdwSize)
{
	DWORD dwType;
	if (!hKey || !*pdwSize) return FALSE;
	return RegQueryValueExA(hKey, pName, 0, &dwType, (unsigned char*)pValue, pdwSize) == ERROR_SUCCESS && dwType == REG_BINARY;
}

static BOOL CjsRegNumber(HKEY hKey, const char* pName, DWORD* pdwValue)
{
	DWORD dwType, dwVal, dwSize = sizeof(dwVal);
	if (!hKey) return FALSE;
	if (RegQueryValueExA(hKey, pName, 0, &dwType, (unsigned char*)&dwVal, &dwSize) != ERROR_SUCCESS || dwType != REG_DWORD)
		return FALSE;
	*pdwValue = dwVal;
	return TRUE;
}

#endif /* CJACKSRC_SETTINGSFILE_H */
