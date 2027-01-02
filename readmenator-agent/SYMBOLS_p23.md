# Symbols (page 23 of 36)
Previous: [SYMBOLS_p22.md](SYMBOLS_p22.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `M_ReadThis` | function | `progs/doomgeneric/m_menu.c:1069` | `void M_ReadThis(int choice)` |
| `M_ReadThis2` | function | `progs/doomgeneric/m_menu.c:1075` | `void M_ReadThis2(int choice)` |
| `M_Responder` | function | `progs/doomgeneric/m_menu.c:1416` | `boolean M_Responder (event_t* ev)` |
| `M_SaveGame` | function | `progs/doomgeneric/m_menu.c:650` | `void M_SaveGame (int choice)` |
| `M_SaveSelect` | function | `progs/doomgeneric/m_menu.c:635` | `void M_SaveSelect(int choice)` |
| `M_SelectEndMessage` | function | `progs/doomgeneric/m_menu.c:1147` | `static char *M_SelectEndMessage(void)` |
| `M_SetupNextMenu` | function | `progs/doomgeneric/m_menu.c:2054` | `void M_SetupNextMenu(menu_t *menudef)` |
| `M_SfxVol` | function | `progs/doomgeneric/m_menu.c:850` | `void M_SfxVol(int choice)` |
| `M_SizeDisplay` | function | `progs/doomgeneric/m_menu.c:1213` | `void M_SizeDisplay(int choice)` |
| `M_Sound` | function | `progs/doomgeneric/m_menu.c:845` | `void M_Sound(int choice)` |
| `M_StartControlPanel` | function | `progs/doomgeneric/m_menu.c:1899` | `void M_StartControlPanel (void)` |
| `M_StartGame` | function | `progs/doomgeneric/m_menu.c:193` | `void M_StartGame(int choice);` |
| `M_StartMessage` | function | `progs/doomgeneric/m_menu.c:1289` | `void M_StartMessage ( char*		string,   void*		routine,   boolean	input )` |
| `M_StopMessage` | function | `progs/doomgeneric/m_menu.c:1304` | `void M_StopMessage(void)` |
| `M_StringHeight` | function | `progs/doomgeneric/m_menu.c:1338` | `int M_StringHeight(char* string)` |
| `M_StringWidth` | function | `progs/doomgeneric/m_menu.c:1315` | `int M_StringWidth(char* string)` |
| `M_Ticker` | function | `progs/doomgeneric/m_menu.c:2064` | `void M_Ticker (void)` |
| `M_VerifyNightmare` | function | `progs/doomgeneric/m_menu.c:935` | `void M_VerifyNightmare(int key)` |
| `M_WriteText` | function | `progs/doomgeneric/m_menu.c:1357` | `void M_WriteText ( int		x,   int		y,   char*		string)` |
| `SKULLXOFF` | macro | `progs/doomgeneric/m_menu.c:120` | `#define SKULLXOFF` |
| `chat_on` | variable | `progs/doomgeneric/m_menu.c:65` | `extern boolean chat_on;` |
| `hu_font` | variable | `progs/doomgeneric/m_menu.c:62` | `extern patch_t* hu_font[HU_FONTSIZE];` |
| `menu_s` | struct | `progs/doomgeneric/m_menu.c:151` | `` |
| `menuitem_t` | struct | `progs/doomgeneric/m_menu.c:133` | `` |
| `message_dontfuckwithme` | variable | `progs/doomgeneric/m_menu.c:63` | `extern boolean message_dontfuckwithme;` |
| `numitems` | type_alias | `progs/doomgeneric/m_menu.c:148` | `typedef struct menu_s { short numitems;` |
| `sendpause` | variable | `progs/doomgeneric/m_menu.c:123` | `extern boolean sendpause;` |
| `M_Drawer` | function | `progs/doomgeneric/m_menu.h:44` | `void M_Drawer (void);` |
| `M_Init` | function | `progs/doomgeneric/m_menu.h:48` | `void M_Init (void);` |
| `M_StartControlPanel` | function | `progs/doomgeneric/m_menu.h:52` | `void M_StartControlPanel (void);` |
| `M_Ticker` | function | `progs/doomgeneric/m_menu.h:40` | `void M_Ticker (void);` |
| `__M_MENU__` | macro | `progs/doomgeneric/m_menu.h:21` | `#define __M_MENU__` |
| `detailLevel` | variable | `progs/doomgeneric/m_menu.h:56` | `extern int detailLevel;` |
| `screenblocks` | variable | `progs/doomgeneric/m_menu.h:57` | `extern int screenblocks;` |
| `M_ExtractFileBase` | function | `progs/doomgeneric/m_misc.c:197` | `void M_ExtractFileBase(char *path, char *dest)` |
| `M_FileExists` | function | `progs/doomgeneric/m_misc.c:66` | `boolean M_FileExists(char *filename)` |
| `M_FileLength` | function | `progs/doomgeneric/m_misc.c:89` | `long M_FileLength(FILE *handle)` |
| `M_ForceUppercase` | function | `progs/doomgeneric/m_misc.c:242` | `void M_ForceUppercase(char *text)` |
| `M_MakeDirectory` | function | `progs/doomgeneric/m_misc.c:55` | `void M_MakeDirectory(char *path)` |
| `M_OEMToUTF8` | function | `progs/doomgeneric/m_misc.c:519` | `char *M_OEMToUTF8(const char *oem)` |
| `M_ReadFile` | function | `progs/doomgeneric/m_misc.c:135` | `int M_ReadFile(char *name, byte **buffer)` |
| `M_StrCaseStr` | function | `progs/doomgeneric/m_misc.c:258` | `char *M_StrCaseStr(char *haystack, char *needle)` |
| `M_StrToInt` | function | `progs/doomgeneric/m_misc.c:189` | `boolean M_StrToInt(const char *str, int *result)` |
| `M_StringConcat` | function | `progs/doomgeneric/m_misc.c:393` | `boolean M_StringConcat(char *dest, const char *src, size_t dest_size)` |
| `M_StringCopy` | function | `progs/doomgeneric/m_misc.c:372` | `boolean M_StringCopy(char *dest, const char *src, size_t dest_size)` |
| `M_StringDuplicate` | function | `progs/doomgeneric/m_misc.c:291` | `char *M_StringDuplicate(const char *orig)` |
| `M_StringEndsWith` | function | `progs/doomgeneric/m_misc.c:416` | `boolean M_StringEndsWith(const char *s, const char *suffix)` |
| `M_StringJoin` | function | `progs/doomgeneric/m_misc.c:425` | `char *M_StringJoin(const char *s, ...)` |
| `M_StringReplace` | function | `progs/doomgeneric/m_misc.c:310` | `char *M_StringReplace(const char *haystack, const char *needle,                       const char ...` |
| `M_StringStartsWith` | function | `progs/doomgeneric/m_misc.c:408` | `boolean M_StringStartsWith(const char *s, const char *prefix)` |
| `M_TempFile` | function | `progs/doomgeneric/m_misc.c:166` | `char *M_TempFile(char *s)` |
| `M_WriteFile` | function | `progs/doomgeneric/m_misc.c:111` | `boolean M_WriteFile(char *name, void *source, int length)` |
| `M_snprintf` | function | `progs/doomgeneric/m_misc.c:507` | `int M_snprintf(char *buf, size_t buf_len, const char *s, ...)` |
| `M_vsnprintf` | function | `progs/doomgeneric/m_misc.c:481` | `int M_vsnprintf(char *buf, size_t buf_len, const char *s, va_list args)` |
| `WIN32_LEAN_AND_MEAN` | macro | `progs/doomgeneric/m_misc.c:28` | `#define WIN32_LEAN_AND_MEAN` |
| `vsnprintf` | macro | `progs/doomgeneric/m_misc.c:476` | `#define vsnprintf` |
| `M_ExtractFileBase` | function | `progs/doomgeneric/m_misc.h:35` | `void M_ExtractFileBase(char *path, char *dest);` |
| `M_FileLength` | function | `progs/doomgeneric/m_misc.h:33` | `long M_FileLength(FILE *handle);` |
| `M_ForceUppercase` | function | `progs/doomgeneric/m_misc.h:36` | `void M_ForceUppercase(char *text);` |
| `M_MakeDirectory` | function | `progs/doomgeneric/m_misc.h:30` | `void M_MakeDirectory(char *dir);` |
| `M_OEMToUTF8` | function | `progs/doomgeneric/m_misc.h:48` | `char *M_OEMToUTF8(const char *ansi);` |
| `M_ReadFile` | function | `progs/doomgeneric/m_misc.h:29` | `int M_ReadFile(char *name, byte **buffer);` |
| `M_StrCaseStr` | function | `progs/doomgeneric/m_misc.h:37` | `char *M_StrCaseStr(char *haystack, char *needle);` |
| `M_StringDuplicate` | function | `progs/doomgeneric/m_misc.h:38` | `char *M_StringDuplicate(const char *orig);` |
| `M_StringJoin` | function | `progs/doomgeneric/m_misc.h:43` | `char *M_StringJoin(const char *s, ...);` |
| `M_StringReplace` | function | `progs/doomgeneric/m_misc.h:41` | `char *M_StringReplace(const char *haystack, const char *needle, const char *replacement);` |
| `M_TempFile` | function | `progs/doomgeneric/m_misc.h:31` | `char *M_TempFile(char *s);` |
| `M_snprintf` | function | `progs/doomgeneric/m_misc.h:47` | `int M_snprintf(char *buf, size_t buf_len, const char *s, ...);` |
| `M_vsnprintf` | function | `progs/doomgeneric/m_misc.h:46` | `int M_vsnprintf(char *buf, size_t buf_len, const char *s, va_list args);` |
| `__M_MISC__` | macro | `progs/doomgeneric/m_misc.h:21` | `#define __M_MISC__` |
| `M_ClearRandom` | function | `progs/doomgeneric/m_random.c:62` | `void M_ClearRandom (void)` |
| `M_Random` | function | `progs/doomgeneric/m_random.c:56` | `int M_Random (void)` |
| `P_Random` | function | `progs/doomgeneric/m_random.c:50` | `int P_Random (void)` |
| `M_ClearRandom` | function | `progs/doomgeneric/m_random.h:36` | `void M_ClearRandom (void);` |
| `M_Random` | function | `progs/doomgeneric/m_random.h:30` | `int M_Random (void);` |
| `P_Random` | function | `progs/doomgeneric/m_random.h:33` | `int P_Random (void);` |
| `__M_RANDOM__` | macro | `progs/doomgeneric/m_random.h:21` | `#define __M_RANDOM__` |
| `_MEMFILE` | struct | `progs/doomgeneric/memio.c:32` | `` |
| `mem_fclose` | function | `progs/doomgeneric/memio.c:149` | `void mem_fclose(MEMFILE *stream)` |
| `mem_fopen_read` | function | `progs/doomgeneric/memio.c:42` | `MEMFILE *mem_fopen_read(void *buf, size_t buflen)` |
| `mem_fopen_write` | function | `progs/doomgeneric/memio.c:90` | `MEMFILE *mem_fopen_write(void)` |
| `mem_fread` | function | `progs/doomgeneric/memio.c:58` | `size_t mem_fread(void *buf, size_t size, size_t nmemb, MEMFILE *stream)` |
| `mem_fseek` | function | `progs/doomgeneric/memio.c:164` | `int mem_fseek(MEMFILE *stream, signed long position, mem_rel_t whence)` |
| `mem_ftell` | function | `progs/doomgeneric/memio.c:159` | `long mem_ftell(MEMFILE *stream)` |
| `mem_fwrite` | function | `progs/doomgeneric/memio.c:107` | `size_t mem_fwrite(const void *ptr, size_t size, size_t nmemb, MEMFILE *stream)` |
| `mem_get_buf` | function | `progs/doomgeneric/memio.c:143` | `void mem_get_buf(MEMFILE *stream, void **buf, size_t *buflen)` |
| `MEMFILE` | type_alias | `progs/doomgeneric/memio.h:18` | `typedef struct _MEMFILE MEMFILE;` |
| `MEMIO_H` | macro | `progs/doomgeneric/memio.h:17` | `#define MEMIO_H` |
| `mem_fclose` | function | `progs/doomgeneric/memio.h:33` | `void mem_fclose(MEMFILE *stream);` |
| `mem_fopen_read` | function | `progs/doomgeneric/memio.h:28` | `MEMFILE *mem_fopen_read(void *buf, size_t buflen);` |
| `mem_fopen_write` | function | `progs/doomgeneric/memio.h:30` | `MEMFILE *mem_fopen_write(void);` |
| `mem_fread` | function | `progs/doomgeneric/memio.h:29` | `size_t mem_fread(void *buf, size_t size, size_t nmemb, MEMFILE *stream);` |
| `mem_fseek` | function | `progs/doomgeneric/memio.h:35` | `int mem_fseek(MEMFILE *stream, signed long offset, mem_rel_t whence);` |
| `mem_ftell` | function | `progs/doomgeneric/memio.h:34` | `long mem_ftell(MEMFILE *stream);` |
| `mem_fwrite` | function | `progs/doomgeneric/memio.h:31` | `size_t mem_fwrite(const void *ptr, size_t size, size_t nmemb, MEMFILE *stream);` |
| `mem_get_buf` | function | `progs/doomgeneric/memio.h:32` | `void mem_get_buf(MEMFILE *stream, void **buf, size_t *buflen);` |
| `NET_BindVariables` | function | `progs/doomgeneric/net_client.h:35` | `void NET_BindVariables(void);` |
| `NET_CLIENT_H` | macro | `progs/doomgeneric/net_client.h:18` | `#define NET_CLIENT_H` |
| `NET_CL_Disconnect` | function | `progs/doomgeneric/net_client.h:26` | `void NET_CL_Disconnect(void);` |
| `NET_CL_Init` | function | `progs/doomgeneric/net_client.h:28` | `void NET_CL_Init(void);` |
| `NET_CL_LaunchGame` | function | `progs/doomgeneric/net_client.h:29` | `void NET_CL_LaunchGame(void);` |
| `NET_CL_Run` | function | `progs/doomgeneric/net_client.h:27` | `void NET_CL_Run(void);` |
| `NET_CL_SendTiccmd` | function | `progs/doomgeneric/net_client.h:31` | `void NET_CL_SendTiccmd(ticcmd_t *ticcmd, int maketic);` |
| `NET_CL_StartGame` | function | `progs/doomgeneric/net_client.h:30` | `void NET_CL_StartGame(net_gamesettings_t *settings);` |
| `NET_Init` | function | `progs/doomgeneric/net_client.h:33` | `void NET_Init(void);` |
| `drone` | variable | `progs/doomgeneric/net_client.h:50` | `extern boolean drone;` |
| `net_client_connected` | variable | `progs/doomgeneric/net_client.h:37` | `extern boolean net_client_connected;` |
| `net_client_received_wait_data` | variable | `progs/doomgeneric/net_client.h:38` | `extern boolean net_client_received_wait_data;` |
| `net_client_wait_data` | variable | `progs/doomgeneric/net_client.h:39` | `extern net_waitdata_t net_client_wait_data;` |
| `net_local_deh_sha1sum` | variable | `progs/doomgeneric/net_client.h:47` | `extern sha1_digest_t net_local_deh_sha1sum;` |
| `net_local_is_freedoom` | variable | `progs/doomgeneric/net_client.h:48` | `extern unsigned int net_local_is_freedoom;` |
| `net_local_wad_sha1sum` | variable | `progs/doomgeneric/net_client.h:46` | `extern sha1_digest_t net_local_wad_sha1sum;` |
| `net_player_name` | variable | `progs/doomgeneric/net_client.h:41` | `extern char *net_player_name;` |
| `net_server_deh_sha1sum` | variable | `progs/doomgeneric/net_client.h:44` | `extern sha1_digest_t net_server_deh_sha1sum;` |
| `net_server_is_freedoom` | variable | `progs/doomgeneric/net_client.h:45` | `extern unsigned int net_server_is_freedoom;` |
| `net_server_wad_sha1sum` | variable | `progs/doomgeneric/net_client.h:43` | `extern sha1_digest_t net_server_wad_sha1sum;` |
| `net_waiting_for_launch` | variable | `progs/doomgeneric/net_client.h:40` | `extern boolean net_waiting_for_launch;` |
| `NET_DEDICATED_H` | macro | `progs/doomgeneric/net_dedicated.h:19` | `#define NET_DEDICATED_H` |
| `NET_DedicatedServer` | function | `progs/doomgeneric/net_dedicated.h:21` | `void NET_DedicatedServer(void);` |
| `BACKUPTICS` | macro | `progs/doomgeneric/net_defs.h:45` | `#define BACKUPTICS` |
| `MAXNETNODES` | macro | `progs/doomgeneric/net_defs.h:31` | `#define MAXNETNODES` |
| `MAXPLAYERNAME` | macro | `progs/doomgeneric/net_defs.h:41` | `#define MAXPLAYERNAME` |
| `NET_DEFS_H` | macro | `progs/doomgeneric/net_defs.h:19` | `#define NET_DEFS_H` |
| `NET_MAGIC_NUMBER` | macro | `progs/doomgeneric/net_defs.h:103` | `#define NET_MAGIC_NUMBER` |
| `NET_MAXPLAYERS` | macro | `progs/doomgeneric/net_defs.h:37` | `#define NET_MAXPLAYERS` |
| `NET_RELIABLE_PACKET` | macro | `progs/doomgeneric/net_defs.h:107` | `#define NET_RELIABLE_PACKET` |
| `NET_TICDIFF_BUTTONS` | macro | `progs/doomgeneric/net_defs.h:196` | `#define NET_TICDIFF_BUTTONS` |
| `NET_TICDIFF_CHATCHAR` | macro | `progs/doomgeneric/net_defs.h:198` | `#define NET_TICDIFF_CHATCHAR` |
| `NET_TICDIFF_CONSISTANCY` | macro | `progs/doomgeneric/net_defs.h:197` | `#define NET_TICDIFF_CONSISTANCY` |
| `NET_TICDIFF_FORWARD` | macro | `progs/doomgeneric/net_defs.h:193` | `#define NET_TICDIFF_FORWARD` |
| `NET_TICDIFF_RAVEN` | macro | `progs/doomgeneric/net_defs.h:199` | `#define NET_TICDIFF_RAVEN` |
| `NET_TICDIFF_SIDE` | macro | `progs/doomgeneric/net_defs.h:194` | `#define NET_TICDIFF_SIDE` |
| `NET_TICDIFF_STRIFE` | macro | `progs/doomgeneric/net_defs.h:200` | `#define NET_TICDIFF_STRIFE` |
| `NET_TICDIFF_TURN` | macro | `progs/doomgeneric/net_defs.h:195` | `#define NET_TICDIFF_TURN` |
| `_net_addr_s` | struct | `progs/doomgeneric/net_defs.h:95` | `` |
| `_net_module_s` | struct | `progs/doomgeneric/net_defs.h:60` | `` |
| `_net_packet_s` | struct | `progs/doomgeneric/net_defs.h:52` | `` |
| `net_addr_t` | type_alias | `progs/doomgeneric/net_defs.h:49` | `typedef struct _net_addr_s net_addr_t;` |
| `net_connect_data_t` | struct | `progs/doomgeneric/net_defs.h:147` | `` |
| `net_context_t` | type_alias | `progs/doomgeneric/net_defs.h:50` | `typedef struct _net_context_s net_context_t;` |
| `net_full_ticcmd_t` | struct | `progs/doomgeneric/net_defs.h:210` | `` |
| `net_gamesettings_t` | struct | `progs/doomgeneric/net_defs.h:163` | `` |
| `net_module_t` | type_alias | `progs/doomgeneric/net_defs.h:46` | `typedef struct _net_module_s net_module_t;` |
| `net_packet_t` | type_alias | `progs/doomgeneric/net_defs.h:48` | `typedef struct _net_packet_s net_packet_t;` |
| `net_querydata_t` | struct | `progs/doomgeneric/net_defs.h:220` | `` |
| `net_ticdiff_t` | struct | `progs/doomgeneric/net_defs.h:202` | `` |
| `net_waitdata_t` | struct | `progs/doomgeneric/net_defs.h:233` | `` |
| `NET_GUI_H` | macro | `progs/doomgeneric/net_gui.h:22` | `#define NET_GUI_H` |
| `NET_WaitForLaunch` | function | `progs/doomgeneric/net_gui.h:26` | `extern void NET_WaitForLaunch(void);` |
| `NET_AddModule` | function | `progs/doomgeneric/net_io.h:26` | `void NET_AddModule(net_context_t *context, net_module_t *module);` |
| `NET_AddrToString` | function | `progs/doomgeneric/net_io.h:31` | `char *NET_AddrToString(net_addr_t *addr);` |
| `NET_FreeAddress` | function | `progs/doomgeneric/net_io.h:32` | `void NET_FreeAddress(net_addr_t *addr);` |
| `NET_IO_H` | macro | `progs/doomgeneric/net_io.h:19` | `#define NET_IO_H` |
| `NET_NewContext` | function | `progs/doomgeneric/net_io.h:25` | `net_context_t *NET_NewContext(void);` |
| `NET_ResolveAddress` | function | `progs/doomgeneric/net_io.h:33` | `net_addr_t *NET_ResolveAddress(net_context_t *context, char *address);` |
| `NET_SendBroadcast` | function | `progs/doomgeneric/net_io.h:28` | `void NET_SendBroadcast(net_context_t *context, net_packet_t *packet);` |
| `NET_SendPacket` | function | `progs/doomgeneric/net_io.h:27` | `void NET_SendPacket(net_addr_t *addr, net_packet_t *packet);` |
| `net_broadcast_addr` | variable | `progs/doomgeneric/net_io.h:23` | `extern net_addr_t net_broadcast_addr;` |
| `NET_LOOP_H` | macro | `progs/doomgeneric/net_loop.h:19` | `#define NET_LOOP_H` |
| `net_loop_client_module` | variable | `progs/doomgeneric/net_loop.h:23` | `extern net_module_t net_loop_client_module;` |
| `net_loop_server_module` | variable | `progs/doomgeneric/net_loop.h:24` | `extern net_module_t net_loop_server_module;` |
| `NET_FreePacket` | function | `progs/doomgeneric/net_packet.h:25` | `void NET_FreePacket(net_packet_t *packet);` |
| `NET_NewPacket` | function | `progs/doomgeneric/net_packet.h:23` | `net_packet_t *NET_NewPacket(int initial_size);` |
| `NET_PACKET_H` | macro | `progs/doomgeneric/net_packet.h:19` | `#define NET_PACKET_H` |
| `NET_PacketDup` | function | `progs/doomgeneric/net_packet.h:24` | `net_packet_t *NET_PacketDup(net_packet_t *packet);` |
| `NET_ReadString` | function | `progs/doomgeneric/net_packet.h:35` | `char *NET_ReadString(net_packet_t *packet);` |
| `NET_WriteInt16` | function | `progs/doomgeneric/net_packet.h:38` | `void NET_WriteInt16(net_packet_t *packet, unsigned int i);` |
| `NET_WriteInt32` | function | `progs/doomgeneric/net_packet.h:39` | `void NET_WriteInt32(net_packet_t *packet, unsigned int i);` |
| `NET_WriteInt8` | function | `progs/doomgeneric/net_packet.h:37` | `void NET_WriteInt8(net_packet_t *packet, unsigned int i);` |
| `NET_WriteString` | function | `progs/doomgeneric/net_packet.h:41` | `void NET_WriteString(net_packet_t *packet, char *string);` |
| `NET_FindLANServer` | function | `progs/doomgeneric/net_query.h:34` | `extern net_addr_t *NET_FindLANServer(void);` |
| `NET_LANQuery` | function | `progs/doomgeneric/net_query.h:31` | `extern void NET_LANQuery(void);` |
| `NET_MasterQuery` | function | `progs/doomgeneric/net_query.h:32` | `extern void NET_MasterQuery(void);` |
| `NET_QUERY_H` | macro | `progs/doomgeneric/net_query.h:19` | `#define NET_QUERY_H` |
| `NET_QueryAddress` | function | `progs/doomgeneric/net_query.h:33` | `extern void NET_QueryAddress(char *addr);` |
| `NET_Query_AddToMaster` | function | `progs/doomgeneric/net_query.h:39` | `extern void NET_Query_AddToMaster(net_addr_t *master_addr);` |
| `NET_Query_CheckAddedToMaster` | function | `progs/doomgeneric/net_query.h:40` | `extern boolean NET_Query_CheckAddedToMaster(boolean *result);` |
| `NET_Query_MasterResponse` | function | `progs/doomgeneric/net_query.h:41` | `extern void NET_Query_MasterResponse(net_packet_t *packet);` |
| `NET_Query_Poll` | function | `progs/doomgeneric/net_query.h:36` | `extern int NET_Query_Poll(net_query_callback_t callback, void *user_data);` |
| `NET_Query_ResolveMaster` | function | `progs/doomgeneric/net_query.h:38` | `extern net_addr_t *NET_Query_ResolveMaster(net_context_t *context);` |
| `NET_StartLANQuery` | function | `progs/doomgeneric/net_query.h:28` | `extern int NET_StartLANQuery(void);` |
| `NET_StartMasterQuery` | function | `progs/doomgeneric/net_query.h:29` | `extern int NET_StartMasterQuery(void);` |
| `NET_SDL_H` | macro | `progs/doomgeneric/net_sdl.h:19` | `#define NET_SDL_H` |
| `net_sdl_module` | variable | `progs/doomgeneric/net_sdl.h:23` | `extern net_module_t net_sdl_module;` |
| `NET_SERVER_H` | macro | `progs/doomgeneric/net_server.h:18` | `#define NET_SERVER_H` |
| `NET_SV_AddModule` | function | `progs/doomgeneric/net_server.h:35` | `void NET_SV_AddModule(net_module_t *module);` |
| `NET_SV_Init` | function | `progs/doomgeneric/net_server.h:22` | `void NET_SV_Init(void);` |
| `NET_SV_RegisterWithMaster` | function | `progs/doomgeneric/net_server.h:39` | `void NET_SV_RegisterWithMaster(void);` |
| `NET_SV_Run` | function | `progs/doomgeneric/net_server.h:26` | `void NET_SV_Run(void);` |
| `NET_SV_Shutdown` | function | `progs/doomgeneric/net_server.h:31` | `void NET_SV_Shutdown(void);` |
| `EV_CeilingCrushStop` | function | `progs/doomgeneric/p_ceilng.c:303` | `int	EV_CeilingCrushStop(line_t	*line)` |
| `EV_DoCeiling` | function | `progs/doomgeneric/p_ceilng.c:161` | `int EV_DoCeiling ( line_t*	line,   ceiling_e	type )` |
| `P_ActivateInStasisCeiling` | function | `progs/doomgeneric/p_ceilng.c:280` | `void P_ActivateInStasisCeiling(line_t* line)` |
| `P_AddActiveCeiling` | function | `progs/doomgeneric/p_ceilng.c:240` | `void P_AddActiveCeiling(ceiling_t* c)` |
| `P_RemoveActiveCeiling` | function | `progs/doomgeneric/p_ceilng.c:259` | `void P_RemoveActiveCeiling(ceiling_t* c)` |
| `T_MoveCeiling` | function | `progs/doomgeneric/p_ceilng.c:45` | `void T_MoveCeiling (ceiling_t* ceiling)` |
| `EV_DoDoor` | function | `progs/doomgeneric/p_doors.c:252` | `int EV_DoDoor ( line_t*	line,   vldoor_e	type )` |
| `EV_DoLockedDoor` | function | `progs/doomgeneric/p_doors.c:195` | `int EV_DoLockedDoor ( line_t*	line,   vldoor_e	type,   mobj_t*	thing )` |
| `EV_SlidingDoor` | function | `progs/doomgeneric/p_doors.c:727` | `void EV_SlidingDoor ( line_t*	line,   mobj_t*	thing )` |
| `EV_VerticalDoor` | function | `progs/doomgeneric/p_doors.c:337` | `void EV_VerticalDoor ( line_t*	line,   mobj_t*	thing )` |
| `P_FindSlidingDoorType` | function | `progs/doomgeneric/p_doors.c:624` | `int P_FindSlidingDoorType(line_t*	line)` |
| `P_InitSlidingDoorFrames` | function | `progs/doomgeneric/p_doors.c:580` | `void P_InitSlidingDoorFrames(void)` |
| `P_SpawnDoorCloseIn30` | function | `progs/doomgeneric/p_doors.c:519` | `void P_SpawnDoorCloseIn30 (sector_t* sec)` |
| `P_SpawnDoorRaiseIn5Mins` | function | `progs/doomgeneric/p_doors.c:542` | `void P_SpawnDoorRaiseIn5Mins ( sector_t*	sec,   int		secnum )` |
| `T_SlidingDoor` | function | `progs/doomgeneric/p_doors.c:639` | `void T_SlidingDoor (slidedoor_t*	door)` |
| `T_VerticalDoor` | function | `progs/doomgeneric/p_doors.c:57` | `void T_VerticalDoor (vldoor_t* door)` |
| `A_BabyMetal` | function | `progs/doomgeneric/p_enemy.c:1769` | `void A_BabyMetal (mobj_t* mo)` |
| `A_BossDeath` | function | `progs/doomgeneric/p_enemy.c:1656` | `void A_BossDeath (mobj_t* mo)` |
| `A_BrainAwake` | function | `progs/doomgeneric/p_enemy.c:1811` | `void A_BrainAwake (mobj_t* mo)` |
| `A_BrainDie` | function | `progs/doomgeneric/p_enemy.c:1894` | `void A_BrainDie (mobj_t*	mo)` |
| `A_BrainExplode` | function | `progs/doomgeneric/p_enemy.c:1873` | `void A_BrainExplode (mobj_t* mo)` |
| `A_BrainPain` | function | `progs/doomgeneric/p_enemy.c:1841` | `void A_BrainPain (mobj_t*	mo)` |
| `A_BrainScream` | function | `progs/doomgeneric/p_enemy.c:1847` | `void A_BrainScream (mobj_t*	mo)` |
| `A_BrainSpit` | function | `progs/doomgeneric/p_enemy.c:1899` | `void A_BrainSpit (mobj_t*	mo)` |
| `A_BruisAttack` | function | `progs/doomgeneric/p_enemy.c:964` | `void A_BruisAttack (mobj_t* actor)` |
| `A_BspiAttack` | function | `progs/doomgeneric/p_enemy.c:883` | `void A_BspiAttack (mobj_t *actor)` |
| `A_CPosAttack` | function | `progs/doomgeneric/p_enemy.c:830` | `void A_CPosAttack (mobj_t* actor)` |
| `A_CPosRefire` | function | `progs/doomgeneric/p_enemy.c:850` | `void A_CPosRefire (mobj_t* actor)` |
| `A_Chase` | function | `progs/doomgeneric/p_enemy.c:657` | `void A_Chase (mobj_t*	actor)` |
| `A_CloseShotgun2` | function | `progs/doomgeneric/p_enemy.c:1797` | `void A_CloseShotgun2 ( player_t*	player,   pspdef_t*	psp )` |
| `A_CyberAttack` | function | `progs/doomgeneric/p_enemy.c:954` | `void A_CyberAttack (mobj_t* actor)` |
| `A_Explode` | function | `progs/doomgeneric/p_enemy.c:1594` | `void A_Explode (mobj_t* thingy)` |
| `A_FaceTarget` | function | `progs/doomgeneric/p_enemy.c:767` | `void A_FaceTarget (mobj_t* actor)` |
| `A_Fall` | function | `progs/doomgeneric/p_enemy.c:1581` | `void A_Fall (mobj_t *actor)` |
| `A_FatAttack1` | function | `progs/doomgeneric/p_enemy.c:1346` | `void A_FatAttack1 (mobj_t* actor)` |
| `A_FatAttack2` | function | `progs/doomgeneric/p_enemy.c:1366` | `void A_FatAttack2 (mobj_t* actor)` |
| `A_FatAttack3` | function | `progs/doomgeneric/p_enemy.c:1385` | `void A_FatAttack3 (mobj_t*	actor)` |
| `A_FatRaise` | function | `progs/doomgeneric/p_enemy.c:1339` | `void A_FatRaise (mobj_t *actor)` |
| `A_Fire` | function | `progs/doomgeneric/p_enemy.c:1242` | `void A_Fire (mobj_t* actor)` |
| `A_FireCrackle` | function | `progs/doomgeneric/p_enemy.c:1236` | `void A_FireCrackle (mobj_t* actor)` |
| `A_HeadAttack` | function | `progs/doomgeneric/p_enemy.c:935` | `void A_HeadAttack (mobj_t* actor)` |
| `A_Hoof` | function | `progs/doomgeneric/p_enemy.c:1757` | `void A_Hoof (mobj_t* mo)` |
| `A_KeenDie` | function | `progs/doomgeneric/p_enemy.c:551` | `void A_KeenDie (mobj_t* mo)` |
| `A_LoadShotgun2` | function | `progs/doomgeneric/p_enemy.c:1784` | `void A_LoadShotgun2 ( player_t*	player,   pspdef_t*	psp )` |
| `A_Look` | function | `progs/doomgeneric/p_enemy.c:589` | `void A_Look (mobj_t* actor)` |
| `A_Metal` | function | `progs/doomgeneric/p_enemy.c:1763` | `void A_Metal (mobj_t* mo)` |
| `A_OpenShotgun2` | function | `progs/doomgeneric/p_enemy.c:1776` | `void A_OpenShotgun2 ( player_t*	player,   pspdef_t*	psp )` |
| `A_Pain` | function | `progs/doomgeneric/p_enemy.c:1573` | `void A_Pain (mobj_t* actor)` |
| `A_PainAttack` | function | `progs/doomgeneric/p_enemy.c:1508` | `void A_PainAttack (mobj_t* actor)` |
| `A_PainDie` | function | `progs/doomgeneric/p_enemy.c:1518` | `void A_PainDie (mobj_t* actor)` |
| `A_PainShootSkull` | function | `progs/doomgeneric/p_enemy.c:1446` | `void A_PainShootSkull ( mobj_t*	actor,   angle_t	angle )` |
| `A_PlayerScream` | function | `progs/doomgeneric/p_enemy.c:1992` | `void A_PlayerScream (mobj_t* mo)` |
| `A_PosAttack` | function | `progs/doomgeneric/p_enemy.c:787` | `void A_PosAttack (mobj_t* actor)` |
| `A_ReFire` | function | `progs/doomgeneric/p_enemy.c:1792` | `void A_ReFire ( player_t* player, pspdef_t* psp );` |
| `A_SPosAttack` | function | `progs/doomgeneric/p_enemy.c:806` | `void A_SPosAttack (mobj_t* actor)` |
| `A_SargAttack` | function | `progs/doomgeneric/p_enemy.c:920` | `void A_SargAttack (mobj_t* actor)` |
| `A_Scream` | function | `progs/doomgeneric/p_enemy.c:1531` | `void A_Scream (mobj_t* actor)` |
| `A_SkelFist` | function | `progs/doomgeneric/p_enemy.c:1086` | `void A_SkelFist (mobj_t*	actor)` |
| `A_SkelMissile` | function | `progs/doomgeneric/p_enemy.c:987` | `void A_SkelMissile (mobj_t* actor)` |
| `A_SkelWhoosh` | function | `progs/doomgeneric/p_enemy.c:1078` | `void A_SkelWhoosh (mobj_t*	actor)` |
| `A_SkullAttack` | function | `progs/doomgeneric/p_enemy.c:1415` | `void A_SkullAttack (mobj_t* actor)` |
| `A_SpawnFly` | function | `progs/doomgeneric/p_enemy.c:1934` | `void A_SpawnFly (mobj_t* mo)` |
| `A_SpawnSound` | function | `progs/doomgeneric/p_enemy.c:1928` | `void A_SpawnSound (mobj_t* mo)` |
| `A_SpidRefire` | function | `progs/doomgeneric/p_enemy.c:867` | `void A_SpidRefire (mobj_t* actor)` |
| `A_StartFire` | function | `progs/doomgeneric/p_enemy.c:1230` | `void A_StartFire (mobj_t* actor)` |
| `A_Tracer` | function | `progs/doomgeneric/p_enemy.c:1006` | `void A_Tracer (mobj_t* actor)` |
| `A_TroopAttack` | function | `progs/doomgeneric/p_enemy.c:898` | `void A_TroopAttack (mobj_t* actor)` |
| `A_VileAttack` | function | `progs/doomgeneric/p_enemy.c:1298` | `void A_VileAttack (mobj_t* actor)` |
| `A_VileChase` | function | `progs/doomgeneric/p_enemy.c:1152` | `void A_VileChase (mobj_t* actor)` |
| `A_VileStart` | function | `progs/doomgeneric/p_enemy.c:1218` | `void A_VileStart (mobj_t* actor)` |
| `A_VileTarget` | function | `progs/doomgeneric/p_enemy.c:1273` | `void A_VileTarget (mobj_t*	actor)` |
| `A_XScream` | function | `progs/doomgeneric/p_enemy.c:1568` | `void A_XScream (mobj_t* actor)` |
| `CheckBossEnd` | function | `progs/doomgeneric/p_enemy.c:1605` | `static boolean CheckBossEnd(mobjtype_t motype)` |
| `FATSPREAD` | macro | `progs/doomgeneric/p_enemy.c:1337` | `#define	FATSPREAD` |
| `PIT_VileCheck` | function | `progs/doomgeneric/p_enemy.c:1114` | `boolean PIT_VileCheck (mobj_t*	thing)` |
| `P_CheckMeleeRange` | function | `progs/doomgeneric/p_enemy.c:167` | `boolean P_CheckMeleeRange (mobj_t*	actor)` |
| `P_CheckMissileRange` | function | `progs/doomgeneric/p_enemy.c:190` | `boolean P_CheckMissileRange (mobj_t* actor)` |
| `P_LookForPlayers` | function | `progs/doomgeneric/p_enemy.c:487` | `boolean P_LookForPlayers ( mobj_t*	actor,   boolean	allaround )` |
| `P_Move` | function | `progs/doomgeneric/p_enemy.c:260` | `boolean P_Move (mobj_t*	actor)` |
| `P_NewChaseDir` | function | `progs/doomgeneric/p_enemy.c:351` | `void P_NewChaseDir (mobj_t*	actor)` |
| `P_NoiseAlert` | function | `progs/doomgeneric/p_enemy.c:152` | `void P_NoiseAlert ( mobj_t*	target,   mobj_t*	emmiter )` |
| `P_RecursiveSound` | function | `progs/doomgeneric/p_enemy.c:99` | `void P_RecursiveSound ( sector_t*	sec,   int		soundblocks )` |
| `P_TryWalk` | function | `progs/doomgeneric/p_enemy.c:337` | `boolean P_TryWalk (mobj_t* actor)` |
| `SKULLSPEED` | macro | `progs/doomgeneric/p_enemy.c:1413` | `#define	SKULLSPEED` |
| `EV_BuildStairs` | function | `progs/doomgeneric/p_floor.c:444` | `int EV_BuildStairs ( line_t*	line,   stair_e	type )` |
| `EV_DoFloor` | function | `progs/doomgeneric/p_floor.c:251` | `int EV_DoFloor ( line_t*	line,   floor_e	floortype )` |
| `T_MoveFloor` | function | `progs/doomgeneric/p_floor.c:202` | `void T_MoveFloor(floormove_t* floor)` |
| `T_MovePlane` | function | `progs/doomgeneric/p_floor.c:42` | `result_e T_MovePlane ( sector_t*	sector,   fixed_t	speed,   fixed_t	dest,   boolean	crush,   int	...` |
| `BONUSADD` | macro | `progs/doomgeneric/p_inter.c:43` | `#define BONUSADD` |
| `P_DamageMobj` | function | `progs/doomgeneric/p_inter.c:779` | `void P_DamageMobj ( mobj_t*	target,   mobj_t*	inflictor,   mobj_t*	source,   int 		damage )` |
| `P_GiveAmmo` | function | `progs/doomgeneric/p_inter.c:66` | `boolean P_GiveAmmo ( player_t*	player,   ammotype_t	ammo,   int		num )` |
| `P_GiveArmor` | function | `progs/doomgeneric/p_inter.c:246` | `boolean P_GiveArmor ( player_t*	player,   int		armortype )` |
| `P_GiveBody` | function | `progs/doomgeneric/p_inter.c:223` | `boolean P_GiveBody ( player_t*	player,   int		num )` |
| `P_GiveCard` | function | `progs/doomgeneric/p_inter.c:268` | `void P_GiveCard ( player_t*	player,   card_t	card )` |
| `P_GivePower` | function | `progs/doomgeneric/p_inter.c:284` | `boolean P_GivePower ( player_t*	player,   int /*powertype_t*/	power )` |
| `P_GiveWeapon` | function | `progs/doomgeneric/p_inter.c:160` | `boolean P_GiveWeapon ( player_t*	player,   weapontype_t	weapon,   boolean	dropped )` |
| `P_KillMobj` | function | `progs/doomgeneric/p_inter.c:666` | `void P_KillMobj ( mobj_t*	source,   mobj_t*	target )` |
| `P_TouchSpecialThing` | function | `progs/doomgeneric/p_inter.c:333` | `void P_TouchSpecialThing ( mobj_t*	special,   mobj_t*	toucher )` |
| `__P_INTER__` | macro | `progs/doomgeneric/p_inter.h:21` | `#define __P_INTER__` |
| `EV_LightTurnOn` | function | `progs/doomgeneric/p_lights.c:264` | `void EV_LightTurnOn ( line_t*	line,   int		bright )` |
| `EV_StartLightStrobing` | function | `progs/doomgeneric/p_lights.c:208` | `void EV_StartLightStrobing(line_t*	line)` |
| `EV_TurnTagLightsOff` | function | `progs/doomgeneric/p_lights.c:229` | `void EV_TurnTagLightsOff(line_t* line)` |
| `P_SpawnFireFlicker` | function | `progs/doomgeneric/p_lights.c:61` | `void P_SpawnFireFlicker (sector_t*	sector)` |
| `P_SpawnGlowingLight` | function | `progs/doomgeneric/p_lights.c:334` | `void P_SpawnGlowingLight(sector_t*	sector)` |
| `P_SpawnLightFlash` | function | `progs/doomgeneric/p_lights.c:117` | `void P_SpawnLightFlash (sector_t*	sector)` |
| `P_SpawnStrobeFlash` | function | `progs/doomgeneric/p_lights.c:174` | `void P_SpawnStrobeFlash ( sector_t*	sector,   int		fastOrSlow,   int		inSync )` |
| `T_FireFlicker` | function | `progs/doomgeneric/p_lights.c:39` | `void T_FireFlicker (fireflicker_t* flick)` |
| `T_Glow` | function | `progs/doomgeneric/p_lights.c:307` | `void T_Glow(glow_t*	g)` |
| `T_LightFlash` | function | `progs/doomgeneric/p_lights.c:91` | `void T_LightFlash (lightflash_t* flash)` |
| `T_StrobeFlash` | function | `progs/doomgeneric/p_lights.c:148` | `void T_StrobeFlash (strobe_t*		flash)` |
| `BASETHRESHOLD` | macro | `progs/doomgeneric/p_local.h:58` | `#define	BASETHRESHOLD` |
| `FLOATSPEED` | macro | `progs/doomgeneric/p_local.h:27` | `#define FLOATSPEED` |
| `GRAVITY` | macro | `progs/doomgeneric/p_local.h:50` | `#define GRAVITY` |
| `ITEMQUESIZE` | macro | `progs/doomgeneric/p_local.h:96` | `#define ITEMQUESIZE` |
| `MAPBLOCKSHIFT` | macro | `progs/doomgeneric/p_local.h:37` | `#define MAPBLOCKSHIFT` |
| `MAPBLOCKSIZE` | macro | `progs/doomgeneric/p_local.h:36` | `#define MAPBLOCKSIZE` |
| `MAPBLOCKUNITS` | macro | `progs/doomgeneric/p_local.h:35` | `#define MAPBLOCKUNITS` |
| `MAPBMASK` | macro | `progs/doomgeneric/p_local.h:38` | `#define MAPBMASK` |
| `MAPBTOFRAC` | macro | `progs/doomgeneric/p_local.h:39` | `#define MAPBTOFRAC` |
| `MAXHEALTH` | macro | `progs/doomgeneric/p_local.h:30` | `#define MAXHEALTH` |
| `MAXINTERCEPTS` | macro | `progs/doomgeneric/p_local.h:155` | `#define MAXINTERCEPTS` |
| `MAXINTERCEPTS_ORIGINAL` | macro | `progs/doomgeneric/p_local.h:154` | `#define MAXINTERCEPTS_ORIGINAL` |
| `MAXMOVE` | macro | `progs/doomgeneric/p_local.h:51` | `#define MAXMOVE` |
| `MAXRADIUS` | macro | `progs/doomgeneric/p_local.h:48` | `#define MAXRADIUS` |
| `MAXSPECIALCROSS` | macro | `progs/doomgeneric/p_local.h:219` | `#define MAXSPECIALCROSS` |
| `MAXSPECIALCROSS_ORIGINAL` | macro | `progs/doomgeneric/p_local.h:220` | `#define MAXSPECIALCROSS_ORIGINAL` |
| `MELEERANGE` | macro | `progs/doomgeneric/p_local.h:54` | `#define MELEERANGE` |
| `MISSILERANGE` | macro | `progs/doomgeneric/p_local.h:55` | `#define MISSILERANGE` |
| `ONCEILINGZ` | macro | `progs/doomgeneric/p_local.h:93` | `#define ONCEILINGZ` |
| `ONFLOORZ` | macro | `progs/doomgeneric/p_local.h:92` | `#define ONFLOORZ` |
| `PLAYERRADIUS` | macro | `progs/doomgeneric/p_local.h:43` | `#define PLAYERRADIUS` |
| `PT_ADDLINES` | macro | `progs/doomgeneric/p_local.h:179` | `#define PT_ADDLINES` |
| `PT_ADDTHINGS` | macro | `progs/doomgeneric/p_local.h:180` | `#define PT_ADDTHINGS` |
| `PT_EARLYOUT` | macro | `progs/doomgeneric/p_local.h:181` | `#define PT_EARLYOUT` |
| `P_AddThinker` | function | `progs/doomgeneric/p_local.h:71` | `void P_AddThinker (thinker_t* thinker);` |
| `P_AimLineAttack` | function | `progs/doomgeneric/p_local.h:237` | `fixed_t P_AimLineAttack ( mobj_t* t1, angle_t angle, fixed_t distance );` |
| `P_AproxDistance` | function | `progs/doomgeneric/p_local.h:162` | `fixed_t P_AproxDistance (fixed_t dx, fixed_t dy);` |
| `P_BoxOnLineSide` | function | `progs/doomgeneric/p_local.h:167` | `int P_BoxOnLineSide (fixed_t* tmbox, line_t* ld);` |
| `P_DamageMobj` | function | `progs/doomgeneric/p_local.h:284` | `void P_DamageMobj ( mobj_t* target, mobj_t* inflictor, mobj_t* source, int damage );` |
| `P_DropWeapon` | function | `progs/doomgeneric/p_local.h:80` | `void P_DropWeapon (player_t* player);` |
| `P_InitThinkers` | function | `progs/doomgeneric/p_local.h:70` | `void P_InitThinkers (void);` |
| `P_InterceptVector` | function | `progs/doomgeneric/p_local.h:166` | `fixed_t P_InterceptVector (divline_t* v2, divline_t* v1);` |
| `P_LineAttack` | function | `progs/doomgeneric/p_local.h:243` | `void P_LineAttack ( mobj_t* t1, angle_t angle, fixed_t distance, fixed_t slope, int damage );` |
| `P_LineOpening` | function | `progs/doomgeneric/p_local.h:174` | `void P_LineOpening (line_t* linedef);` |
| `P_MakeDivline` | function | `progs/doomgeneric/p_local.h:165` | `void P_MakeDivline (line_t* li, divline_t* dl);` |
| `P_MobjThinker` | function | `progs/doomgeneric/p_local.h:116` | `void P_MobjThinker (mobj_t* mobj);` |
| `P_MovePsprites` | function | `progs/doomgeneric/p_local.h:79` | `void P_MovePsprites (player_t* curplayer);` |
| `P_NoiseAlert` | function | `progs/doomgeneric/p_local.h:127` | `void P_NoiseAlert (mobj_t* target, mobj_t* emmiter);` |
| `P_PlayerThink` | function | `progs/doomgeneric/p_local.h:86` | `void P_PlayerThink (player_t* player);` |
| `P_PointOnDivlineSide` | function | `progs/doomgeneric/p_local.h:164` | `int P_PointOnDivlineSide (fixed_t x, fixed_t y, divline_t* line);` |
| `P_PointOnLineSide` | function | `progs/doomgeneric/p_local.h:163` | `int P_PointOnLineSide (fixed_t x, fixed_t y, line_t* line);` |
| `P_RadiusAttack` | function | `progs/doomgeneric/p_local.h:251` | `void P_RadiusAttack ( mobj_t* spot, mobj_t* source, int damage );` |
| `P_RemoveMobj` | function | `progs/doomgeneric/p_local.h:113` | `void P_RemoveMobj (mobj_t* th);` |
| `P_RemoveThinker` | function | `progs/doomgeneric/p_local.h:72` | `void P_RemoveThinker (thinker_t* thinker);` |
| `P_RespawnSpecials` | function | `progs/doomgeneric/p_local.h:104` | `void P_RespawnSpecials (void);` |
| `P_SetThingPosition` | function | `progs/doomgeneric/p_local.h:195` | `void P_SetThingPosition (mobj_t* thing);` |
| `P_SetupPsprites` | function | `progs/doomgeneric/p_local.h:78` | `void P_SetupPsprites (player_t* curplayer);` |
| `P_SlideMove` | function | `progs/doomgeneric/p_local.h:228` | `void P_SlideMove (mobj_t* mo);` |
| `P_SpawnBlood` | function | `progs/doomgeneric/p_local.h:119` | `void P_SpawnBlood (fixed_t x, fixed_t y, fixed_t z, int damage);` |
| `P_SpawnMissile` | function | `progs/doomgeneric/p_local.h:120` | `mobj_t* P_SpawnMissile (mobj_t* source, mobj_t* dest, mobjtype_t type);` |
| `P_SpawnMobj` | function | `progs/doomgeneric/p_local.h:107` | `mobj_t* P_SpawnMobj ( fixed_t x, fixed_t y, fixed_t z, mobjtype_t type );` |
| `P_SpawnPlayerMissile` | function | `progs/doomgeneric/p_local.h:121` | `void P_SpawnPlayerMissile (mobj_t* source, mobjtype_t type);` |
| `P_SpawnPuff` | function | `progs/doomgeneric/p_local.h:118` | `void P_SpawnPuff (fixed_t x, fixed_t y, fixed_t z);` |
| `P_SubstNullMobj` | function | `progs/doomgeneric/p_local.h:114` | `mobj_t* P_SubstNullMobj (mobj_t* th);` |
| `P_TouchSpecialThing` | function | `progs/doomgeneric/p_local.h:279` | `void P_TouchSpecialThing ( mobj_t* special, mobj_t* toucher );` |
| `P_UnsetThingPosition` | function | `progs/doomgeneric/p_local.h:194` | `void P_UnsetThingPosition (mobj_t* thing);` |
| `P_UseLines` | function | `progs/doomgeneric/p_local.h:230` | `void P_UseLines (player_t* player);` |
| `USERANGE` | macro | `progs/doomgeneric/p_local.h:53` | `#define USERANGE` |
| `VIEWHEIGHT` | macro | `progs/doomgeneric/p_local.h:31` | `#define VIEWHEIGHT` |
| `__P_LOCAL__` | macro | `progs/doomgeneric/p_local.h:21` | `#define __P_LOCAL__` |
| `blocklinks` | variable | `progs/doomgeneric/p_local.h:268` | `extern mobj_t** blocklinks;` |
| `blockmap` | variable | `progs/doomgeneric/p_local.h:263` | `extern short* blockmap;` |
| `blockmaplump` | variable | `progs/doomgeneric/p_local.h:262` | `extern short* blockmaplump;` |
| `bmapheight` | variable | `progs/doomgeneric/p_local.h:265` | `extern int bmapheight;` |
| `bmaporgx` | variable | `progs/doomgeneric/p_local.h:266` | `extern fixed_t bmaporgx;` |
| `bmaporgy` | variable | `progs/doomgeneric/p_local.h:267` | `extern fixed_t bmaporgy;` |
| `bmapwidth` | variable | `progs/doomgeneric/p_local.h:264` | `extern int bmapwidth;` |
| `ceilingline` | variable | `progs/doomgeneric/p_local.h:209` | `extern line_t* ceilingline;` |
| `clipammo` | variable | `progs/doomgeneric/p_local.h:276` | `extern int clipammo[NUMAMMO];` |
| `d` | struct | `progs/doomgeneric/p_local.h:142` | `` |
| `divline_t` | struct | `progs/doomgeneric/p_local.h:133` | `` |
| `floatok` | variable | `progs/doomgeneric/p_local.h:204` | `extern boolean floatok;` |
| `intercept_p` | variable | `progs/doomgeneric/p_local.h:158` | `extern intercept_t* intercept_p;` |
| `intercepts` | variable | `progs/doomgeneric/p_local.h:157` | `extern intercept_t intercepts[MAXINTERCEPTS];` |
| `iquehead` | variable | `progs/doomgeneric/p_local.h:100` | `extern int iquehead;` |
| `iquetail` | variable | `progs/doomgeneric/p_local.h:101` | `extern int iquetail;` |
| `itemrespawnque` | variable | `progs/doomgeneric/p_local.h:98` | `extern mapthing_t itemrespawnque[ITEMQUESIZE];` |
| `itemrespawntime` | variable | `progs/doomgeneric/p_local.h:99` | `extern int itemrespawntime[ITEMQUESIZE];` |
| `linetarget` | variable | `progs/doomgeneric/p_local.h:234` | `extern mobj_t* linetarget;` |
| `lowfloor` | variable | `progs/doomgeneric/p_local.h:172` | `extern fixed_t lowfloor;` |
| `maxammo` | variable | `progs/doomgeneric/p_local.h:275` | `extern int maxammo[NUMAMMO];` |
| `numspechit` | variable | `progs/doomgeneric/p_local.h:223` | `extern int numspechit;` |
| `openbottom` | variable | `progs/doomgeneric/p_local.h:170` | `extern fixed_t openbottom;` |
| `openrange` | variable | `progs/doomgeneric/p_local.h:171` | `extern fixed_t openrange;` |
| `opentop` | variable | `progs/doomgeneric/p_local.h:169` | `extern fixed_t opentop;` |
| `rejectmatrix` | variable | `progs/doomgeneric/p_local.h:261` | `extern byte* rejectmatrix;` |
| `spechit` | variable | `progs/doomgeneric/p_local.h:222` | `extern line_t* spechit[MAXSPECIALCROSS];` |
| `thinkercap` | variable | `progs/doomgeneric/p_local.h:67` | `extern thinker_t thinkercap;` |
| `tmceilingz` | variable | `progs/doomgeneric/p_local.h:206` | `extern fixed_t tmceilingz;` |
| `tmfloorz` | variable | `progs/doomgeneric/p_local.h:205` | `extern fixed_t tmfloorz;` |
| `trace` | variable | `progs/doomgeneric/p_local.h:183` | `extern divline_t trace;` |
| `DEFAULT_SPECHIT_MAGIC` | macro | `progs/doomgeneric/p_map.c:50` | `#define DEFAULT_SPECHIT_MAGIC` |
| `PIT_ChangeSector` | function | `progs/doomgeneric/p_map.c:1304` | `boolean PIT_ChangeSector (mobj_t*	thing)` |
| `PIT_CheckLine` | function | `progs/doomgeneric/p_map.c:206` | `boolean PIT_CheckLine (line_t* ld)` |
| `PIT_CheckThing` | function | `progs/doomgeneric/p_map.c:275` | `boolean PIT_CheckThing (mobj_t* thing)` |
| `PIT_RadiusAttack` | function | `progs/doomgeneric/p_map.c:1211` | `boolean PIT_RadiusAttack (mobj_t* thing)` |
| `PIT_StompThing` | function | `progs/doomgeneric/p_map.c:97` | `boolean PIT_StompThing (mobj_t* thing)` |
| `PTR_AimTraverse` | function | `progs/doomgeneric/p_map.c:843` | `boolean PTR_AimTraverse (intercept_t* in)` |
| `PTR_ShootTraverse` | function | `progs/doomgeneric/p_map.c:928` | `boolean PTR_ShootTraverse (intercept_t* in)` |
| `PTR_SlideTraverse` | function | `progs/doomgeneric/p_map.c:663` | `boolean PTR_SlideTraverse (intercept_t* in)` |
| `PTR_UseTraverse` | function | `progs/doomgeneric/p_map.c:1142` | `boolean	PTR_UseTraverse (intercept_t* in)` |
| `P_AimLineAttack` | function | `progs/doomgeneric/p_map.c:1068` | `fixed_t P_AimLineAttack ( mobj_t*	t1,   angle_t	angle,   fixed_t	distance )` |
| `P_ChangeSector` | function | `progs/doomgeneric/p_map.c:1368` | `boolean P_ChangeSector ( sector_t*	sector,   boolean	crunch )` |
| `P_CheckPosition` | function | `progs/doomgeneric/p_map.c:402` | `boolean P_CheckPosition ( mobj_t*	thing,   fixed_t	x,   fixed_t	y )` |
| `P_HitSlideLine` | function | `progs/doomgeneric/p_map.c:611` | `void P_HitSlideLine (line_t* ld)` |
| `P_LineAttack` | function | `progs/doomgeneric/p_map.c:1110` | `void P_LineAttack ( mobj_t*	t1,   angle_t	angle,   fixed_t	distance,   fixed_t	slope,   int		dama...` |
| `P_RadiusAttack` | function | `progs/doomgeneric/p_map.c:1253` | `void P_RadiusAttack ( mobj_t*	spot,   mobj_t*	source,   int		damage )` |
| `P_SlideMove` | function | `progs/doomgeneric/p_map.c:722` | `void P_SlideMove (mobj_t* mo)` |
| `P_TeleportMove` | function | `progs/doomgeneric/p_map.c:131` | `boolean P_TeleportMove ( mobj_t*	thing,   fixed_t	x,   fixed_t	y )` |
| `P_ThingHeightClip` | function | `progs/doomgeneric/p_map.c:557` | `boolean P_ThingHeightClip (mobj_t* thing)` |
| `P_TryMove` | function | `progs/doomgeneric/p_map.c:478` | `boolean P_TryMove ( mobj_t*	thing,   fixed_t	x,   fixed_t	y )` |
| `P_UseLines` | function | `progs/doomgeneric/p_map.c:1177` | `void P_UseLines (player_t*	player)` |
| `SpechitOverrun` | function | `progs/doomgeneric/p_map.c:1391` | `static void SpechitOverrun(line_t *ld)` |
| `bottomslope` | variable | `progs/doomgeneric/p_map.c:835` | `extern fixed_t bottomslope;` |
| `topslope` | variable | `progs/doomgeneric/p_map.c:834` | `extern fixed_t topslope;` |
| `InterceptsMemoryOverrun` | function | `progs/doomgeneric/p_maputl.c:782` | `static void InterceptsMemoryOverrun(int location, int value)` |
| `InterceptsOverrun` | function | `progs/doomgeneric/p_maputl.c:827` | `static void InterceptsOverrun(int num_intercepts, intercept_t *intercept)` |
| `PIT_AddLineIntercepts` | function | `progs/doomgeneric/p_maputl.c:559` | `boolean PIT_AddLineIntercepts (line_t* ld)` |
| `PIT_AddThingIntercepts` | function | `progs/doomgeneric/p_maputl.c:614` | `boolean PIT_AddThingIntercepts (mobj_t* thing)` |
| `P_AproxDistance` | function | `progs/doomgeneric/p_maputl.c:44` | `fixed_t P_AproxDistance ( fixed_t	dx,   fixed_t	dy )` |
| `P_BlockLinesIterator` | function | `progs/doomgeneric/p_maputl.c:467` | `boolean P_BlockLinesIterator ( int			x,   int			y,   boolean(*func)(line_t*) )` |
| `P_BlockThingsIterator` | function | `progs/doomgeneric/p_maputl.c:508` | `boolean P_BlockThingsIterator ( int			x,   int			y,   boolean(*func)(mobj_t*) )` |
| `P_BoxOnLineSide` | function | `progs/doomgeneric/p_maputl.c:105` | `int P_BoxOnLineSide ( fixed_t*	tmbox,   line_t*	ld )` |
| `P_InterceptVector` | function | `progs/doomgeneric/p_maputl.c:226` | `fixed_t P_InterceptVector ( divline_t*	v2,   divline_t*	v1 )` |
| `P_LineOpening` | function | `progs/doomgeneric/p_maputl.c:295` | `void P_LineOpening (line_t* linedef)` |
| `P_MakeDivline` | function | `progs/doomgeneric/p_maputl.c:206` | `void P_MakeDivline ( line_t*	li,   divline_t*	dl )` |
| `P_PathTraverse` | function | `progs/doomgeneric/p_maputl.c:861` | `boolean P_PathTraverse ( fixed_t		x1,   fixed_t		y1,   fixed_t		x2,   fixed_t		y2,   int			flags,...` |
| `P_PointOnDivlineSide` | function | `progs/doomgeneric/p_maputl.c:156` | `int P_PointOnDivlineSide ( fixed_t	x,   fixed_t	y,   divline_t*	line )` |
| `P_PointOnLineSide` | function | `progs/doomgeneric/p_maputl.c:61` | `int P_PointOnLineSide ( fixed_t	x,   fixed_t	y,   line_t*	line )` |
| `P_SetThingPosition` | function | `progs/doomgeneric/p_maputl.c:391` | `void P_SetThingPosition (mobj_t* thing)` |
| `P_TraverseIntercepts` | function | `progs/doomgeneric/p_maputl.c:682` | `boolean P_TraverseIntercepts ( traverser_t	func,   fixed_t	maxfrac )` |
| `P_UnsetThingPosition` | function | `progs/doomgeneric/p_maputl.c:342` | `void P_UnsetThingPosition (mobj_t* thing)` |
| `bulletslope` | variable | `progs/doomgeneric/p_maputl.c:731` | `extern fixed_t bulletslope;` |
| `intercepts_overrun_t` | struct | `progs/doomgeneric/p_maputl.c:738` | `` |
| `FRICTION` | macro | `progs/doomgeneric/p_mobj.c:106` | `#define FRICTION` |
| `G_PlayerReborn` | function | `progs/doomgeneric/p_mobj.c:37` | `void G_PlayerReborn (int player);` |
| `P_CheckMissileSpawn` | function | `progs/doomgeneric/p_mobj.c:907` | `void P_CheckMissileSpawn (mobj_t* th)` |
| `P_ExplodeMissile` | function | `progs/doomgeneric/p_mobj.c:84` | `void P_ExplodeMissile (mobj_t* mo)` |
| `P_MobjThinker` | function | `progs/doomgeneric/p_mobj.c:441` | `void P_MobjThinker (mobj_t* mobj)` |
| `P_NightmareRespawn` | function | `progs/doomgeneric/p_mobj.c:383` | `void P_NightmareRespawn (mobj_t* mobj)` |
| `P_RemoveMobj` | function | `progs/doomgeneric/p_mobj.c:572` | `void P_RemoveMobj (mobj_t* mobj)` |
| `P_RespawnSpecials` | function | `progs/doomgeneric/p_mobj.c:604` | `void P_RespawnSpecials (void)` |
| `P_SetMobjState` | function | `progs/doomgeneric/p_mobj.c:48` | `boolean P_SetMobjState ( mobj_t*	mobj,   statenum_t	state )` |
| `P_SpawnBlood` | function | `progs/doomgeneric/p_mobj.c:878` | `void P_SpawnBlood ( fixed_t	x,   fixed_t	y,   fixed_t	z,   int		damage )` |
| `P_SpawnMapThing` | function | `progs/doomgeneric/p_mobj.c:739` | `void P_SpawnMapThing (mapthing_t* mthing)` |
| `P_SpawnMissile` | function | `progs/doomgeneric/p_mobj.c:950` | `mobj_t* P_SpawnMissile ( mobj_t*	source,   mobj_t*	dest,   mobjtype_t	type )` |
| `P_SpawnMobj` | function | `progs/doomgeneric/p_mobj.c:506` | `mobj_t* P_SpawnMobj ( fixed_t	x,   fixed_t	y,   fixed_t	z,   mobjtype_t	type )` |
| `P_SpawnPlayer` | function | `progs/doomgeneric/p_mobj.c:668` | `void P_SpawnPlayer (mapthing_t* mthing)` |
| `P_SpawnPlayerMissile` | function | `progs/doomgeneric/p_mobj.c:996` | `void P_SpawnPlayerMissile ( mobj_t*	source,   mobjtype_t	type )` |
| `P_SpawnPuff` | function | `progs/doomgeneric/p_mobj.c:851` | `void P_SpawnPuff ( fixed_t	x,   fixed_t	y,   fixed_t	z )` |
| `P_SubstNullMobj` | function | `progs/doomgeneric/p_mobj.c:929` | `mobj_t *P_SubstNullMobj(mobj_t *mobj)` |
| `P_XYMovement` | function | `progs/doomgeneric/p_mobj.c:108` | `void P_XYMovement (mobj_t* mo)` |
| `P_ZMovement` | function | `progs/doomgeneric/p_mobj.c:240` | `void P_ZMovement (mobj_t* mo)` |
| `STOPSPEED` | macro | `progs/doomgeneric/p_mobj.c:105` | `#define STOPSPEED` |
| `attackrange` | variable | `progs/doomgeneric/p_mobj.c:848` | `extern fixed_t attackrange;` |
| `__P_MOBJ__` | macro | `progs/doomgeneric/p_mobj.h:21` | `#define __P_MOBJ__` |
| `mobj_s` | struct | `progs/doomgeneric/p_mobj.h:201` | `` |
| `thinker` | type_alias | `progs/doomgeneric/p_mobj.h:201` | `typedef struct mobj_s { // List: thinker links. thinker_t thinker;` |
| `EV_DoPlat` | function | `progs/doomgeneric/p_plats.c:129` | `int EV_DoPlat ( line_t*	line,   plattype_e	type,   int		amount )` |
| `EV_StopPlat` | function | `progs/doomgeneric/p_plats.c:263` | `void EV_StopPlat(line_t* line)` |
| `P_ActivateInStasis` | function | `progs/doomgeneric/p_plats.c:248` | `void P_ActivateInStasis(int tag)` |
| `P_AddActivePlat` | function | `progs/doomgeneric/p_plats.c:278` | `void P_AddActivePlat(plat_t* plat)` |
| `P_RemoveActivePlat` | function | `progs/doomgeneric/p_plats.c:291` | `void P_RemoveActivePlat(plat_t* plat)` |
| `T_PlatRaise` | function | `progs/doomgeneric/p_plats.c:45` | `void T_PlatRaise(plat_t* plat)` |
| `A_BFGSpray` | function | `progs/doomgeneric/p_pspr.c:790` | `void A_BFGSpray (mobj_t* mo)` |
| `A_BFGsound` | function | `progs/doomgeneric/p_pspr.c:827` | `void A_BFGsound ( player_t*	player,   pspdef_t*	psp )` |
| `A_CheckReload` | function | `progs/doomgeneric/p_pspr.c:357` | `void A_CheckReload ( player_t*	player,   pspdef_t*	psp )` |
| `A_FireBFG` | function | `progs/doomgeneric/p_pspr.c:572` | `void A_FireBFG ( player_t*	player,   pspdef_t*	psp )` |
| `A_FireCGun` | function | `progs/doomgeneric/p_pspr.c:742` | `void A_FireCGun ( player_t*	player,   pspdef_t*	psp )` |
| `A_FireMissile` | function | `progs/doomgeneric/p_pspr.c:559` | `void A_FireMissile ( player_t*	player,   pspdef_t*	psp )` |
| `A_FirePistol` | function | `progs/doomgeneric/p_pspr.c:656` | `void A_FirePistol ( player_t*	player,   pspdef_t*	psp )` |
| `A_FirePlasma` | function | `progs/doomgeneric/p_pspr.c:587` | `void A_FirePlasma ( player_t*	player,   pspdef_t*	psp )` |
| `A_FireShotgun` | function | `progs/doomgeneric/p_pspr.c:678` | `void A_FireShotgun ( player_t*	player,   pspdef_t*	psp )` |
| `A_FireShotgun2` | function | `progs/doomgeneric/p_pspr.c:705` | `void A_FireShotgun2 ( player_t*	player,   pspdef_t*	psp )` |
| `A_GunFlash` | function | `progs/doomgeneric/p_pspr.c:440` | `void A_GunFlash ( player_t*	player,   pspdef_t*	psp )` |
| `A_Light0` | function | `progs/doomgeneric/p_pspr.c:770` | `void A_Light0 (player_t *player, pspdef_t *psp)` |
| `A_Light1` | function | `progs/doomgeneric/p_pspr.c:775` | `void A_Light1 (player_t *player, pspdef_t *psp)` |
| `A_Light2` | function | `progs/doomgeneric/p_pspr.c:780` | `void A_Light2 (player_t *player, pspdef_t *psp)` |
| `A_Lower` | function | `progs/doomgeneric/p_pspr.c:376` | `void A_Lower ( player_t*	player,   pspdef_t*	psp )` |
| `A_Punch` | function | `progs/doomgeneric/p_pspr.c:459` | `void A_Punch ( player_t*	player,   pspdef_t*	psp )` |
| `A_Raise` | function | `progs/doomgeneric/p_pspr.c:414` | `void A_Raise ( player_t*	player,   pspdef_t*	psp )` |
| `A_ReFire` | function | `progs/doomgeneric/p_pspr.c:334` | `void A_ReFire ( player_t*	player,   pspdef_t*	psp )` |
| `A_Saw` | function | `progs/doomgeneric/p_pspr.c:493` | `void A_Saw ( player_t*	player,   pspdef_t*	psp )` |
| `A_WeaponReady` | function | `progs/doomgeneric/p_pspr.c:273` | `void A_WeaponReady ( player_t*	player,   pspdef_t*	psp )` |
| `DecreaseAmmo` | function | `progs/doomgeneric/p_pspr.c:542` | `static void DecreaseAmmo(player_t *player, int ammonum, int amount)` |
| `LOWERSPEED` | macro | `progs/doomgeneric/p_pspr.c:38` | `#define LOWERSPEED` |
| `P_BringUpWeapon` | function | `progs/doomgeneric/p_pspr.c:129` | `void P_BringUpWeapon (player_t* player)` |
| `P_BulletSlope` | function | `progs/doomgeneric/p_pspr.c:610` | `void P_BulletSlope (mobj_t*	mo)` |
| `P_CalcSwing` | function | `progs/doomgeneric/p_pspr.c:103` | `void P_CalcSwing (player_t*	player)` |
| `P_CheckAmmo` | function | `progs/doomgeneric/p_pspr.c:152` | `boolean P_CheckAmmo (player_t* player)` |
| `P_DropWeapon` | function | `progs/doomgeneric/p_pspr.c:256` | `void P_DropWeapon (player_t* player)` |
| `P_FireWeapon` | function | `progs/doomgeneric/p_pspr.c:237` | `void P_FireWeapon (player_t* player)` |
| `P_GunShot` | function | `progs/doomgeneric/p_pspr.c:635` | `void P_GunShot ( mobj_t*	mo,   boolean	accurate )` |

Next: [SYMBOLS_p24.md](SYMBOLS_p24.md)
