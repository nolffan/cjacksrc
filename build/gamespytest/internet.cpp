// build/gamespytest.sh internet: a public server published from the modern
// GameSpy.dll, then found by a browser (a copy of the DLL) in the list of the
// master server that CJACKSRC_MASTERDOMAIN names (build/gamespy.py master).
#include <windows.h>
#include <stdio.h>
#define GAMESPY_EXPORTS
#include "IGameSpy.h"

typedef IGameSpyServer* (*CreateServerFn)(IGameSpyServer::StartupInfo const&);
typedef void (*DeleteServerFn)(IGameSpyServer*);
typedef IGameSpyBrowser* (*CreateBrowserFn)(IGameSpyBrowser::StartupInfo const&);
typedef void (*DeleteBrowserFn)(IGameSpyBrowser*);

static int g_nFull = 0;
static unsigned short g_nPort = 0;
static void ServerInfo(IGameSpyBrowser& b, IGameSpyBrowser::HGAMESERVER h, void* p)
{
	char name[64] = "", map[64] = "", player[64] = "", ip[16] = "", pub[16] = "";
	unsigned short port = 0, pubport = 0;
	bool usepub = false, direct = false;
	if(!b.GetServerProperty(h, "hostname", name, sizeof(name))) return;
	b.GetServerProperty(h, "mapname", map, sizeof(map));
	b.GetServerProperty(h, "player_0", player, sizeof(player));
	b.GetServerConnectInfo(h, ip, &port, pub, &pubport, &usepub, &direct);
	printf("found: '%s' map '%s' players %d first '%s' at %s:%d public %d direct %d\n",
		name, map, b.GetNumPlayers(h), player, pub, pubport, usepub, direct);
	g_nFull++; g_nPort = pubport;
}

int main(int argc, char** argv)
{
	HMODULE hs = LoadLibraryA(argv[1]);
	CopyFileA(argv[1], "gsb.dll", FALSE);
	HMODULE hb = LoadLibraryA("gsb.dll");
	if(!hs || !hb) { printf("load failed\n"); return 1; }
	CreateServerFn pCreate = (CreateServerFn)GetProcAddress(hs, "?Create@IGameSpyServer@@SAPAV1@ABUStartupInfo@1@@Z");
	DeleteServerFn pDelete = (DeleteServerFn)GetProcAddress(hs, "?Delete@IGameSpyServer@@SAXPAV1@@Z");
	CreateBrowserFn pCreateB = (CreateBrowserFn)GetProcAddress(hb, "?Create@IGameSpyBrowser@@SAPAV1@ABUStartupInfo@1@@Z");
	DeleteBrowserFn pDeleteB = (DeleteBrowserFn)GetProcAddress(hb, "?Delete@IGameSpyBrowser@@SAXPAV1@@Z");

	IGameSpyServer::StartupInfo si;
	si.m_nGameType = 1; si.m_sVersion = "1.1"; si.m_nPort = 27888; si.m_bPublic = true; si.m_sIP = "";
	IGameSpyServer* s = pCreate(si);
	s->RegisterKey("hostname"); s->RegisterKey("mapname"); s->RegisterKey("player_");
	s->SetServerProperty("hostname", "Internet \\ Test");
	s->SetServerProperty("mapname", "DM_Khios");
	s->SetServerProperty("player_0", "Jack"); s->SetServerProperty("player_1", "Cate");
	s->SetNumPlayers(2);
	printf("publish %d status %d\n", s->Publish(), s->GetPublishStatus());
	Sleep(3000);	// the heartbeat, the challenge, the status

	IGameSpyBrowser::StartupInfo bi; bi.m_nGameType = 1;
	IGameSpyBrowser* b = pCreateB(bi);
	b->RegisterKey("hostname"); b->RegisterKey("mapname"); b->RegisterKey("player_");
	// the keys the list has, as the game's join screen asks for them
	b->AddSummaryKey("hostname"); b->AddSummaryKey("mapname"); b->AddSummaryKey("numplayers");
	for(int nTry = 0; nTry < 2; nTry++)
	{
		g_nFull = 0;
		printf("request %d\n", b->RequestServerList(true, 27888, NULL, ServerInfo, NULL));
		for(int i = 0; i < 2000 && b->GetBrowserStatus() == IGameSpyBrowser::eBrowserStatus_Processing; i++) Sleep(10);
		printf("browser status %d (complete %d) found %d\n", b->GetBrowserStatus(), IGameSpyBrowser::eBrowserStatus_Complete, g_nFull);
	}
	// ...and one server's details, which have its players
	if(g_nPort)
	{
		g_nFull = 0;
		printf("details %d\n", b->RequestServerDetails("127.0.0.1", g_nPort, true, ServerInfo, NULL));
		for(int j = 0; j < 300 && !g_nFull; j++) Sleep(10);
	}
	pDeleteB(b);
	printf("unpublish %d\n", s->Unpublish());
	pDelete(s);
	return 0;
}
