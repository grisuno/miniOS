# Symbols (page 16 of 29)
Previous: [SYMBOLS_p15.md](SYMBOLS_p15.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `F_Ticker` | function | `progs/doomgeneric/f_finale.c:172` | `void F_Ticker (void)` |
| `TEXTSPEED` | macro | `progs/doomgeneric/f_finale.c:57` | `#define	TEXTSPEED` |
| `TEXTWAIT` | macro | `progs/doomgeneric/f_finale.c:58` | `#define	TEXTWAIT` |
| `castinfo_t` | struct | `progs/doomgeneric/f_finale.c:300` | `` |
| `hu_font` | variable | `progs/doomgeneric/f_finale.c:224` | `extern patch_t *hu_font[HU_FONTSIZE];` |
| `textscreen_t` | struct | `progs/doomgeneric/f_finale.c:60` | `` |
| `F_Drawer` | function | `progs/doomgeneric/f_finale.h:37` | `void F_Drawer (void);` |
| `F_StartFinale` | function | `progs/doomgeneric/f_finale.h:40` | `void F_StartFinale (void);` |
| `F_Ticker` | function | `progs/doomgeneric/f_finale.h:34` | `void F_Ticker (void);` |
| `__F_FINALE__` | macro | `progs/doomgeneric/f_finale.h:21` | `#define __F_FINALE__` |
| `wipe_EndScreen` | function | `progs/doomgeneric/f_wipe.c:243` | `int wipe_EndScreen ( int	x,   int	y,   int	width,   int	height )` |
| `wipe_ScreenWipe` | function | `progs/doomgeneric/f_wipe.c:256` | `int wipe_ScreenWipe ( int	wipeno,   int	x,   int	y,   int	width,   int	height,   int	ticks )` |
| `wipe_StartScreen` | function | `progs/doomgeneric/f_wipe.c:231` | `int wipe_StartScreen ( int	x,   int	y,   int	width,   int	height )` |
| `wipe_doColorXForm` | function | `progs/doomgeneric/f_wipe.c:75` | `int wipe_doColorXForm ( int	width,   int	height,   int	ticks )` |
| `wipe_doMelt` | function | `progs/doomgeneric/f_wipe.c:164` | `int wipe_doMelt ( int	width,   int	height,   int	ticks )` |
| `wipe_exitColorXForm` | function | `progs/doomgeneric/f_wipe.c:121` | `int wipe_exitColorXForm ( int	width,   int	height,   int	ticks )` |
| `wipe_exitMelt` | function | `progs/doomgeneric/f_wipe.c:219` | `int wipe_exitMelt ( int	width,   int	height,   int	ticks )` |
| `wipe_initColorXForm` | function | `progs/doomgeneric/f_wipe.c:65` | `int wipe_initColorXForm ( int	width,   int	height,   int	ticks )` |
| `wipe_initMelt` | function | `progs/doomgeneric/f_wipe.c:133` | `int wipe_initMelt ( int	width,   int	height,   int	ticks )` |
| `wipe_shittyColMajorXform` | function | `progs/doomgeneric/f_wipe.c:43` | `void wipe_shittyColMajorXform ( short*	array,   int		width,   int		height )` |
| `__F_WIPE_H__` | macro | `progs/doomgeneric/f_wipe.h:21` | `#define __F_WIPE_H__` |
| `wipe_EndScreen` | function | `progs/doomgeneric/f_wipe.h:47` | `int wipe_EndScreen ( int x, int y, int width, int height );` |
| `wipe_ScreenWipe` | function | `progs/doomgeneric/f_wipe.h:55` | `int wipe_ScreenWipe ( int wipeno, int x, int y, int width, int height, int ticks );` |
| `wipe_StartScreen` | function | `progs/doomgeneric/f_wipe.h:39` | `int wipe_StartScreen ( int x, int y, int width, int height );` |
| `BODYQUESIZE` | macro | `progs/doomgeneric/g_game.c:225` | `#define	BODYQUESIZE` |
| `DEMOMARKER` | macro | `progs/doomgeneric/g_game.c:1895` | `#define DEMOMARKER` |
| `DemoVersionDescription` | function | `progs/doomgeneric/g_game.c:2115` | `static char *DemoVersionDescription(int version)` |
| `G_BeginRecording` | function | `progs/doomgeneric/g_game.c:2058` | `void G_BeginRecording (void)` |
| `G_BuildTiccmd` | function | `progs/doomgeneric/g_game.c:322` | `void G_BuildTiccmd (ticcmd_t* cmd, int maketic)` |
| `G_CheckDemoStatus` | function | `progs/doomgeneric/g_game.c:2243` | `boolean G_CheckDemoStatus (void)` |
| `G_CheckSpot` | function | `progs/doomgeneric/g_game.c:1116` | `boolean G_CheckSpot ( int		playernum,   mapthing_t*	mthing )` |
| `G_CmdChecksum` | function | `progs/doomgeneric/g_game.c:233` | `int G_CmdChecksum (ticcmd_t* cmd)` |
| `G_DeathMatchSpawnPlayer` | function | `progs/doomgeneric/g_game.c:1223` | `void G_DeathMatchSpawnPlayer (int playernum)` |
| `G_DeferedInitNew` | function | `progs/doomgeneric/g_game.c:1698` | `void G_DeferedInitNew ( skill_t	skill,   int		episode,   int		map)` |
| `G_DeferedPlayDemo` | function | `progs/doomgeneric/g_game.c:2107` | `void G_DeferedPlayDemo (char* name)` |
| `G_DoCompleted` | function | `progs/doomgeneric/g_game.c:1346` | `void G_DoCompleted (void)` |
| `G_DoLoadGame` | function | `progs/doomgeneric/g_game.c:1548` | `void G_DoLoadGame (void)` |
| `G_DoLoadLevel` | function | `progs/doomgeneric/g_game.c:603` | `void G_DoLoadLevel (void)` |
| `G_DoNewGame` | function | `progs/doomgeneric/g_game.c:1710` | `void G_DoNewGame (void)` |
| `G_DoPlayDemo` | function | `progs/doomgeneric/g_game.c:2152` | `void G_DoPlayDemo (void)` |
| `G_DoReborn` | function | `progs/doomgeneric/g_game.c:1250` | `void G_DoReborn (int playernum)` |
| `G_DoSaveGame` | function | `progs/doomgeneric/g_game.c:1610` | `void G_DoSaveGame (void)` |
| `G_DoVictory` | function | `progs/doomgeneric/g_game.c:88` | `void G_DoVictory (void);` |
| `G_DoWorldDone` | function | `progs/doomgeneric/g_game.c:1519` | `void G_DoWorldDone (void)` |
| `G_ExitLevel` | function | `progs/doomgeneric/g_game.c:1328` | `void G_ExitLevel (void)` |
| `G_InitNew` | function | `progs/doomgeneric/g_game.c:1727` | `void G_InitNew ( skill_t	skill,   int		episode,   int		map )` |
| `G_InitPlayer` | function | `progs/doomgeneric/g_game.c:1039` | `void G_InitPlayer (int player)` |
| `G_LoadGame` | function | `progs/doomgeneric/g_game.c:1539` | `void G_LoadGame (char* name)` |
| `G_NextWeapon` | function | `progs/doomgeneric/g_game.c:281` | `static int G_NextWeapon(int direction)` |
| `G_PlayerFinishLevel` | function | `progs/doomgeneric/g_game.c:1051` | `void G_PlayerFinishLevel (int player)` |
| `G_PlayerReborn` | function | `progs/doomgeneric/g_game.c:1072` | `void G_PlayerReborn (int player)` |
| `G_ReadDemoTiccmd` | function | `progs/doomgeneric/g_game.c:1898` | `void G_ReadDemoTiccmd (ticcmd_t* cmd)` |
| `G_RecordDemo` | function | `progs/doomgeneric/g_game.c:2010` | `void G_RecordDemo (char *name)` |
| `G_Responder` | function | `progs/doomgeneric/g_game.c:733` | `boolean G_Responder (event_t* ev)` |
| `G_SaveGame` | function | `progs/doomgeneric/g_game.c:1601` | `void G_SaveGame ( int	slot,   char*	description )` |
| `G_ScreenShot` | function | `progs/doomgeneric/g_game.c:1296` | `void G_ScreenShot (void)` |
| `G_SecretExitLevel` | function | `progs/doomgeneric/g_game.c:1335` | `void G_SecretExitLevel (void)` |
| `G_Ticker` | function | `progs/doomgeneric/g_game.c:854` | `void G_Ticker (void)` |
| `G_TimeDemo` | function | `progs/doomgeneric/g_game.c:2215` | `void G_TimeDemo (char* name)` |
| `G_VanillaVersionCode` | function | `progs/doomgeneric/g_game.c:2040` | `int G_VanillaVersionCode(void)` |
| `G_WorldDone` | function | `progs/doomgeneric/g_game.c:1494` | `void G_WorldDone (void)` |
| `G_WriteDemoTiccmd` | function | `progs/doomgeneric/g_game.c:1956` | `void G_WriteDemoTiccmd (ticcmd_t* cmd)` |
| `IncreaseDemoBuffer` | function | `progs/doomgeneric/g_game.c:1926` | `static void IncreaseDemoBuffer(void)` |
| `MAXPLMOVE` | macro | `progs/doomgeneric/g_game.c:152` | `#define MAXPLMOVE` |
| `MAX_JOY_BUTTONS` | macro | `progs/doomgeneric/g_game.c:196` | `#define MAX_JOY_BUTTONS` |
| `NUMKEYS` | macro | `progs/doomgeneric/g_game.c:195` | `#define NUMKEYS` |
| `P_SpawnPlayer` | function | `progs/doomgeneric/g_game.c:1113` | `void P_SpawnPlayer (mapthing_t* mthing);` |
| `R_ExecuteSetViewSize` | function | `progs/doomgeneric/g_game.c:1535` | `void R_ExecuteSetViewSize (void);` |
| `SAVEGAMESIZE` | macro | `progs/doomgeneric/g_game.c:76` | `#define SAVEGAMESIZE` |
| `SLOWTURNTICS` | macro | `progs/doomgeneric/g_game.c:193` | `#define SLOWTURNTICS` |
| `SetJoyButtons` | function | `progs/doomgeneric/g_game.c:675` | `static void SetJoyButtons(unsigned int buttons_mask)` |
| `SetMouseButtons` | function | `progs/doomgeneric/g_game.c:703` | `static void SetMouseButtons(unsigned int buttons_mask)` |
| `TURBOTHRESHOLD` | macro | `progs/doomgeneric/g_game.c:154` | `#define TURBOTHRESHOLD` |
| `VERSIONSIZE` | macro | `progs/doomgeneric/g_game.c:1545` | `#define VERSIONSIZE` |
| `WeaponSelectable` | function | `progs/doomgeneric/g_game.c:244` | `static boolean WeaponSelectable(weapontype_t weapon)` |
| `pagename` | variable | `progs/doomgeneric/g_game.c:1326` | `extern char* pagename;` |
| `player_names` | variable | `progs/doomgeneric/g_game.c:939` | `extern char *player_names[4];` |
| `setsizeneeded` | variable | `progs/doomgeneric/g_game.c:1534` | `extern boolean setsizeneeded;` |
| `G_BeginRecording` | function | `progs/doomgeneric/g_game.h:54` | `void G_BeginRecording (void);` |
| `G_BuildTiccmd` | function | `progs/doomgeneric/g_game.h:67` | `void G_BuildTiccmd (ticcmd_t *cmd, int maketic);` |
| `G_DeathMatchSpawnPlayer` | function | `progs/doomgeneric/g_game.h:31` | `void G_DeathMatchSpawnPlayer (int playernum);` |
| `G_DeferedInitNew` | function | `progs/doomgeneric/g_game.h:38` | `void G_DeferedInitNew (skill_t skill, int episode, int map);` |
| `G_DeferedPlayDemo` | function | `progs/doomgeneric/g_game.h:40` | `void G_DeferedPlayDemo (char* demo);` |
| `G_DoLoadGame` | function | `progs/doomgeneric/g_game.h:46` | `void G_DoLoadGame (void);` |
| `G_DrawMouseSpeedBox` | function | `progs/doomgeneric/g_game.h:74` | `void G_DrawMouseSpeedBox(void);` |
| `G_ExitLevel` | function | `progs/doomgeneric/g_game.h:60` | `void G_ExitLevel (void);` |
| `G_InitNew` | function | `progs/doomgeneric/g_game.h:33` | `void G_InitNew (skill_t skill, int episode, int map);` |
| `G_LoadGame` | function | `progs/doomgeneric/g_game.h:44` | `void G_LoadGame (char* name);` |
| `G_PlayDemo` | function | `progs/doomgeneric/g_game.h:56` | `void G_PlayDemo (char* name);` |
| `G_RecordDemo` | function | `progs/doomgeneric/g_game.h:52` | `void G_RecordDemo (char* name);` |
| `G_SaveGame` | function | `progs/doomgeneric/g_game.h:49` | `void G_SaveGame (int slot, char* description);` |
| `G_ScreenShot` | function | `progs/doomgeneric/g_game.h:72` | `void G_ScreenShot (void);` |
| `G_SecretExitLevel` | function | `progs/doomgeneric/g_game.h:61` | `void G_SecretExitLevel (void);` |
| `G_Ticker` | function | `progs/doomgeneric/g_game.h:69` | `void G_Ticker (void);` |
| `G_TimeDemo` | function | `progs/doomgeneric/g_game.h:57` | `void G_TimeDemo (char* name);` |
| `G_VanillaVersionCode` | function | `progs/doomgeneric/g_game.h:75` | `int G_VanillaVersionCode(void);` |
| `G_WorldDone` | function | `progs/doomgeneric/g_game.h:63` | `void G_WorldDone (void);` |
| `__G_GAME__` | macro | `progs/doomgeneric/g_game.h:21` | `#define __G_GAME__` |
| `vanilla_demo_limit` | variable | `progs/doomgeneric/g_game.h:78` | `extern int vanilla_demo_limit;` |
| `vanilla_savegame_limit` | variable | `progs/doomgeneric/g_game.h:77` | `extern int vanilla_savegame_limit;` |
| `FreeDMXConfig` | function | `progs/doomgeneric/gusconf.c:165` | `static void FreeDMXConfig(gus_config_t *config)` |
| `GUS_WriteConfig` | function | `progs/doomgeneric/gusconf.c:244` | `boolean GUS_WriteConfig(char *path)` |
| `MAX_INSTRUMENTS` | macro | `progs/doomgeneric/gusconf.c:32` | `#define MAX_INSTRUMENTS` |
| `MappingIndex` | function | `progs/doomgeneric/gusconf.c:43` | `static unsigned int MappingIndex(void)` |
| `ParseDMXConfig` | function | `progs/doomgeneric/gusconf.c:129` | `static void ParseDMXConfig(char *dmxconf, gus_config_t *config)` |
| `ParseLine` | function | `progs/doomgeneric/gusconf.c:108` | `static void ParseLine(gus_config_t *config, char *line)` |
| `ReadDMXConfig` | function | `progs/doomgeneric/gusconf.c:175` | `static char *ReadDMXConfig(void)` |
| `SplitLine` | function | `progs/doomgeneric/gusconf.c:61` | `static int SplitLine(char *line, char **fields, unsigned int max_fields)` |
| `WriteTimidityConfig` | function | `progs/doomgeneric/gusconf.c:197` | `static boolean WriteTimidityConfig(char *path, gus_config_t *config)` |
| `gus_config_t` | struct | `progs/doomgeneric/gusconf.c:34` | `` |
| `__GUSCONF_H__` | macro | `progs/doomgeneric/gusconf.h:19` | `#define __GUSCONF_H__` |
| `gus_patch_path` | variable | `progs/doomgeneric/gusconf.h:23` | `extern char *gus_patch_path;` |
| `gus_ram_kb` | variable | `progs/doomgeneric/gusconf.h:24` | `extern unsigned int gus_ram_kb;` |
| `HUlib_addCharToTextLine` | function | `progs/doomgeneric/hu_lib.c:63` | `boolean HUlib_addCharToTextLine ( hu_textline_t*	t,   char			ch )` |
| `HUlib_addLineToSText` | function | `progs/doomgeneric/hu_lib.c:192` | `void HUlib_addLineToSText(hu_stext_t* s)` |
| `HUlib_addMessageToSText` | function | `progs/doomgeneric/hu_lib.c:209` | `void HUlib_addMessageToSText ( hu_stext_t*	s,   char*		prefix,   char*		msg )` |
| `HUlib_addPrefixToIText` | function | `progs/doomgeneric/hu_lib.c:298` | `void HUlib_addPrefixToIText ( hu_itext_t*	it,   char*		str )` |
| `HUlib_clearTextLine` | function | `progs/doomgeneric/hu_lib.c:40` | `void HUlib_clearTextLine(hu_textline_t* t)` |
| `HUlib_delCharFromIText` | function | `progs/doomgeneric/hu_lib.c:278` | `void HUlib_delCharFromIText(hu_itext_t* it)` |
| `HUlib_delCharFromTextLine` | function | `progs/doomgeneric/hu_lib.c:80` | `boolean HUlib_delCharFromTextLine(hu_textline_t* t)` |
| `HUlib_drawIText` | function | `progs/doomgeneric/hu_lib.c:329` | `void HUlib_drawIText(hu_itext_t* it)` |
| `HUlib_drawSText` | function | `progs/doomgeneric/hu_lib.c:223` | `void HUlib_drawSText(hu_stext_t* s)` |
| `HUlib_drawTextLine` | function | `progs/doomgeneric/hu_lib.c:94` | `void HUlib_drawTextLine ( hu_textline_t*	l,   boolean		drawcursor )` |
| `HUlib_eraseIText` | function | `progs/doomgeneric/hu_lib.c:340` | `void HUlib_eraseIText(hu_itext_t* it)` |
| `HUlib_eraseLineFromIText` | function | `progs/doomgeneric/hu_lib.c:284` | `void HUlib_eraseLineFromIText(hu_itext_t* it)` |
| `HUlib_eraseSText` | function | `progs/doomgeneric/hu_lib.c:246` | `void HUlib_eraseSText(hu_stext_t* s)` |
| `HUlib_eraseTextLine` | function | `progs/doomgeneric/hu_lib.c:137` | `void HUlib_eraseTextLine(hu_textline_t* l)` |
| `HUlib_init` | function | `progs/doomgeneric/hu_lib.c:36` | `void HUlib_init(void)` |
| `HUlib_initIText` | function | `progs/doomgeneric/hu_lib.c:262` | `void HUlib_initIText ( hu_itext_t*	it,   int		x,   int		y,   patch_t**	font,   int		startchar,   ...` |
| `HUlib_initSText` | function | `progs/doomgeneric/hu_lib.c:169` | `void HUlib_initSText ( hu_stext_t*	s,   int		x,   int		y,   int		h,   patch_t**	font,   int		star...` |
| `HUlib_initTextLine` | function | `progs/doomgeneric/hu_lib.c:48` | `void HUlib_initTextLine ( hu_textline_t*	t,   int			x,   int			y,   patch_t**		f,   int			sc )` |
| `HUlib_keyInIText` | function | `progs/doomgeneric/hu_lib.c:310` | `boolean HUlib_keyInIText ( hu_itext_t*	it,   unsigned char ch )` |
| `HUlib_resetIText` | function | `progs/doomgeneric/hu_lib.c:291` | `void HUlib_resetIText(hu_itext_t* it)` |
| `automapactive` | variable | `progs/doomgeneric/hu_lib.c:34` | `extern boolean automapactive;` |
| `noterased` | macro | `progs/doomgeneric/hu_lib.c:32` | `#define noterased` |
| `HU_CHARERASE` | macro | `progs/doomgeneric/hu_lib.h:25` | `#define HU_CHARERASE` |
| `HU_MAXLINELENGTH` | macro | `progs/doomgeneric/hu_lib.h:28` | `#define HU_MAXLINELENGTH` |
| `HU_MAXLINES` | macro | `progs/doomgeneric/hu_lib.h:27` | `#define HU_MAXLINES` |
| `HUlib_addLineToSText` | function | `progs/doomgeneric/hu_lib.h:131` | `void HUlib_addLineToSText(hu_stext_t* s);` |
| `HUlib_addMessageToSText` | function | `progs/doomgeneric/hu_lib.h:135` | `void HUlib_addMessageToSText ( hu_stext_t* s, char* prefix, char* msg );` |
| `HUlib_addPrefixToIText` | function | `progs/doomgeneric/hu_lib.h:167` | `void HUlib_addPrefixToIText ( hu_itext_t* it, char* str );` |
| `HUlib_clearTextLine` | function | `progs/doomgeneric/hu_lib.h:98` | `void HUlib_clearTextLine(hu_textline_t *t);` |
| `HUlib_delCharFromIText` | function | `progs/doomgeneric/hu_lib.h:157` | `void HUlib_delCharFromIText(hu_itext_t* it);` |
| `HUlib_drawIText` | function | `progs/doomgeneric/hu_lib.h:177` | `void HUlib_drawIText(hu_itext_t* it);` |
| `HUlib_drawSText` | function | `progs/doomgeneric/hu_lib.h:141` | `void HUlib_drawSText(hu_stext_t* s);` |
| `HUlib_drawTextLine` | function | `progs/doomgeneric/hu_lib.h:109` | `void HUlib_drawTextLine(hu_textline_t *l, boolean drawcursor);` |
| `HUlib_eraseIText` | function | `progs/doomgeneric/hu_lib.h:180` | `void HUlib_eraseIText(hu_itext_t* it);` |
| `HUlib_eraseLineFromIText` | function | `progs/doomgeneric/hu_lib.h:160` | `void HUlib_eraseLineFromIText(hu_itext_t* it);` |
| `HUlib_eraseSText` | function | `progs/doomgeneric/hu_lib.h:144` | `void HUlib_eraseSText(hu_stext_t* s);` |
| `HUlib_eraseTextLine` | function | `progs/doomgeneric/hu_lib.h:112` | `void HUlib_eraseTextLine(hu_textline_t *l);` |
| `HUlib_init` | function | `progs/doomgeneric/hu_lib.h:91` | `void HUlib_init(void);` |
| `HUlib_initIText` | function | `progs/doomgeneric/hu_lib.h:148` | `void HUlib_initIText ( hu_itext_t* it, int x, int y, patch_t** font, int startchar, boolean* on );` |
| `HUlib_initSText` | function | `progs/doomgeneric/hu_lib.h:121` | `void HUlib_initSText ( hu_stext_t* s, int x, int y, int h, patch_t** font, int startchar, boolean* on );` |
| `HUlib_initTextLine` | function | `progs/doomgeneric/hu_lib.h:100` | `void HUlib_initTextLine(hu_textline_t *t, int x, int y, patch_t **f, int sc);` |
| `HUlib_resetIText` | function | `progs/doomgeneric/hu_lib.h:163` | `void HUlib_resetIText(hu_itext_t* it);` |
| `__HULIB__` | macro | `progs/doomgeneric/hu_lib.h:19` | `#define __HULIB__` |
| `hu_itext_t` | struct | `progs/doomgeneric/hu_lib.h:72` | `` |
| `hu_stext_t` | struct | `progs/doomgeneric/hu_lib.h:56` | `` |
| `hu_textline_t` | struct | `progs/doomgeneric/hu_lib.h:36` | `` |
| `HU_Drawer` | function | `progs/doomgeneric/hu_stuff.c:383` | `void HU_Drawer(void)` |
| `HU_Erase` | function | `progs/doomgeneric/hu_stuff.c:393` | `void HU_Erase(void)` |
| `HU_INPUTHEIGHT` | macro | `progs/doomgeneric/hu_stuff.c:60` | `#define HU_INPUTHEIGHT` |
| `HU_INPUTTOGGLE` | macro | `progs/doomgeneric/hu_stuff.c:56` | `#define HU_INPUTTOGGLE` |
| `HU_INPUTWIDTH` | macro | `progs/doomgeneric/hu_stuff.c:59` | `#define HU_INPUTWIDTH` |
| `HU_INPUTX` | macro | `progs/doomgeneric/hu_stuff.c:57` | `#define HU_INPUTX` |
| `HU_INPUTY` | macro | `progs/doomgeneric/hu_stuff.c:58` | `#define HU_INPUTY` |
| `HU_Init` | function | `progs/doomgeneric/hu_stuff.c:286` | `void HU_Init(void)` |
| `HU_Responder` | function | `progs/doomgeneric/hu_stuff.c:512` | `boolean HU_Responder(event_t *ev)` |
| `HU_Start` | function | `progs/doomgeneric/hu_stuff.c:308` | `void HU_Start(void)` |
| `HU_Stop` | function | `progs/doomgeneric/hu_stuff.c:303` | `void HU_Stop(void)` |
| `HU_TITLE` | macro | `progs/doomgeneric/hu_stuff.c:47` | `#define HU_TITLE` |
| `HU_TITLE2` | macro | `progs/doomgeneric/hu_stuff.c:48` | `#define HU_TITLE2` |
| `HU_TITLEHEIGHT` | macro | `progs/doomgeneric/hu_stuff.c:52` | `#define HU_TITLEHEIGHT` |
| `HU_TITLEP` | macro | `progs/doomgeneric/hu_stuff.c:49` | `#define HU_TITLEP` |
| `HU_TITLET` | macro | `progs/doomgeneric/hu_stuff.c:50` | `#define HU_TITLET` |
| `HU_TITLEX` | macro | `progs/doomgeneric/hu_stuff.c:53` | `#define HU_TITLEX` |
| `HU_TITLEY` | macro | `progs/doomgeneric/hu_stuff.c:54` | `#define HU_TITLEY` |
| `HU_TITLE_CHEX` | macro | `progs/doomgeneric/hu_stuff.c:51` | `#define HU_TITLE_CHEX` |
| `HU_Ticker` | function | `progs/doomgeneric/hu_stuff.c:402` | `void HU_Ticker(void)` |
| `HU_dequeueChatChar` | function | `progs/doomgeneric/hu_stuff.c:495` | `char HU_dequeueChatChar(void)` |
| `HU_queueChatChar` | function | `progs/doomgeneric/hu_stuff.c:482` | `void HU_queueChatChar(char c)` |
| `QUEUESIZE` | macro | `progs/doomgeneric/hu_stuff.c:475` | `#define QUEUESIZE` |
| `showMessages` | variable | `progs/doomgeneric/hu_stuff.c:103` | `extern int showMessages;` |
| `HU_BROADCAST` | macro | `progs/doomgeneric/hu_stuff.h:33` | `#define HU_BROADCAST` |
| `HU_Drawer` | function | `progs/doomgeneric/hu_stuff.h:52` | `void HU_Drawer(void);` |
| `HU_Erase` | function | `progs/doomgeneric/hu_stuff.h:54` | `void HU_Erase(void);` |
| `HU_FONTEND` | macro | `progs/doomgeneric/hu_stuff.h:28` | `#define HU_FONTEND` |
| `HU_FONTSIZE` | macro | `progs/doomgeneric/hu_stuff.h:31` | `#define HU_FONTSIZE` |
| `HU_FONTSTART` | macro | `progs/doomgeneric/hu_stuff.h:27` | `#define HU_FONTSTART` |
| `HU_Init` | function | `progs/doomgeneric/hu_stuff.h:46` | `void HU_Init(void);` |
| `HU_MSGHEIGHT` | macro | `progs/doomgeneric/hu_stuff.h:38` | `#define HU_MSGHEIGHT` |
| `HU_MSGTIMEOUT` | macro | `progs/doomgeneric/hu_stuff.h:40` | `#define HU_MSGTIMEOUT` |
| `HU_MSGWIDTH` | macro | `progs/doomgeneric/hu_stuff.h:37` | `#define HU_MSGWIDTH` |
| `HU_MSGX` | macro | `progs/doomgeneric/hu_stuff.h:35` | `#define HU_MSGX` |
| `HU_MSGY` | macro | `progs/doomgeneric/hu_stuff.h:36` | `#define HU_MSGY` |
| `HU_Start` | function | `progs/doomgeneric/hu_stuff.h:47` | `void HU_Start(void);` |
| `HU_Ticker` | function | `progs/doomgeneric/hu_stuff.h:51` | `void HU_Ticker(void);` |
| `HU_dequeueChatChar` | function | `progs/doomgeneric/hu_stuff.h:53` | `char HU_dequeueChatChar(void);` |
| `__HU_STUFF_H__` | macro | `progs/doomgeneric/hu_stuff.h:19` | `#define __HU_STUFF_H__` |
| `chat_macros` | variable | `progs/doomgeneric/hu_stuff.h:56` | `extern char *chat_macros[10];` |
| `I_CDMusFirstTrack` | function | `progs/doomgeneric/i_cdmus.c:169` | `int I_CDMusFirstTrack(void)` |
| `I_CDMusInit` | function | `progs/doomgeneric/i_cdmus.c:38` | `int I_CDMusInit(void)` |
| `I_CDMusLastTrack` | function | `progs/doomgeneric/i_cdmus.c:202` | `int I_CDMusLastTrack(void)` |
| `I_CDMusPlay` | function | `progs/doomgeneric/i_cdmus.c:107` | `int I_CDMusPlay(int track)` |
| `I_CDMusPrintStartup` | function | `progs/doomgeneric/i_cdmus.c:92` | `void I_CDMusPrintStartup(void)` |
| `I_CDMusResume` | function | `progs/doomgeneric/i_cdmus.c:145` | `int I_CDMusResume(void)` |
| `I_CDMusSetVolume` | function | `progs/doomgeneric/i_cdmus.c:160` | `int I_CDMusSetVolume(int volume)` |
| `I_CDMusStop` | function | `progs/doomgeneric/i_cdmus.c:130` | `int I_CDMusStop(void)` |
| `I_CDMusTrackLength` | function | `progs/doomgeneric/i_cdmus.c:219` | `int I_CDMusTrackLength(int track_num)` |
| `CDERR_BADDRIVE` | macro | `progs/doomgeneric/i_cdmus.h:24` | `#define CDERR_BADDRIVE` |
| `CDERR_BADTRACK` | macro | `progs/doomgeneric/i_cdmus.h:25` | `#define CDERR_BADTRACK` |
| `CDERR_DEVREQBASE` | macro | `progs/doomgeneric/i_cdmus.h:27` | `#define CDERR_DEVREQBASE` |
| `CDERR_IOCTLBUFFMEM` | macro | `progs/doomgeneric/i_cdmus.h:26` | `#define CDERR_IOCTLBUFFMEM` |
| `CDERR_NOAUDIOSUPPORT` | macro | `progs/doomgeneric/i_cdmus.h:22` | `#define CDERR_NOAUDIOSUPPORT` |
| `CDERR_NOAUDIOTRACKS` | macro | `progs/doomgeneric/i_cdmus.h:23` | `#define CDERR_NOAUDIOTRACKS` |
| `CDERR_NOTINSTALLED` | macro | `progs/doomgeneric/i_cdmus.h:21` | `#define CDERR_NOTINSTALLED` |
| `I_CDMusFirstTrack` | function | `progs/doomgeneric/i_cdmus.h:37` | `int I_CDMusFirstTrack(void);` |
| `I_CDMusInit` | function | `progs/doomgeneric/i_cdmus.h:31` | `int I_CDMusInit(void);` |
| `I_CDMusLastTrack` | function | `progs/doomgeneric/i_cdmus.h:38` | `int I_CDMusLastTrack(void);` |
| `I_CDMusPlay` | function | `progs/doomgeneric/i_cdmus.h:33` | `int I_CDMusPlay(int track);` |
| `I_CDMusPrintStartup` | function | `progs/doomgeneric/i_cdmus.h:32` | `void I_CDMusPrintStartup(void);` |
| `I_CDMusResume` | function | `progs/doomgeneric/i_cdmus.h:35` | `int I_CDMusResume(void);` |
| `I_CDMusSetVolume` | function | `progs/doomgeneric/i_cdmus.h:36` | `int I_CDMusSetVolume(int volume);` |
| `I_CDMusStop` | function | `progs/doomgeneric/i_cdmus.h:34` | `int I_CDMusStop(void);` |
| `I_CDMusTrackLength` | function | `progs/doomgeneric/i_cdmus.h:39` | `int I_CDMusTrackLength(int track);` |
| `__ICDMUS__` | macro | `progs/doomgeneric/i_cdmus.h:19` | `#define __ICDMUS__` |
| `cd_Error` | variable | `progs/doomgeneric/i_cdmus.h:29` | `extern int cd_Error;` |
| `ENDOOM_H` | macro | `progs/doomgeneric/i_endoom.c:30` | `#define ENDOOM_H` |
| `ENDOOM_W` | macro | `progs/doomgeneric/i_endoom.c:29` | `#define ENDOOM_W` |
| `I_Endoom` | function | `progs/doomgeneric/i_endoom.c:36` | `void I_Endoom(byte *endoom_data)` |
| `I_Endoom` | function | `progs/doomgeneric/i_endoom.h:26` | `void I_Endoom(byte *data);` |
| `__I_ENDOOM__` | macro | `progs/doomgeneric/i_endoom.h:21` | `#define __I_ENDOOM__` |
| `GetTypedChar` | function | `progs/doomgeneric/i_input.c:242` | `static unsigned char GetTypedChar(unsigned char key)` |
| `I_GetEvent` | function | `progs/doomgeneric/i_input.c:279` | `void I_GetEvent(void)` |
| `I_InitInput` | function | `progs/doomgeneric/i_input.c:338` | `void I_InitInput(void)` |
| `TranslateKey` | function | `progs/doomgeneric/i_input.c:225` | `static unsigned char TranslateKey(unsigned char key)` |
| `UpdateShiftStatus` | function | `progs/doomgeneric/i_input.c:263` | `static void UpdateShiftStatus(int pressed, unsigned char key)` |
| `DEAD_ZONE` | macro | `progs/doomgeneric/i_joystick.c:38` | `#define DEAD_ZONE` |
| `GetAxisState` | function | `progs/doomgeneric/i_joystick.c:248` | `static int GetAxisState(int axis, int invert)` |
| `GetButtonsState` | function | `progs/doomgeneric/i_joystick.c:228` | `static int GetButtonsState(void)` |
| `I_BindJoystickVariables` | function | `progs/doomgeneric/i_joystick.c:339` | `void I_BindJoystickVariables(void)` |
| `I_InitJoystick` | function | `progs/doomgeneric/i_joystick.c:115` | `void I_InitJoystick(void)` |
| `I_ShutdownJoystick` | function | `progs/doomgeneric/i_joystick.c:77` | `void I_ShutdownJoystick(void)` |
| `I_UpdateJoystick` | function | `progs/doomgeneric/i_joystick.c:321` | `void I_UpdateJoystick(void)` |
| `IsAxisButton` | function | `progs/doomgeneric/i_joystick.c:171` | `static boolean IsAxisButton(int physbutton)` |
| `IsValidAxis` | function | `progs/doomgeneric/i_joystick.c:90` | `static boolean IsValidAxis(int axis)` |
| `ReadButtonState` | function | `progs/doomgeneric/i_joystick.c:203` | `static int ReadButtonState(int vbutton)` |
| `BUTTON_AXIS` | macro | `progs/doomgeneric/i_joystick.h:33` | `#define BUTTON_AXIS` |
| `BUTTON_AXIS_NEG` | macro | `progs/doomgeneric/i_joystick.h:39` | `#define BUTTON_AXIS_NEG(axis)` |
| `BUTTON_AXIS_POS` | macro | `progs/doomgeneric/i_joystick.h:40` | `#define BUTTON_AXIS_POS(axis)` |
| `CREATE_BUTTON_AXIS` | macro | `progs/doomgeneric/i_joystick.h:43` | `#define CREATE_BUTTON_AXIS(neg, pos)` |
| `CREATE_HAT_AXIS` | macro | `progs/doomgeneric/i_joystick.h:57` | `#define CREATE_HAT_AXIS(hat, direction)` |
| `HAT_AXIS` | macro | `progs/doomgeneric/i_joystick.h:48` | `#define HAT_AXIS` |
| `HAT_AXIS_DIRECTION` | macro | `progs/doomgeneric/i_joystick.h:55` | `#define HAT_AXIS_DIRECTION(axis)` |
| `HAT_AXIS_HAT` | macro | `progs/doomgeneric/i_joystick.h:53` | `#define HAT_AXIS_HAT(axis)` |
| `HAT_AXIS_HORIZONTAL` | macro | `progs/doomgeneric/i_joystick.h:60` | `#define HAT_AXIS_HORIZONTAL` |
| `HAT_AXIS_VERTICAL` | macro | `progs/doomgeneric/i_joystick.h:61` | `#define HAT_AXIS_VERTICAL` |
| `IS_BUTTON_AXIS` | macro | `progs/doomgeneric/i_joystick.h:36` | `#define IS_BUTTON_AXIS(axis)` |
| `IS_HAT_AXIS` | macro | `progs/doomgeneric/i_joystick.h:50` | `#define IS_HAT_AXIS(axis)` |
| `I_BindJoystickVariables` | function | `progs/doomgeneric/i_joystick.h:67` | `void I_BindJoystickVariables(void);` |
| `I_InitJoystick` | function | `progs/doomgeneric/i_joystick.h:63` | `void I_InitJoystick(void);` |
| `I_ShutdownJoystick` | function | `progs/doomgeneric/i_joystick.h:64` | `void I_ShutdownJoystick(void);` |
| `I_UpdateJoystick` | function | `progs/doomgeneric/i_joystick.h:65` | `void I_UpdateJoystick(void);` |
| `NUM_VIRTUAL_BUTTONS` | macro | `progs/doomgeneric/i_joystick.h:25` | `#define NUM_VIRTUAL_BUTTONS` |
| `__I_JOYSTICK__` | macro | `progs/doomgeneric/i_joystick.h:20` | `#define __I_JOYSTICK__` |
| `D_DoomMain` | function | `progs/doomgeneric/i_main.c:33` | `void D_DoomMain (void);` |
| `M_FindResponseFile` | function | `progs/doomgeneric/i_main.c:35` | `void M_FindResponseFile(void);` |
| `dg_Create` | function | `progs/doomgeneric/i_main.c:37` | `void dg_Create();` |
| `main` | function | `progs/doomgeneric/i_main.c:40` | `int main(int argc, char **argv)` |
| `DOOM_PCM_DRUM_SMP` | macro | `progs/doomgeneric/i_minios_sound.c:125` | `#define DOOM_PCM_DRUM_SMP` |
| `DOOM_PCM_RATE` | macro | `progs/doomgeneric/i_minios_sound.c:55` | `#define DOOM_PCM_RATE` |
| `DOOM_PCM_VOL` | macro | `progs/doomgeneric/i_minios_sound.c:56` | `#define DOOM_PCM_VOL` |
| `MUS_ARP_MAX` | macro | `progs/doomgeneric/i_minios_sound.c:123` | `#define MUS_ARP_MAX` |
| `MUS_ARP_SLOT_MS` | macro | `progs/doomgeneric/i_minios_sound.c:120` | `#define MUS_ARP_SLOT_MS` |
| `MUS_BASS_HOLD_MS` | macro | `progs/doomgeneric/i_minios_sound.c:121` | `#define MUS_BASS_HOLD_MS` |
| `MUS_BASS_LINE_MIDI` | macro | `progs/doomgeneric/i_minios_sound.c:122` | `#define MUS_BASS_LINE_MIDI` |
| `MUS_Init` | function | `progs/doomgeneric/i_minios_sound.c:410` | `static boolean MUS_Init(void)` |
| `MUS_MusicIsPlaying` | function | `progs/doomgeneric/i_minios_sound.c:474` | `static boolean MUS_MusicIsPlaying(void)` |
| `MUS_PERCUSSION_CHAN` | macro | `progs/doomgeneric/i_minios_sound.c:119` | `#define MUS_PERCUSSION_CHAN` |
| `MUS_Pause` | function | `progs/doomgeneric/i_minios_sound.c:424` | `static void MUS_Pause(void)` |
| `MUS_PlaySong` | function | `progs/doomgeneric/i_minios_sound.c:448` | `static void MUS_PlaySong(void *handle, boolean looping)` |
| `MUS_Poll` | function | `progs/doomgeneric/i_minios_sound.c:478` | `static void MUS_Poll(void)` |
| `MUS_RegisterSong` | function | `progs/doomgeneric/i_minios_sound.c:427` | `static void *MUS_RegisterSong(void *data, int len)` |
| `MUS_Resume` | function | `progs/doomgeneric/i_minios_sound.c:425` | `static void MUS_Resume(void)` |
| `MUS_SetMusicVolume` | function | `progs/doomgeneric/i_minios_sound.c:422` | `static void MUS_SetMusicVolume(int volume)` |
| `MUS_Shutdown` | function | `progs/doomgeneric/i_minios_sound.c:415` | `static void MUS_Shutdown(void)` |
| `MUS_StopSong` | function | `progs/doomgeneric/i_minios_sound.c:469` | `static void MUS_StopSong(void)` |
| `MUS_TICKS_PER_SEC` | macro | `progs/doomgeneric/i_minios_sound.c:118` | `#define MUS_TICKS_PER_SEC` |
| `MUS_UnRegisterSong` | function | `progs/doomgeneric/i_minios_sound.c:442` | `static void MUS_UnRegisterSong(void *handle)` |
| `PCSPK_CHANNELS` | macro | `progs/doomgeneric/i_minios_sound.c:12` | `#define PCSPK_CHANNELS` |
| `PCSPK_CacheSounds` | function | `progs/doomgeneric/i_minios_sound.c:653` | `static void PCSPK_CacheSounds(sfxinfo_t *s, int n)` |
| `PCSPK_GetSfxLumpNum` | function | `progs/doomgeneric/i_minios_sound.c:529` | `static int PCSPK_GetSfxLumpNum(sfxinfo_t *sfx)` |
| `PCSPK_Init` | function | `progs/doomgeneric/i_minios_sound.c:512` | `static boolean PCSPK_Init(boolean use_sfx_prefix)` |
| `PCSPK_Shutdown` | function | `progs/doomgeneric/i_minios_sound.c:519` | `static void PCSPK_Shutdown(void)` |
| `PCSPK_SoundIsPlaying` | function | `progs/doomgeneric/i_minios_sound.c:647` | `static boolean PCSPK_SoundIsPlaying(int channel)` |
| `PCSPK_StartSound` | function | `progs/doomgeneric/i_minios_sound.c:591` | `static int PCSPK_StartSound(sfxinfo_t *sfx, int channel, int vol, int sep)` |
| `PCSPK_StopSound` | function | `progs/doomgeneric/i_minios_sound.c:641` | `static void PCSPK_StopSound(int channel)` |
| `PCSPK_TICK_MS` | macro | `progs/doomgeneric/i_minios_sound.c:13` | `#define PCSPK_TICK_MS` |
| `PCSPK_Update` | function | `progs/doomgeneric/i_minios_sound.c:549` | `static void PCSPK_Update(void)` |
| `PCSPK_UpdateSoundParams` | function | `progs/doomgeneric/i_minios_sound.c:587` | `static void PCSPK_UpdateSoundParams(int ch, int v, int s)` |
| `audio_close` | function | `progs/doomgeneric/i_minios_sound.c:92` | `static void audio_close(void)` |
| `audio_ensure` | function | `progs/doomgeneric/i_minios_sound.c:68` | `static void audio_ensure(void)` |
| `audio_pump` | function | `progs/doomgeneric/i_minios_sound.c:77` | `static void audio_pump(void)` |
| `audio_tone` | function | `progs/doomgeneric/i_minios_sound.c:85` | `static void audio_tone(unsigned freq)` |
| `free_channel` | function | `progs/doomgeneric/i_minios_sound.c:540` | `static void free_channel(int i)` |
| `mus_advance` | function | `progs/doomgeneric/i_minios_sound.c:288` | `static void mus_advance(mus_player_t *m, unsigned long ms)` |
| `mus_advance_pcm` | function | `progs/doomgeneric/i_minios_sound.c:369` | `static void mus_advance_pcm(mus_player_t *m)` |
| `mus_build_chord` | function | `progs/doomgeneric/i_minios_sound.c:236` | `static void mus_build_chord(mus_player_t *m)` |
| `mus_hold_tone` | function | `progs/doomgeneric/i_minios_sound.c:261` | `static void mus_hold_tone(unsigned freq, unsigned long ms)` |
| `mus_next_block` | function | `progs/doomgeneric/i_minios_sound.c:183` | `static int mus_next_block(mus_player_t *m, unsigned long *out)` |
| `mus_note_cmp` | function | `progs/doomgeneric/i_minios_sound.c:228` | `static int mus_note_cmp(const void *a, const void *b)` |
| `mus_play_chord` | function | `progs/doomgeneric/i_minios_sound.c:274` | `static void mus_play_chord(mus_player_t *m)` |
| `mus_player_t` | struct | `progs/doomgeneric/i_minios_sound.c:146` | `` |
| `mus_read_varlen` | function | `progs/doomgeneric/i_minios_sound.c:169` | `static int mus_read_varlen(mus_player_t *m, unsigned long *out)` |
| `mus_render_pcm` | function | `progs/doomgeneric/i_minios_sound.c:320` | `static void mus_render_pcm(mus_player_t *m, unsigned char *out, unsigned n)` |
| `mus_render_push` | function | `progs/doomgeneric/i_minios_sound.c:359` | `static void mus_render_push(mus_player_t *m, unsigned n)` |
| `muted` | function | `progs/doomgeneric/i_minios_sound.c:51` | `* pcm2 while sfx stay muted (effect tones ruined the melody);` |
| `pcspk_channel_t` | struct | `progs/doomgeneric/i_minios_sound.c:17` | `` |
| `sys_pcm2_close` | function | `progs/doomgeneric/i_minios_sound.c:44` | `static void sys_pcm2_close(void)` |
| `sys_pcm2_open` | function | `progs/doomgeneric/i_minios_sound.c:38` | `static long sys_pcm2_open(long flags)` |
| `sys_pcm2_write` | function | `progs/doomgeneric/i_minios_sound.c:41` | `static long sys_pcm2_write(const void *buf, long len)` |
| `sys_time` | function | `progs/doomgeneric/i_minios_sound.c:35` | `static long sys_time(void)` |
| `sys_tone_hw` | function | `progs/doomgeneric/i_minios_sound.c:32` | `static long sys_tone_hw(unsigned f)` |
| `DRAW_PIXEL2` | macro | `progs/doomgeneric/i_scale.c:1099` | `#define DRAW_PIXEL2` |
| `DRAW_PIXEL3` | macro | `progs/doomgeneric/i_scale.c:1194` | `#define DRAW_PIXEL3` |
| `DRAW_PIXEL4` | macro | `progs/doomgeneric/i_scale.c:1276` | `#define DRAW_PIXEL4` |
| `DRAW_PIXEL5` | macro | `progs/doomgeneric/i_scale.c:1387` | `#define DRAW_PIXEL5` |
| `FindNearestColor` | function | `progs/doomgeneric/i_scale.c:295` | `static int FindNearestColor(byte *palette, int r, int g, int b)` |
| `GenerateStretchTable` | function | `progs/doomgeneric/i_scale.c:332` | `static byte *GenerateStretchTable(byte *palette, int pct)` |
| `I_InitScale` | function | `progs/doomgeneric/i_scale.c:61` | `void I_InitScale(byte *_src_buffer, byte *_dest_buffer, int _dest_pitch)` |
| `I_InitSquashTable` | function | `progs/doomgeneric/i_scale.c:387` | `static void I_InitSquashTable(byte *palette)` |
| `I_InitStretchTables` | function | `progs/doomgeneric/i_scale.c:361` | `static void I_InitStretchTables(byte *palette)` |
| `I_ResetScaleTables` | function | `progs/doomgeneric/i_scale.c:404` | `void I_ResetScaleTables(byte *palette)` |
| `I_Scale1x` | function | `progs/doomgeneric/i_scale.c:75` | `static boolean I_Scale1x(int x1, int y1, int x2, int y2)` |
| `I_Scale2x` | function | `progs/doomgeneric/i_scale.c:105` | `static boolean I_Scale2x(int x1, int y1, int x2, int y2)` |
| `I_Scale3x` | function | `progs/doomgeneric/i_scale.c:146` | `static boolean I_Scale3x(int x1, int y1, int x2, int y2)` |
| `I_Scale4x` | function | `progs/doomgeneric/i_scale.c:191` | `static boolean I_Scale4x(int x1, int y1, int x2, int y2)` |
| `I_Scale5x` | function | `progs/doomgeneric/i_scale.c:240` | `static boolean I_Scale5x(int x1, int y1, int x2, int y2)` |
| `I_Squash1x` | function | `progs/doomgeneric/i_scale.c:1061` | `static boolean I_Squash1x(int x1, int y1, int x2, int y2)` |
| `I_Squash2x` | function | `progs/doomgeneric/i_scale.c:1160` | `static boolean I_Squash2x(int x1, int y1, int x2, int y2)` |
| `I_Squash3x` | function | `progs/doomgeneric/i_scale.c:1243` | `static boolean I_Squash3x(int x1, int y1, int x2, int y2)` |
| `I_Squash4x` | function | `progs/doomgeneric/i_scale.c:1354` | `static boolean I_Squash4x(int x1, int y1, int x2, int y2)` |
| `I_Squash5x` | function | `progs/doomgeneric/i_scale.c:1419` | `static boolean I_Squash5x(int x1, int y1, int x2, int y2)` |
| `I_Stretch1x` | function | `progs/doomgeneric/i_scale.c:450` | `static boolean I_Stretch1x(int x1, int y1, int x2, int y2)` |
| `I_Stretch2x` | function | `progs/doomgeneric/i_scale.c:539` | `static boolean I_Stretch2x(int x1, int y1, int x2, int y2)` |
| `I_Stretch3x` | function | `progs/doomgeneric/i_scale.c:654` | `static boolean I_Stretch3x(int x1, int y1, int x2, int y2)` |
| `I_Stretch4x` | function | `progs/doomgeneric/i_scale.c:795` | `static boolean I_Stretch4x(int x1, int y1, int x2, int y2)` |
| `I_Stretch5x` | function | `progs/doomgeneric/i_scale.c:942` | `static boolean I_Stretch5x(int x1, int y1, int x2, int y2)` |
| `WriteBlendedLine1x` | function | `progs/doomgeneric/i_scale.c:434` | `static inline void WriteBlendedLine1x(byte *dest, byte *src1, byte *src2,                        ...` |
| `WriteBlendedLine2x` | function | `progs/doomgeneric/i_scale.c:520` | `static inline void WriteBlendedLine2x(byte *dest, byte *src1, byte *src2,                        ...` |
| `WriteBlendedLine3x` | function | `progs/doomgeneric/i_scale.c:634` | `static inline void WriteBlendedLine3x(byte *dest, byte *src1, byte *src2,                        ...` |
| `WriteBlendedLine4x` | function | `progs/doomgeneric/i_scale.c:774` | `static inline void WriteBlendedLine4x(byte *dest, byte *src1, byte *src2,                        ...` |
| `WriteLine2x` | function | `progs/doomgeneric/i_scale.c:507` | `static inline void WriteLine2x(byte *dest, byte *src)` |
| `WriteLine3x` | function | `progs/doomgeneric/i_scale.c:620` | `static inline void WriteLine3x(byte *dest, byte *src)` |
| `WriteLine4x` | function | `progs/doomgeneric/i_scale.c:759` | `static inline void WriteLine4x(byte *dest, byte *src)` |
| `WriteLine5x` | function | `progs/doomgeneric/i_scale.c:924` | `static inline void WriteLine5x(byte *dest, byte *src)` |
| `WriteSquashedLine1x` | function | `progs/doomgeneric/i_scale.c:1030` | `static inline void WriteSquashedLine1x(byte *dest, byte *src)` |
| `WriteSquashedLine2x` | function | `progs/doomgeneric/i_scale.c:1102` | `static inline void WriteSquashedLine2x(byte *dest, byte *src)` |
| `WriteSquashedLine3x` | function | `progs/doomgeneric/i_scale.c:1197` | `static inline void WriteSquashedLine3x(byte *dest, byte *src)` |
| `WriteSquashedLine4x` | function | `progs/doomgeneric/i_scale.c:1279` | `static inline void WriteSquashedLine4x(byte *dest, byte *src)` |
| `WriteSquashedLine5x` | function | `progs/doomgeneric/i_scale.c:1390` | `static inline void WriteSquashedLine5x(byte *dest, byte *src)` |
| `inline` | macro | `progs/doomgeneric/i_scale.c:32` | `#define inline` |
| `I_InitScale` | function | `progs/doomgeneric/i_scale.h:25` | `void I_InitScale(byte *_src_buffer, byte *_dest_buffer, int _dest_pitch);` |
| `I_ResetScaleTables` | function | `progs/doomgeneric/i_scale.h:26` | `void I_ResetScaleTables(byte *palette);` |
| `__I_SCALE__` | macro | `progs/doomgeneric/i_scale.h:21` | `#define __I_SCALE__` |
| `mode_scale_1x` | variable | `progs/doomgeneric/i_scale.h:30` | `extern screen_mode_t mode_scale_1x;` |
| `mode_scale_2x` | variable | `progs/doomgeneric/i_scale.h:31` | `extern screen_mode_t mode_scale_2x;` |
| `mode_scale_3x` | variable | `progs/doomgeneric/i_scale.h:32` | `extern screen_mode_t mode_scale_3x;` |
| `mode_scale_4x` | variable | `progs/doomgeneric/i_scale.h:33` | `extern screen_mode_t mode_scale_4x;` |
| `mode_scale_5x` | variable | `progs/doomgeneric/i_scale.h:34` | `extern screen_mode_t mode_scale_5x;` |
| `mode_squash_1x` | variable | `progs/doomgeneric/i_scale.h:46` | `extern screen_mode_t mode_squash_1x;` |
| `mode_squash_2x` | variable | `progs/doomgeneric/i_scale.h:47` | `extern screen_mode_t mode_squash_2x;` |
| `mode_squash_3x` | variable | `progs/doomgeneric/i_scale.h:48` | `extern screen_mode_t mode_squash_3x;` |
| `mode_squash_4x` | variable | `progs/doomgeneric/i_scale.h:49` | `extern screen_mode_t mode_squash_4x;` |
| `mode_squash_5x` | variable | `progs/doomgeneric/i_scale.h:50` | `extern screen_mode_t mode_squash_5x;` |
| `mode_stretch_1x` | variable | `progs/doomgeneric/i_scale.h:38` | `extern screen_mode_t mode_stretch_1x;` |
| `mode_stretch_2x` | variable | `progs/doomgeneric/i_scale.h:39` | `extern screen_mode_t mode_stretch_2x;` |
| `mode_stretch_3x` | variable | `progs/doomgeneric/i_scale.h:40` | `extern screen_mode_t mode_stretch_3x;` |
| `mode_stretch_4x` | variable | `progs/doomgeneric/i_scale.h:41` | `extern screen_mode_t mode_stretch_4x;` |
| `mode_stretch_5x` | variable | `progs/doomgeneric/i_scale.h:42` | `extern screen_mode_t mode_stretch_5x;` |
| `CheckVolumeSeparation` | function | `progs/doomgeneric/i_sound.c:288` | `static void CheckVolumeSeparation(int *vol, int *sep)` |
| `I_BindSoundVariables` | function | `progs/doomgeneric/i_sound.c:440` | `void I_BindSoundVariables(void)` |
| `I_GetSfxLumpNum` | function | `progs/doomgeneric/i_sound.c:263` | `int I_GetSfxLumpNum(sfxinfo_t *sfxinfo)` |
| `I_InitMusic` | function | `progs/doomgeneric/i_sound.c:359` | `void I_InitMusic(void)` |
| `I_InitSound` | function | `progs/doomgeneric/i_sound.c:195` | `void I_InitSound(boolean use_sfx_prefix)` |
| `I_InitTimidityConfig` | function | `progs/doomgeneric/i_sound.c:65` | `extern void I_InitTimidityConfig(void);` |
| `I_MusicIsPlaying` | function | `progs/doomgeneric/i_sound.c:428` | `boolean I_MusicIsPlaying(void)` |
| `I_PauseSong` | function | `progs/doomgeneric/i_sound.c:376` | `void I_PauseSong(void)` |
| `I_PlaySong` | function | `progs/doomgeneric/i_sound.c:412` | `void I_PlaySong(void *handle, boolean looping)` |
| `I_PrecacheSounds` | function | `progs/doomgeneric/i_sound.c:351` | `void I_PrecacheSounds(sfxinfo_t *sounds, int num_sounds)` |
| `I_RegisterSong` | function | `progs/doomgeneric/i_sound.c:392` | `void *I_RegisterSong(void *data, int len)` |
| `I_ResumeSong` | function | `progs/doomgeneric/i_sound.c:384` | `void I_ResumeSong(void)` |
| `I_SetMusicVolume` | function | `progs/doomgeneric/i_sound.c:368` | `void I_SetMusicVolume(int volume)` |
| `I_ShutdownMusic` | function | `progs/doomgeneric/i_sound.c:363` | `void I_ShutdownMusic(void)` |
| `I_ShutdownSound` | function | `progs/doomgeneric/i_sound.c:250` | `void I_ShutdownSound(void)` |
| `I_SoundIsPlaying` | function | `progs/doomgeneric/i_sound.c:339` | `boolean I_SoundIsPlaying(int channel)` |
| `I_StartSound` | function | `progs/doomgeneric/i_sound.c:318` | `int I_StartSound(sfxinfo_t *sfxinfo, int channel, int vol, int sep)` |
| `I_StopSong` | function | `progs/doomgeneric/i_sound.c:420` | `void I_StopSong(void)` |
| `I_StopSound` | function | `progs/doomgeneric/i_sound.c:331` | `void I_StopSound(int channel)` |
| `I_UnRegisterSong` | function | `progs/doomgeneric/i_sound.c:404` | `void I_UnRegisterSong(void *handle)` |
| `I_UpdateSound` | function | `progs/doomgeneric/i_sound.c:275` | `void I_UpdateSound(void)` |
| `I_UpdateSoundParams` | function | `progs/doomgeneric/i_sound.c:309` | `void I_UpdateSoundParams(int channel, int vol, int sep)` |
| `InitMusicModule` | function | `progs/doomgeneric/i_sound.c:163` | `static void InitMusicModule(void)` |
| `InitSfxModule` | function | `progs/doomgeneric/i_sound.c:135` | `static void InitSfxModule(boolean use_sfx_prefix)` |
| `SndDeviceInList` | function | `progs/doomgeneric/i_sound.c:116` | `static boolean SndDeviceInList(snddevice_t device, snddevice_t *list,                            ...` |
| `libsamplerate_scale` | variable | `progs/doomgeneric/i_sound.c:444` | `extern float libsamplerate_scale;` |
| `music_opl_module` | variable | `progs/doomgeneric/i_sound.c:69` | `extern music_module_t music_opl_module;` |
| `music_pcspeaker_module` | variable | `progs/doomgeneric/i_sound.c:70` | `extern music_module_t music_pcspeaker_module;` |
| `music_sdl_module` | variable | `progs/doomgeneric/i_sound.c:68` | `extern music_module_t music_sdl_module;` |
| `opl_io_port` | variable | `progs/doomgeneric/i_sound.c:74` | `extern int opl_io_port;` |
| `sound_pcsound_module` | variable | `progs/doomgeneric/i_sound.c:67` | `extern sound_module_t sound_pcsound_module;` |
| `sound_sdl_module` | variable | `progs/doomgeneric/i_sound.c:66` | `extern sound_module_t sound_sdl_module;` |
| `timidity_cfg_path` | variable | `progs/doomgeneric/i_sound.c:78` | `extern char *timidity_cfg_path;` |
| `use_libsamplerate` | variable | `progs/doomgeneric/i_sound.c:443` | `extern int use_libsamplerate;` |
| `I_BindSoundVariables` | function | `progs/doomgeneric/i_sound.h:235` | `void I_BindSoundVariables(void);` |
| `I_GetSfxLumpNum` | function | `progs/doomgeneric/i_sound.h:154` | `int I_GetSfxLumpNum(sfxinfo_t *sfxinfo);` |
| `I_InitMusic` | function | `progs/doomgeneric/i_sound.h:217` | `void I_InitMusic(void);` |
| `I_InitSound` | function | `progs/doomgeneric/i_sound.h:152` | `void I_InitSound(boolean use_sfx_prefix);` |
| `I_PauseSong` | function | `progs/doomgeneric/i_sound.h:220` | `void I_PauseSong(void);` |
| `I_PlaySong` | function | `progs/doomgeneric/i_sound.h:224` | `void I_PlaySong(void *handle, boolean looping);` |
| `I_PrecacheSounds` | function | `progs/doomgeneric/i_sound.h:160` | `void I_PrecacheSounds(sfxinfo_t *sounds, int num_sounds);` |
| `I_RegisterSong` | function | `progs/doomgeneric/i_sound.h:222` | `void *I_RegisterSong(void *data, int len);` |
| `I_ResumeSong` | function | `progs/doomgeneric/i_sound.h:221` | `void I_ResumeSong(void);` |
| `I_SetMusicVolume` | function | `progs/doomgeneric/i_sound.h:219` | `void I_SetMusicVolume(int volume);` |
| `I_ShutdownMusic` | function | `progs/doomgeneric/i_sound.h:218` | `void I_ShutdownMusic(void);` |
| `I_ShutdownSound` | function | `progs/doomgeneric/i_sound.h:153` | `void I_ShutdownSound(void);` |
| `I_StartSound` | function | `progs/doomgeneric/i_sound.h:157` | `int I_StartSound(sfxinfo_t *sfxinfo, int channel, int vol, int sep);` |
| `I_StopSong` | function | `progs/doomgeneric/i_sound.h:225` | `void I_StopSong(void);` |
| `I_StopSound` | function | `progs/doomgeneric/i_sound.h:158` | `void I_StopSound(int channel);` |
| `I_UnRegisterSong` | function | `progs/doomgeneric/i_sound.h:223` | `void I_UnRegisterSong(void *handle);` |
| `I_UpdateSound` | function | `progs/doomgeneric/i_sound.h:155` | `void I_UpdateSound(void);` |
| `I_UpdateSoundParams` | function | `progs/doomgeneric/i_sound.h:156` | `void I_UpdateSoundParams(int channel, int vol, int sep);` |
| `__I_SOUND__` | macro | `progs/doomgeneric/i_sound.h:21` | `#define __I_SOUND__` |
| `music_module_t` | struct | `progs/doomgeneric/i_sound.h:164` | `` |
| `musicinfo_t` | struct | `progs/doomgeneric/i_sound.h:72` | `` |
| `sfxinfo_struct` | struct | `progs/doomgeneric/i_sound.h:31` | `` |
| `sfxinfo_t` | type_alias | `progs/doomgeneric/i_sound.h:29` | `typedef struct sfxinfo_struct sfxinfo_t;` |
| `snd_cachesize` | variable | `progs/doomgeneric/i_sound.h:231` | `extern int snd_cachesize;` |
| `snd_maxslicetime_ms` | variable | `progs/doomgeneric/i_sound.h:232` | `extern int snd_maxslicetime_ms;` |
| `snd_musiccmd` | variable | `progs/doomgeneric/i_sound.h:233` | `extern char *snd_musiccmd;` |
| `snd_musicdevice` | variable | `progs/doomgeneric/i_sound.h:229` | `extern int snd_musicdevice;` |
| `snd_samplerate` | variable | `progs/doomgeneric/i_sound.h:230` | `extern int snd_samplerate;` |
| `snd_sfxdevice` | variable | `progs/doomgeneric/i_sound.h:228` | `extern int snd_sfxdevice;` |
| `sound_module_t` | struct | `progs/doomgeneric/i_sound.h:105` | `` |
| `LONG` | macro | `progs/doomgeneric/i_swap.h:35` | `#define LONG(x)` |
| `LONG` | macro | `progs/doomgeneric/i_swap.h:48` | `#define LONG(x)` |
| `SHORT` | macro | `progs/doomgeneric/i_swap.h:34` | `#define SHORT(x)` |
| `SHORT` | macro | `progs/doomgeneric/i_swap.h:47` | `#define SHORT(x)` |
| `SYS_BIG_ENDIAN` | macro | `progs/doomgeneric/i_swap.h:42` | `#define SYS_BIG_ENDIAN` |
| `SYS_LITTLE_ENDIAN` | macro | `progs/doomgeneric/i_swap.h:40` | `#define SYS_LITTLE_ENDIAN` |
| `SYS_LITTLE_ENDIAN` | macro | `progs/doomgeneric/i_swap.h:50` | `#define SYS_LITTLE_ENDIAN` |
| `__I_SWAP__` | macro | `progs/doomgeneric/i_swap.h:21` | `#define __I_SWAP__` |
| `AutoAllocMemory` | function | `progs/doomgeneric/i_system.c:95` | `static byte *AutoAllocMemory(int *size, int default_ram, int min_ram)` |
| `DEFAULT_RAM` | macro | `progs/doomgeneric/i_system.c:58` | `#define DEFAULT_RAM` |
| `DOS_MEM_DUMP_SIZE` | macro | `progs/doomgeneric/i_system.c:490` | `#define DOS_MEM_DUMP_SIZE` |
| `EscapeShellString` | function | `progs/doomgeneric/i_system.c:280` | `static char *EscapeShellString(char *string)` |
| `I_AtExit` | function | `progs/doomgeneric/i_system.c:73` | `void I_AtExit(atexit_func_t func, boolean run_on_error)` |
| `I_ConsoleStdout` | function | `progs/doomgeneric/i_system.c:210` | `boolean I_ConsoleStdout(void)` |
| `I_Error` | function | `progs/doomgeneric/i_system.c:359` | `void I_Error (char *error, ...)` |
| `I_GetMemoryValue` | function | `progs/doomgeneric/i_system.c:502` | `boolean I_GetMemoryValue(unsigned int offset, void *value, int size)` |
| `I_PrintBanner` | function | `progs/doomgeneric/i_system.c:166` | `void I_PrintBanner(char *msg)` |
| `I_PrintDivider` | function | `progs/doomgeneric/i_system.c:177` | `void I_PrintDivider(void)` |
| `I_PrintStartupBanner` | function | `progs/doomgeneric/i_system.c:189` | `void I_PrintStartupBanner(char *gamedescription)` |
| `I_Quit` | function | `progs/doomgeneric/i_system.c:246` | `void I_Quit (void)` |
| `I_Tactile` | function | `progs/doomgeneric/i_system.c:87` | `void I_Tactile(int on, int off, int total)` |
| `I_ZoneBase` | function | `progs/doomgeneric/i_system.c:133` | `byte *I_ZoneBase (int *size)` |
| `MIN_RAM` | macro | `progs/doomgeneric/i_system.c:59` | `#define MIN_RAM` |
| `WIN32_LEAN_AND_MEAN` | macro | `progs/doomgeneric/i_system.c:27` | `#define WIN32_LEAN_AND_MEAN` |
| `ZENITY_BINARY` | macro | `progs/doomgeneric/i_system.c:268` | `#define ZENITY_BINARY` |
| `ZenityAvailable` | function | `progs/doomgeneric/i_system.c:272` | `static int ZenityAvailable(void)` |
| `ZenityErrorBox` | function | `progs/doomgeneric/i_system.c:323` | `static int ZenityErrorBox(char *message)` |
| `atexit_listentry_s` | struct | `progs/doomgeneric/i_system.c:64` | `` |
| `atexit_listentry_t` | type_alias | `progs/doomgeneric/i_system.c:60` | `typedef struct atexit_listentry_s atexit_listentry_t;` |
| `I_AtExit` | function | `progs/doomgeneric/i_system.h:65` | `void I_AtExit(atexit_func_t func, boolean run_if_error);` |
| `I_BaseTiccmd` | function | `progs/doomgeneric/i_system.h:48` | `ticcmd_t* I_BaseTiccmd (void);` |
| `I_BindVariables` | function | `progs/doomgeneric/i_system.h:69` | `void I_BindVariables(void);` |
| `I_Error` | function | `progs/doomgeneric/i_system.h:55` | `void I_Error (char *error, ...);` |
| `I_Init` | function | `progs/doomgeneric/i_system.h:30` | `void I_Init (void);` |
| `I_PrintBanner` | function | `progs/doomgeneric/i_system.h:77` | `void I_PrintBanner(char *text);` |
| `I_PrintDivider` | function | `progs/doomgeneric/i_system.h:81` | `void I_PrintDivider(void);` |
| `I_PrintStartupBanner` | function | `progs/doomgeneric/i_system.h:73` | `void I_PrintStartupBanner(char *gamedescription);` |
| `I_Quit` | function | `progs/doomgeneric/i_system.h:53` | `void I_Quit (void);` |
| `I_Tactile` | function | `progs/doomgeneric/i_system.h:57` | `void I_Tactile (int on, int off, int total);` |
| `I_ZoneBase` | function | `progs/doomgeneric/i_system.h:35` | `byte* I_ZoneBase (int *size);` |
| `__I_SYSTEM__` | macro | `progs/doomgeneric/i_system.h:21` | `#define __I_SYSTEM__` |
| `I_GetTicks` | function | `progs/doomgeneric/i_timer.c:37` | `int I_GetTicks(void)` |
| `I_GetTime` | function | `progs/doomgeneric/i_timer.c:42` | `int  I_GetTime (void)` |
| `I_GetTimeMS` | function | `progs/doomgeneric/i_timer.c:61` | `int I_GetTimeMS(void)` |
| `I_InitTimer` | function | `progs/doomgeneric/i_timer.c:89` | `void I_InitTimer(void)` |
| `I_Sleep` | function | `progs/doomgeneric/i_timer.c:75` | `void I_Sleep(int ms)` |
| `I_WaitVBL` | function | `progs/doomgeneric/i_timer.c:83` | `void I_WaitVBL(int count)` |
| `I_GetTime` | function | `progs/doomgeneric/i_timer.h:27` | `int I_GetTime (void);` |
| `I_GetTimeMS` | function | `progs/doomgeneric/i_timer.h:30` | `int I_GetTimeMS (void);` |

Next: [SYMBOLS_p17.md](SYMBOLS_p17.md)
