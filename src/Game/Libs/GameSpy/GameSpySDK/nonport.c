/******
nonport.c
GameSpy Common Code

Copyright 1999-2003 GameSpy Industries, Inc

******/
/*
 * cjacksrc: the SDK's platform functions as they were in 2003, Win32 only,
 * in the order the retail GameSpy.dll has them (0x1000dfe0..0x1000e5b5).
 * Written for this project from the 2007 snapshot's common/gsPlatformUtil.c
 * and gsPlatformSocket.c, which kept these functions nearly unchanged.
 */

#include "nonport.h"

#pragma comment(lib, "wsock32.lib")

#define REGKEY "Software\\GameSpy\\GameSpy 3D\\Registration"
#ifdef CJACKSRC_MODERN
#include "settings/settingsfile.h"	// MODERN.md APPS-9
#endif

gsi_time current_time()  //returns current time in msec
{
	return (GetTickCount());
}

void msleep(gsi_time msec)
{
	Sleep(msec);
}

void SocketStartUp()
{
	WSADATA data;
	WSAStartup(MAKEWORD(1,1), &data);
}

void SocketShutDown()
{
	WSACleanup();
}

char * goastrdup(const char *src)
{
	char *res;
	if(src == NULL)      //PANTS|02.11.00|check for NULL before strlen
		return NULL;
	res = (char *)gsimalloc(strlen(src) + 1);
	if(res != NULL)      //PANTS|02.02.00|check for NULL before strcpy
		strcpy(res, src);
	return res;
}

int SetSockBlocking(SOCKET sock, int isblocking)
{
	int rcode;
	unsigned long argp;

	if(isblocking)
		argp = 0;
	else
		argp = 1;
	rcode = ioctlsocket(sock, FIONBIO, &argp);

	if(rcode == 0)
		return 1;
	return 0;
}

int DisableNagle(SOCKET sock)
{
	int rcode;
	int noDelay = 1;

	rcode = setsockopt(sock, IPPROTO_TCP, TCP_NODELAY, (const char *)&noDelay, sizeof(int));

	return gsiSocketIsNotError(rcode);
}

int SetReceiveBufferSize(SOCKET sock, int size)
{
	int rcode;
	rcode = setsockopt(sock, SOL_SOCKET, SO_RCVBUF, (const char *)&size, sizeof(int));
	return gsiSocketIsNotError(rcode);
}

int SetSendBufferSize(SOCKET sock, int size)
{
	int rcode;
	rcode = setsockopt(sock, SOL_SOCKET, SO_SNDBUF, (const char *)&size, sizeof(int));
	return gsiSocketIsNotError(rcode);
}

int GetReceiveBufferSize(SOCKET sock)
{
	int rcode;
	int size;
	int len;

	len = sizeof(size);

	rcode = getsockopt(sock, SOL_SOCKET, SO_RCVBUF, (char *)&size, &len);

	if(gsiSocketIsError(rcode))
		return rcode;

	return size;
}

int GetSendBufferSize(SOCKET sock)
{
	int rcode;
	int size;
	int len;

	len = sizeof(size);

	rcode = getsockopt(sock, SOL_SOCKET, SO_SNDBUF, (char *)&size, &len);

	if(gsiSocketIsError(rcode))
		return rcode;

	return size;
}

int CanReceiveOnSocket(SOCKET sock)
{
	fd_set fd;
	struct timeval timeout;
	int rcode;

	FD_ZERO(&fd);
	FD_SET(sock, &fd);

	timeout.tv_sec = 0;
	timeout.tv_usec = 0;

	rcode = select(FD_SETSIZE, &fd, NULL, NULL, &timeout);
	if(gsiSocketIsError(rcode) || (rcode == 0))
		return 0;

	return 1;
}

int CanSendOnSocket(SOCKET sock)
{
	fd_set fd;
	struct timeval timeout;
	int rcode;

	FD_ZERO(&fd);
	FD_SET(sock, &fd);

	timeout.tv_sec = 0;
	timeout.tv_usec = 0;

	rcode = select(FD_SETSIZE, NULL, &fd, NULL, &timeout);
	if(gsiSocketIsError(rcode) || (rcode == 0))
		return 0;

	return 1;
}

HOSTENT * getlocalhost(void)
{
	char hostname[256] = "";

	// get the local host's name
	gethostname(hostname, sizeof(hostname));

	// return the host for that name
	return gethostbyname(hostname);
}

int IsPrivateIP(IN_ADDR * addr)
{
	int b1;
	int b2;
	unsigned int ip;

	// get the first 2 bytes
	ip = ntohl(addr->s_addr);
	b1 = (int)(ip >> 24);
	b2 = (int)((ip >> 16) & 0xFF);

	// 10.X.X.X
	if(b1 == 10)
		return 1;

	// 172.16-31.X.X
	if((b1 == 172) && ((b2 >= 16) && (b2 <= 31)))
		return 1;

	// 192.168.X.X
	if((b1 == 192) && (b2 == 168))
		return 1;

	return 0;
}

/* Unique ID: a random key, kept in the registry */

static long randSeed = 1;

static long nextlongrand(long seed)
{
	unsigned long lo, hi;

	lo = 16807 * (long)(seed & 0xFFFF);
	hi = 16807 * (long)((unsigned long)seed >> 16);
	lo += (hi & 0x7FFF) << 16;
	if (lo > 2147483647)
	{
		lo &= 2147483647;
		++lo;
	}
	lo += hi >> 15;
	if (lo > 2147483647)
	{
		lo &= 2147483647;
		++lo;
	}
	return (long)lo;
}

static long longrand(void)
{
	randSeed = nextlongrand(randSeed);
	return randSeed;
}

static void Util_RandSeed(unsigned long seed)
{
	randSeed = (seed == 0) ? 1 : (long)(seed & 2147483647);
}

static int Util_RandInt(int low, int high)
{
	int range = high-low;
	int num;

	num = longrand() % range;

	return(num + low);
}

static void GenerateID(char *keyval)
{
	int i;
	const char crypttab[63] = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
	LARGE_INTEGER l1;
	UINT seed;

	if (QueryPerformanceCounter(&l1))
		seed = (l1.LowPart ^ l1.HighPart);
	else
		seed = 0;

	Util_RandSeed(time(NULL) ^ clock() ^ GetTickCount() ^ seed);
	for (i = 0; i < 19; i++)
		if (i == 4 || i == 9 || i == 14)
			keyval[i] = '-';
		else
			keyval[i] = crypttab[Util_RandInt(0, 62)];
	keyval[19] = 0;
}

const char * GOAGetUniqueID(void)
{
	static char keyval[MAX_PATH] = "";
	unsigned int ret;
	int docreate;
	HKEY thekey;
	DWORD thetype = REG_SZ;
	DWORD len = MAX_PATH;
	DWORD disp;

#ifdef CJACKSRC_MODERN
	// MODERN.md APPS-9: the ID in settings.ini beside the program; the
	// registry's (HKEY_CURRENT_USER\Software\GameSpy\GameSpy 3D\
	// Registration) is read, never written. RETAIL: made and written in
	// the registry at every game start without one.
	(void)ret; (void)docreate; (void)thetype; (void)disp;
	if (CjsFileString(CjsSection(REGKEY), "Crypt", keyval, &len) <= 0 || strlen(keyval) != 19)
	{
		len = MAX_PATH;
		thekey = CjsOpenRegKey(HKEY_CURRENT_USER, REGKEY);
		if (!CjsRegString(thekey, "Crypt", keyval, &len) || strlen(keyval) != 19)
			GenerateID(keyval);
		if (thekey)
			RegCloseKey(thekey);
		CjsWriteString(CjsSection(REGKEY), "Crypt", keyval);
	}
#else
	if (RegOpenKeyExA(HKEY_CURRENT_USER, REGKEY, 0, KEY_ALL_ACCESS, &thekey) != ERROR_SUCCESS)
		docreate = 1;
	else
		docreate = 0;
	ret = RegQueryValueExA(thekey, "Crypt", 0, &thetype, (LPBYTE)keyval, &len);

	if (ret != ERROR_SUCCESS || strlen(keyval) != 19) //need to generate a new key
	{
		GenerateID(keyval);
		if (docreate)
		{
			ret = RegCreateKeyExA(HKEY_CURRENT_USER, REGKEY, 0, NULL, 0, KEY_ALL_ACCESS, NULL, &thekey, &disp);
		}
		RegSetValueExA(thekey, "Crypt", 0, REG_SZ, (const LPBYTE)keyval, strlen(keyval)+1);
	}
	RegCloseKey(thekey);
#endif

	// Strip out the -'s.
	memmove(keyval + 4, keyval + 5, 4);
	memmove(keyval + 8, keyval + 10, 4);
	memmove(keyval + 12, keyval + 15, 4);
	keyval[16] = '\0';

	return keyval;
}

#ifdef CJACKSRC_MODERN
// MODERN (GS-2, GS-3): the domain of the master server and the server
// list (nonport.h).

static char s_szDomainName[128];

// The value after "+MasterDomain" (or "-MasterDomain") in the command line.
static int gsiDomainFromCommandLine(char *out, int len)
{
	const char *p = GetCommandLineA();
	char token[128];
	int bNext = 0;

	while (p && *p)
	{
		int n = 0;
		while (*p == ' ' || *p == '\t')
			p++;
		if (!*p)
			break;
		if (*p == '"')
		{
			p++;
			while (*p && *p != '"')
			{
				if (n < (int)sizeof(token) - 1)
					token[n++] = *p;
				p++;
			}
			if (*p == '"')
				p++;
		}
		else
		{
			while (*p && *p != ' ' && *p != '\t')
			{
				if (n < (int)sizeof(token) - 1)
					token[n++] = *p;
				p++;
			}
		}
		token[n] = '\0';
		if (bNext)
		{
			strncpy(out, token, (size_t)len - 1);
			out[len - 1] = '\0';
			return 1;
		}
		if ((token[0] == '+' || token[0] == '-') && _stricmp(token + 1, "MasterDomain") == 0)
			bNext = 1;
	}
	return 0;
}

// One word of a line of autoexec.cfg: quoted or not.
static const char * gsiConfigWord(const char *p, char *out, int len)
{
	int n = 0;
	while (*p == ' ' || *p == '\t')
		p++;
	if (*p == '"')
	{
		p++;
		while (*p && *p != '"' && *p != '\r' && *p != '\n')
		{
			if (n < len - 1)
				out[n++] = *p;
			p++;
		}
		if (*p == '"')
			p++;
	}
	else
	{
		while (*p && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n')
		{
			if (n < len - 1)
				out[n++] = *p;
			p++;
		}
	}
	out[n] = '\0';
	return p;
}

// The engine keeps the console variables in autoexec.cfg, in the current
// directory (the game directory), one a line: "MasterDomain" "<value>".
static int gsiDomainFromConfig(char *out, int len)
{
	char line[512];
	char name[64];
	int bFound = 0;
	FILE *fp = fopen("autoexec.cfg", "r");
	if (!fp)
		return 0;
	while (fgets(line, sizeof(line), fp))
	{
		const char *p = gsiConfigWord(line, name, sizeof(name));
		if (_stricmp(name, "MasterDomain") != 0)
			continue;
		gsiConfigWord(p, out, len);
		bFound = 1;
	}
	fclose(fp);
	return bFound;
}

const char * gsiGetDomainName(void)
{
	char szValue[128];
	DWORD nLen;

	szValue[0] = '\0';
	nLen = GetEnvironmentVariableA("CJACKSRC_MASTERDOMAIN", szValue, sizeof(szValue));
	if (nLen == 0 || nLen >= sizeof(szValue))
	{
		szValue[0] = '\0';
		if (!gsiDomainFromCommandLine(szValue, sizeof(szValue)))
			gsiDomainFromConfig(szValue, sizeof(szValue));
	}

	// A host name has no spaces and no slashes; anything else is the default.
	if (!szValue[0] || strpbrk(szValue, " \t/\\:"))
		strcpy(szValue, GSI_DOMAIN_NAME);

	strcpy(s_szDomainName, szValue);
	return s_szDomainName;
}

void gsiMakeHostName(char *hostname, int len, const char *service)
{
	const char *pszDomain = gsiGetDomainName();
	if (inet_addr(pszDomain) != INADDR_NONE)
		_snprintf(hostname, (size_t)len, "%s", pszDomain);
	else
		_snprintf(hostname, (size_t)len, "%s.%s", service, pszDomain);
	hostname[len - 1] = '\0';
}

// The challenge response of every GameSpy protocol: a keystream from the
// game's secret key, moved on by each challenge character, XORed into the
// challenge; then base64 without padding (qr2.c gs_encrypt, gs_encode).
void gsiClassicValidate(const char *challenge, const char *key, char *out)
{
	static const char digits[] =
		"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
	unsigned char state[256];
	unsigned char mixed[66];
	unsigned char a = 0, b = 0, t;
	int keylen = (int)strlen(key);
	int i, n;

	for (i = 0; i < 256; i++)
		state[i] = (unsigned char)i;
	for (i = 0; keylen > 0 && i < 256; i++)
	{
		b = (unsigned char)(b + state[i] + (unsigned char)key[i % keylen]);
		t = state[i];
		state[i] = state[b];
		state[b] = t;
	}

	b = 0;
	for (n = 0; challenge[n] && n < 64; n++)
	{
		a = (unsigned char)(a + (unsigned char)challenge[n] + 1);
		b = (unsigned char)(b + state[a]);
		t = state[a];
		state[a] = state[b];
		state[b] = t;
		mixed[n] = (unsigned char)((unsigned char)challenge[n] ^ state[(unsigned char)(state[a] + state[b])]);
	}
	while (n % 3)
		mixed[n++] = 0;

	for (i = 0; i < n; i += 3)
	{
		*out++ = digits[mixed[i] >> 2];
		*out++ = digits[((mixed[i] & 3) << 4) | (mixed[i + 1] >> 4)];
		*out++ = digits[((mixed[i + 1] & 15) << 2) | (mixed[i + 2] >> 6)];
		*out++ = digits[mixed[i + 2] & 63];
	}
	*out = '\0';
}
#endif
