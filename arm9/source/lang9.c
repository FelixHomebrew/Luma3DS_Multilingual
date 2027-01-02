/**
 * @file lang9.c
 * @brief Luma3DS UI runtime translation (ARM9 side)
 *
 * @author Felix Homebrew
 *
 *   This file is part of Luma3DS
 *   Copyright (C) 2016-2020 Aurora Wright, TuxSH
 *
 *   This program is free software: you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation, either version 3 of the License, or
 *   (at your option) any later version.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 *   Additional Terms 7.b and 7.c of GPLv3 apply to this file:
 *       * Requiring preservation of specified reasonable legal notices or
 *         author attributions in that material or in the Appropriate Legal
 *         Notices displayed by works containing it.
 *       * Prohibiting misrepresentation of the origin of that material,
 *         or requiring that modified versions of such material be marked in
 *         reasonable ways as different from the original version.
 */

#include "lang9.h"

#include "config.h"
#include "ini.h"
#include "fatfs/ff.h"
#include "fs.h"
#include "stdarg.h"
#include "string.h"

#define STRCOUNT (sizeof(llidTable)/sizeof(llidTable[0]))
#define MAX_INILANG_SIZE 0x7FFF

#define LANGS_DIR "langs"

#define IS_DOSLTR(CHAR) ((CHAR) >= 'A' && (CHAR) <= 'Z')

#include "draw.h"
#include "screen.h"
#include "utils.h"

static const char* llidTable[] = {
    "PRETTY",

    //----------------------------------------//

    "BOOTCFG_TITLE",
    "BOOTCFG_SUBTITLE",
    "BOOTCFG_BOOTINFO",
    
    "BOOTCFG_OPT_DEFEMUNAND_NAME",
    "BOOTCFG_OPT_BRIGHT_NAME",
    "BOOTCFG_OPT_SPLASH_NAME",
    "BOOTCFG_OPT_PINLOCK_NAME",
    "BOOTCFG_OPT_NEWCPU_NAME",
    "BOOTCFG_OPT_HBMAUTOBOOT_NAME",
    "BOOTCFG_OPT_LANGUAGE_NAME",
    "BOOTCFG_OPT_EMUNAUTOBOOT_NAME",
    "BOOTCFG_OPT_EXTFIRMSMOD_NAME",
    "BOOTCFG_OPT_PATCHING_NAME",
    "BOOTCFG_OPT_THREADREDIRECT_NAME",
    "BOOTCFG_OPT_NANDUSRSTR_NAME",
    "BOOTCFG_OPT_GBASPLASH_NAME",

    "BOOTCFG_OPT_BOOTCHAINLDR_NAME",
    "BOOTCFG_OPT_SAVEEXIT_NAME",

    "BOOTCFG_OPT_DEFEMUNAND_ABOUT",
    "BOOTCFG_OPT_BRIGHT_ABOUT",
    "BOOTCFG_OPT_SPLASH_ABOUT",
    "BOOTCFG_OPT_PINLOCK_ABOUT",
    "BOOTCFG_OPT_NEWCPU_ABOUT",
    "BOOTCFG_OPT_HBMAUTOBOOT_ABOUT",
    "BOOTCFG_OPT_LANGUAGE_ABOUT",
    "BOOTCFG_OPT_EMUNAUTOBOOT_ABOUT",
    "BOOTCFG_OPT_EXTFIRMSMOD_ABOUT",
    "BOOTCFG_OPT_PATCHING_ABOUT",
    "BOOTCFG_OPT_THREADREDIRECT_ABOUT",
    "BOOTCFG_OPT_NANDUSRSTR_ABOUT",
    "BOOTCFG_OPT_GBASPLASH_ABOUT",

    "BOOTCFG_OPT_BOOTCHAINLDR_ABOUT",
    "BOOTCFG_OPT_SAVEEXIT_ABOUT",

    "BOOTCFG_ERROR_OVERFLOW",
    "BOOTCFG_ERROR_SAVE",
    "BOOTCFG_ERROR_PINDEL",

    //----------------------------------------//

    "CHAINLDR_TITLE",
    "CHAINLDR_SUBTITLE",

    //----------------------------------------//

    "BOOTPIN_COMMON_FORMAT",

    "BOOTPIN_NEW_HINT",
    "BOOTPIN_NEW_SKIP",
    "BOOTPIN_NEW_RESET",
    "BOOTPIN_NEW_ERROR",

    "BOOTPIN_VERIFY_HINT",
    "BOOTPIN_VERIFY_CLEAR",
    "BOOTPIN_VERIFY_ERROR",

    //----------------------------------------//

    "ERRGEN_TITLE",
    "ERRGEN_FOOTER",
    
    "ERRGEN_MISC_CRYPTO_ARM9DECRY",
    
    "ERRGEN_MISC_FIRM_EXTFIRM",
    "ERRGEN_MISC_FIRM_CERTKMC",
    "ERRGEN_MISC_FIRM_FIRMDECRY",
    "ERRGEN_MISC_FIRM_EXTFIRMINVCOR",
    "ERRGEN_MISC_FIRM_CTRNANDLOAD",
    "ERRGEN_MISC_FIRM_CTRNANDUNKN", "ERRGEN_MISC_FIRM_CTRNANDUNKN_EXT", "ERRGEN_MISC_FIRM_CTRNANDUNKN_CTRNAND",
    "ERRGEN_MISC_FIRM_INVEMUNAND",
    "ERRGEN_MISC_FIRM_SAFEMODE",
    "ERRGEN_MISC_FIRM_INVPAYLOAD",
    "ERRGEN_MISC_FIRM_FIRMMODTOOLARGE",
    "ERRGEN_MISC_FIRM_FIRMMODLAYOUT",
    "ERRGEN_MISC_FIRM_FIRMMODINVCOR",
    "ERRGEN_MISC_FIRM_SYSMODULES",

    "ERRGEN_MISC_FS_MKDIRLUMA",

    /*"ERRGEN_MISC_MAIN_MCUFWWRONG",
    "ERRGEN_MISC_MAIN_LOADERWRONG",
    "ERRGEN_MISC_MAIN_MOUNTFAIL",
    "ERRGEN_MISC_MAIN_MOUNTFAIL_SD",
    "ERRGEN_MISC_MAIN_MOUNTFAIL_CTRNAND",
    "ERRGEN_MISC_MAIN_MOUNTFAIL_BOTH",
    "ERRGEN_MISC_MAIN_LAUNCHLCWRONG",*/
    "ERRGEN_MISC_MAIN_SDLOCKED",
    "ERRGEN_MISC_MAIN_FIRMPATCHES",

    "ERRGEN_MISC_PATCHES_GETPROC9",
    "ERRGEN_MISC_PATCHES_GETK11",

    //----------------------------------------//

    "ERRFATAL_TITLE",

    "ERRFATAL_ERRNAME_UNDEFINST",
    "ERRFATAL_ERRNAME_PREFABORT",
    "ERRFATAL_ERRNAME_DATAABORT",
    "ERRFATAL_ERSNAME_KRNLPANIC",

    "ERRFATAL_FIELD_PROCESSOR",
    "ERRFATAL_FIELD_EXCTYPE",
    "ERRFATAL_FIELD_FAULTSTATUS",
    "ERRFATAL_FIELD_CURPROCESS",

    "ERRFATAL_BFIELD_ACCESSTYPE",
    "ERRFATAL_BFIELD_STACKDUMP",

    "ERRFATAL_GWORD_CORE",
    "ERRFATAL_GWORD_READ",
    "ERRFATAL_GWORD_WRITE",

    "ERRFATAL_INFO_ARM9MEMDUMP",
    "ERRFATAL_INFO_INCORRDUMP",
    "ERRFATAL_INFO_DUMPSAVE",
    "ERRFATAL_INFO_DUMPIGNORE",
    "ERRFATAL_INFO_DUMPRESYES",
    "ERRFATAL_INFO_DUMPRESNO",
    "ERRFATAL_INFO_GOODBYE",
};

// Built-in language (english by default)
const Iso6391 lumaTranslBuiltinI = "en";
static char* lumaTranslBuiltinV[] = {
    "English",

    //----------------------------------------//

    "%s configuration",
    "Use the DPAD and A to change settings",
    "Booted from %s via %s",

    "Default EmuNAND: 1( ) 2( ) 3( ) 4( )",
    "Screen brightness: 4( ) 3( ) 2( ) 1( )",
    "Splash: Off( ) Before( ) After( ) payloads",
    "PIN lock: Off( ) 4( ) 6( ) 8( ) digits",
    "New 3DS CPU: Off( ) Clock( ) L2( ) Clock+L2( )",
    "Hbmenu autoboot: Off( ) 3DS( ) DSi( )",
    "Language: <%s>",
    "( ) Autoboot EmuNAND",
    "( ) Enable loading external FIRMs and modules",
    "( ) Enable game patching",
    "( ) Redirect app. syscore threads to core2",
    "( ) Show NAND or user string in System Settings",
    "( ) Show GBA boot screen in patched AGB_FIRM",

    "\nBoot chainloader",
    "Save and exit",

    "Select the default EmuNAND.\n\n"
    "It will be booted when no directional\n"
    "pad buttons are pressed (Up/Right/Down\n"
    "/Left equal EmuNANDs 1/2/3/4).",

    "Select the screen brightness.",

    "Enable splash screen support.\n\n"
    "\t* 'Before payloads' displays it\n"
    "before booting payloads\n"
    "(intended for splashes that display\n"
    "button hints).\n\n"
    "\t* 'After payloads' displays it\n"
    "afterwards.\n\n"
    "Edit the duration in config.ini (3s\n"
    "default).",

    "Activate a PIN lock.\n\n"
    "The PIN will be asked each time\n"
    "Luma3DS boots.\n\n"
    "4, 6 or 8 digits can be selected.\n\n"
    "The ABXY buttons and the directional\n"
    "pad buttons can be used as keys.\n\n"
    "A message can also be displayed\n"
    "(refer to the wiki for instructions).",

    "Select the New 3DS CPU mode.\n\n"
    "This won't apply to\n"
    "New 3DS exclusive/enhanced games.\n\n"
    "'Clock+L2' can cause issues with some\n"
    "games.",

    "Enable autobooting into homebrew menu,\n"
    "either into 3DS or DSi mode.\n\n"
    "Autobooting into a gamecard title is\n"
    "not supported.\n\n"
    "Refer to the \"autoboot\" section in the\n"
    "configuration file to configure\n"
    "this feature.",

    "Set the Luma3DS display language.",

    "If enabled, an EmuNAND\n"
    "will be launched on boot.\n\n"
    "Otherwise, SysNAND will.\n\n"
    "Hold L on boot to switch NAND.\n\n"
    "To use a different EmuNAND from the\n"
    "default, hold a directional pad button\n"
    "(Up/Right/Down/Left equal EmuNANDs\n"
    "1/2/3/4).",

    "Enable loading external FIRMs and\n"
    "system modules.\n\n"
    "This isn't needed in most cases.\n\n"
    "Refer to the wiki for instructions.",

    "Enable overriding the region and\n"
    "language configuration and the usage\n"
    "of patched code binaries, exHeaders,\n"
    "IPS code patches and LayeredFS\n"
    "for specific games.\n\n"
    "Also makes certain DLCs for out-of-\n"
    "region games work.\n\n"
    "Refer to the wiki for instructions.",

    "Redirect app. threads that would spawn\n"
    "on core1, to core2 (which is an extra\n"
    "CPU core for applications that usually\n"
    "remains unused).\n\n"
    "This improves the performance of very\n"
    "demanding games (like Pok\x82mon US/UM)\n" // CP437
    "by about 10%. Can break some games\n"
    "and other applications.\n",

    "Enable showing the current NAND:\n\n"
    "\t* Sys  = SysNAND\n"
    "\t* Emu  = EmuNAND 1\n"
    "\t* EmuX = EmuNAND X\n\n"
    "or a user-defined custom string in\n"
    "System Settings.\n\n"
    "Refer to the wiki for instructions.",

    "Enable showing the GBA boot screen\n"
    "when booting GBA games.",

    "Boot to the Luma3DS chainloader menu.",

    "Save the changes and exit. To discard\n"
    "any changes press the POWER button.\n"
    "Use START as a shortcut to this entry.",

    "Configuration data buffer overflow, please report this issue",
    "Error writing the configuration file",
    "Unable to delete PIN file",

    //----------------------------------------//

    "Luma3DS chainloader",
    "Press A to select, START to quit",

    //----------------------------------------//

    "PIN (%u digits):",

    "Enter a new PIN using ABXY and the DPad",
    "Press START to skip, SELECT to reset",
    "Press SELECT to reset",
    "Error writing the PIN file",

    "Enter the PIN using ABXY and the DPad to proceed",
    "Press START to shutdown, SELECT to clear",
    "Wrong PIN, try again",

    //----------------------------------------//

    "An error has occurred:",
    "Press any button to shutdown",

    "Failed to decrypt the Arm9 binary.",

    "The external FIRM is not valid.",
    "The cetk is missing or corrupted.",
    "Unable to decrypt the external FIRM.",
    "The external FIRM is invalid or corrupted.",
    "Unable to mount CTRNAND or load the CTRNAND FIRM.\nPlease use an external one.",
    "The %s FIRM is not for this console.", "external", "CTRNAND",
    "An old unsupported EmuNAND has been detected.\nLuma3DS is unable to boot it.",
    "SAFE_MODE is not supported on 1.x/2.x FIRM.",
    "The payload is invalid or corrupted.",
    "The external FIRM modules are too large.",
    "One of the external FIRM modules have invalid layout.",
    "An external FIRM module is invalid or corrupted.",
    "Failed to load sysmodules",

    "Failed to create luma directory.",

    "The SD card is locked, EmuNAND can not be used.\nPlease turn the write protection switch off.",
    "Failed to apply %u FIRM patch(es).",

    "Failed to get Process9 data.",
    "Failed to get Kernel11 data.",

    //----------------------------------------//

    "An exception occurred",

    "undefined instruction",
    "prefetch abort",
    "data abort",
    "kernel panic",

    "Processor:",
    "Exception type:",
    "Fault status:",
    "Current process:",

    "Access type:",
    "Stack dump:",

    "core",
    "Read",
    "Write",

    "Arm9 memory dump at offset %X size %lX",
    "Incorrect dump: failed to dump code and/or stack",
    "Press A to save the crash dump",
    "Press any other button to shutdown",
    "You can find the dump in the following file:",
    "Error writing the dump file",
    "Press any button to shutdown"
};

// Current strings
static char** lumaTranslCurrent = NULL;

static void strrep(char* out, const char* src, const char* sub, const char* by) {
    const u16 subLen = strlen(sub), byLen = strlen(by);

    if (!subLen) {
        strcpy(out, src);
        return;
    }
    const char* p = src;
    char* w = out;
    while (*p) {
        if (!strncmp(p, sub, subLen)) {
            memcpy(w, by, byLen);
            w += byLen;
            p += subLen;
        } else *w++ = *p++;
    }
    *w = '\0';
}

bool lumaTranslHas(const Iso6391 lang) {
    u16 cnt;
    lumaTranslList(&cnt, NULL);
    Iso6391* lst = calloc(cnt, sizeof(Iso6391));
    if (!lst) return false;
    lumaTranslList(NULL, lst);

    for (u16 i = 0; i < cnt; i++) {
        if (!strcmp(lst[i], lang)) {
            free(lst);
            return true;
        }
    }
    free(lst);
    return false;
}

static void formatTStr(char* out, const char* src, size_t size) {
    char* bufn = malloc(size);
    strrep(bufn, src, "\\n", "\n");
    strrep(out, bufn, "\\t", "\t");
    free(bufn);
}

static int iniHandler(void* user, const char* section, const char* name, const char* value) {
    char** usert = (char**)user;

    for (u8 i = 0; i < STRCOUNT; i++) {
        if (!i) {
            if (!strcmp(name, llidTable[0]) && !strlen(section)) {
                if (usert[i]) free(usert[i]);
                usert[i] = malloc(strlen(value)+1);
                formatTStr(usert[i], value, strlen(value)+1);
                return 1;
            }
        }
        const size_t sectionLen = strlen(section);
        if (!strncmp(section, llidTable[i], sectionLen)) {
            if (!strcmp(name, llidTable[i]+sectionLen+1)) {
                if (usert[i]) free(usert[i]);
                usert[i] = malloc(strlen(value)+1);
                formatTStr(usert[i], value, strlen(value)+1);
                return 1;
            }
        }
    }
    return 1;
}

static void lumaTranslWarn(const char* reason, ...) {
    initScreens();

    u32 posY;
    posY = drawString(true, SPACING_X, SPACING_Y, COLOR_YELLOW, "Current language module couldn't be loaded");

    char buf[DRAW_MAX_FORMATTED_STRING_SIZE + 1];
    va_list args;
    va_start(args, reason);
    vsprintf(buf, reason, args);
    va_end(args),
    posY = drawFormattedString(true, SPACING_X, posY+SPACING_Y*2, COLOR_WHITE, "%s,", buf);

    posY = drawString(true, SPACING_X, posY+SPACING_Y, COLOR_WHITE, "falling back to english for now.");
    drawString(true, SPACING_X, posY+SPACING_Y*2, COLOR_WHITE, "Press any key to continue.");

    wait(200ULL);
    waitInput(false);
    clearScreens(false);
}

void lumaTranslLoadFromConfig(bool interactive) {
    bool lres = interactive;
    lumaTranslLoad(&lres, configData.language);
    if (!lres) lumaTranslLoad(NULL, lumaTranslBuiltinI);
}

void lumaTranslLoad(bool* lres, const Iso6391 lang) {
    if (strcmp(lang, lumaTranslBuiltinI) == 0) {
        if (lumaTranslCurrent && lumaTranslCurrent != lumaTranslBuiltinV) free(lumaTranslCurrent);
        lumaTranslCurrent = lumaTranslBuiltinV;

        /*for (u8 i = 0; i < STRCOUNT; i++) {
            if (lumaTranslCurrent[i]) free(lumaTranslCurrent[i]);
            lumaTranslCurrent[i] = malloc(strlen(lumaTranslBuiltinV[i]));
            strcpy(lumaTranslCurrent[i], lumaTranslBuiltinV[i]);
        }*/
    } else {
        if (lumaTranslCurrent == lumaTranslBuiltinV) lumaTranslCurrent = NULL;
        char fpath[17];
        snprintf(fpath, sizeof(fpath), LANGS_DIR "/%s.ini", lang);
        FSIZE_t fsize;
        {
            FILINFO finfo;
            FRESULT res;
            if ((res = f_stat(fpath, &finfo)) != FR_OK) {
                if (lres && *lres) switch (res) {
                    case FR_NO_FILE:
                        lumaTranslWarn("File \"%s.ini\" does not exist anymore", lang);
                        break;
                    case FR_NO_PATH:
                        lumaTranslWarn("'langs' or parent directory is missing");
                        break;
                    case FR_DISK_ERR:
                        lumaTranslWarn("Disk error");
                        break;
                    default:
                        lumaTranslWarn("Other error (code %08X)", res);
                }
                if (lres) *lres = false;
                return;
            }
            if (!(fsize = finfo.fsize)) {
                if (lres && *lres) lumaTranslWarn("File \"%s.ini\" is empty", lang);
                if (lres) *lres = false;
                return;
            }
        }
        char* ini = calloc(fsize, sizeof(char));
        if (!ini) {
            if (lres && *lres) lumaTranslWarn("Couldn't allocate %u bytes\nto read \"%s.ini\" (is file too big?)", fsize, lang);
            if (lres) *lres = false;
            return;
        }
        u32 frsize = fileRead(ini, fpath, fsize);
        if (frsize != fsize || !ini) {
            free(ini);
            if (lres && *lres) lumaTranslWarn("Could not read language file");
            if (lres) *lres = false;
            return;
        }

        if (lumaTranslCurrent) {
            for (u8 i = 0; i < STRCOUNT; i++) {
                if (lumaTranslCurrent[i]) free(lumaTranslCurrent[i]);
            }
            free(lumaTranslCurrent);
        }
        lumaTranslCurrent = (char**)calloc(STRCOUNT, sizeof(char*));


        ini_parse_string(ini, iniHandler, lumaTranslCurrent);
        free(ini);
    }
    strcpy(configData.language, lang);

    if (lres) *lres = true;
}

const char* lumaTranslGet(const LumaLocaleId l2id) {
    if (!lumaTranslCurrent || !lumaTranslCurrent[l2id] || !strlen(lumaTranslCurrent[l2id]))
        return l2id == LLID_PRETTY ? configData.language : lumaTranslBuiltinV[l2id];
    
    return lumaTranslCurrent[l2id];
}

static void lumaTranslListAddLang(u16* incr, Iso6391* out, const char* lang) {
    if (out) {
        // Ensure null terminator
        memcpy(out[*incr], lang, sizeof(Iso6391)-1);
        out[*incr][2] = '\0';
    }
    (*incr)++;
}

static int lumaTranslListSortLang(const void* a, const void* b) {
    const Iso6391 *al = (const Iso6391*)a,
                  *bl = (const Iso6391*)b;

    for (u8 i = 0; i < sizeof(Iso6391)-1; i++) {
        if ((*al)[i] < (*bl)[i]) {
            return -1;
        } else if ((*al)[i] > (*bl)[i]) {
            return 1;
        } else {
            if (i >= sizeof(Iso6391)-1) break; else continue;
        }
    }
    return 0;
}

void lumaTranslList(u16* num, Iso6391* out) {
    if (!num && !out) return;

    u16 incr = 0;
    lumaTranslListAddLang(&incr, out, lumaTranslBuiltinI);

    {
        DIR dir;
        if (f_opendir(&dir, LANGS_DIR) != FR_OK) {
            f_closedir(&dir);
            goto end;
        }

        FILINFO info;
        while (f_readdir(&dir, &info) == FR_OK && info.fname[0] && incr < UINT16_MAX) {
            {   // Skip invalid entries
                u8 altNameLen = strlen(info.altname);
                if (
                    info.fattrib & AM_DIR
                    || altNameLen != 6
                    || memcmp(info.altname+altNameLen-4, ".INI", 4)
                    || !IS_DOSLTR(info.altname[0]) || !IS_DOSLTR(info.altname[1])
                ) {
                    continue;
                }
            }
            {
                if (out) {
                    Iso6391 lwr = {0};
                    memcpy(lwr, info.altname, sizeof(Iso6391)-1);
                    lumaTranslListAddLang(&incr, out, strlwr(lwr));
                } else {
                    // We'll avoid breaking our butts off converting to lowercase if there's no output
                    lumaTranslListAddLang(&incr, out, NULL);
                }
            }
        }
        f_closedir(&dir);
    }

    end:
    if (num) *num = incr;
    if (out) qsort(out, incr, sizeof(Iso6391), lumaTranslListSortLang);

    return;
}