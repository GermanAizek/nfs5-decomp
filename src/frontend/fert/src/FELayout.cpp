// CD:\NFS\NFS5\frontend\fert\src\FELayout.cpp
#include "FELayout.h"
#include "FEGarage3D.h"
#include "NormandieTrack3D.h"
#include "thrash.h"
#include "file/vfs.h"
#include "file/loadshp.h"
#include "system/timer.h"
#include "../../../game/ai/ai.h"
#include "../../../game/race/race.h"
#include "../../../game/race/race_finish.h"
#include "../../../game/race/race_result.h"
#include "../../../game/car/carspecs.h"
#include "../../../game/car/physics_parts.h"
#include "../../../game/world/bworld.h"
#include "../../../engine/audio/audio.h"
#include "../../common/Src/fe_track_select.h"
#include "../../common/Src/fe_chronicle.h"
#include "../../common/Src/fe_credits.h"
#include "../../../game/world/track_select.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <sstream>
#include <fstream>

#if defined(_WIN32)
#include <windows.h>
#include <GL/gl.h>
#else
#include <SDL2/SDL.h>
#include <GL/gl.h>
#endif

namespace FERT {

static const char *s_quickRaceCarNames[7] = {
    "911 Carrera", "911 Carrera 4", "911 Carrera S", "911 Carrera 4S",
    "911 Targa", "911 Cabriolet", "911 Turbo"
};

static const char *s_quickRaceCarSims[7] = {
    "993coupe36", "993coupe436", "993coupeS36", "993coupe4S36",
    "993targa36", "993cabrio36", "9936coupe36"
};

static const char *GetKeyDisplayName(int key)
{
    if (key == 1073741906 || key == 273) return "Up Arrow";
    if (key == 1073741905 || key == 274) return "Down Arrow";
    if (key == 1073741904 || key == 276) return "Left Arrow";
    if (key == 1073741903 || key == 275) return "Right Arrow";
    if (key == ' ') return "Space";
    if (key == 1073742049 || key == 1073742053) return "Shift";
    if (key == 1073742048 || key == 1073742052) return "Ctrl";
    static char buf[8];
    if (key >= 33 && key <= 126) {
        buf[0] = (char)toupper((unsigned char)key);
        buf[1] = '\0';
        return buf;
    }
    return "Key";
}

struct MainMenuButtonDef {
    float x, y, w, h;
    int stemLeftHeight;
    int stemRightHeight;
    int stringID;
    const char *defaultText;
};

static const MainMenuButtonDef s_mainMenuButtons[8] = {
    // Left buttons
    { 152.0f,  47.0f, 162.0f, 18.0f,  0, 35, 12402, "singleplayer" },
    { 101.0f,  71.0f, 162.0f, 18.0f,  0, 17, 12403, "multiplayer" },
    {  50.0f,  95.0f, 162.0f, 18.0f,  0, 13, 12409, "factory driver..." },
    {   9.0f, 119.0f, 152.0f, 18.0f,  0, 25, 12404, "evolution..." },
    // Right buttons
    { 326.0f,  47.0f, 162.0f, 18.0f, 35,  0, 12406, "porsche chronicle..." },
    { 377.0f,  71.0f, 162.0f, 18.0f, 17,  0, 12405, "load game" },
    { 428.0f,  95.0f, 162.0f, 18.0f, 13,  0, 12413, "load replay" },
    { 479.0f, 119.0f, 152.0f, 18.0f, 26,  0, 12407, "credits..." }
};

static void TrimString(std::string &s)
{
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        s.clear();
        return;
    }
    size_t end = s.find_last_not_of(" \t\r\n");
    s = s.substr(start, end - start + 1);
}

static uint32_t ParseColor(const std::string &str, uint32_t defaultColor = 0xFFFFFFFF)
{
    if (str.empty()) return defaultColor;
    std::string s = str;
    TrimString(s);
    if (s.empty()) return defaultColor;

    char *endPtr = nullptr;
    unsigned long val = 0;
    if (s.rfind("0x", 0) == 0 || s.rfind("0X", 0) == 0) {
        val = strtoul(s.c_str() + 2, &endPtr, 16);
    } else {
        val = strtoul(s.c_str(), &endPtr, 10);
    }
    return (uint32_t)val;
}

static void DrawSolidRect(float x, float y, float w, float h, uint32_t color)
{
    if (w <= 0 || h <= 0) return;
    THRASH_settexture(NULL);
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_DEFAULT);
    THRASH_setstate(THRASH_STATE_CULL, THRASH_CULL_NONE);
    THRASH_setstate(THRASH_STATE_DEPTHBUFFER, 0);

    THRASHVERTEX v[4];
    v[0].x = x;     v[0].y = y;     v[0].z = 0.5f; v[0].w = 1.0f; v[0].color = color; v[0].specular = 0; v[0].u = 0.0f; v[0].v = 0.0f;
    v[1].x = x + w; v[1].y = y;     v[1].z = 0.5f; v[1].w = 1.0f; v[1].color = color; v[1].specular = 0; v[1].u = 1.0f; v[1].v = 0.0f;
    v[2].x = x + w; v[2].y = y + h; v[2].z = 0.5f; v[2].w = 1.0f; v[2].color = color; v[2].specular = 0; v[2].u = 1.0f; v[2].v = 1.0f;
    v[3].x = x;     v[3].y = y + h; v[3].z = 0.5f; v[3].w = 1.0f; v[3].color = color; v[3].specular = 0; v[3].u = 0.0f; v[3].v = 1.0f;

    THRASH_drawquad(&v[0], &v[1], &v[2], &v[3]);
}

static void DrawOutlineRect(float x, float y, float w, float h, uint32_t color)
{
    if (w <= 0 || h <= 0) return;
    DrawSolidRect(x, y, w, 1.0f, color);
    DrawSolidRect(x, y + h - 1.0f, w, 1.0f, color);
    DrawSolidRect(x, y, 1.0f, h, color);
    DrawSolidRect(x + w - 1.0f, y, 1.0f, h, color);
}

static void DrawGouraudQuad(float x, float y, float w, float h,
                            uint32_t cUL, uint32_t cUR, uint32_t cBL, uint32_t cBR)
{
    if (w <= 0 || h <= 0) return;
    THRASH_settexture(NULL);
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_DEFAULT);
    THRASH_setstate(THRASH_STATE_CULL, THRASH_CULL_NONE);
    THRASH_setstate(THRASH_STATE_DEPTHBUFFER, 0);

    THRASHVERTEX v[4];
    v[0].x = x;     v[0].y = y;     v[0].z = 0.5f; v[0].w = 1.0f; v[0].color = cUL; v[0].specular = 0; v[0].u = 0.0f; v[0].v = 0.0f;
    v[1].x = x + w; v[1].y = y;     v[1].z = 0.5f; v[1].w = 1.0f; v[1].color = cUR; v[1].specular = 0; v[1].u = 1.0f; v[1].v = 0.0f;
    v[2].x = x + w; v[2].y = y + h; v[2].z = 0.5f; v[2].w = 1.0f; v[2].color = cBR; v[2].specular = 0; v[2].u = 1.0f; v[2].v = 1.0f;
    v[3].x = x;     v[3].y = y + h; v[3].z = 0.5f; v[3].w = 1.0f; v[3].color = cBL; v[3].specular = 0; v[3].u = 0.0f; v[3].v = 1.0f;

    THRASH_drawquad(&v[0], &v[1], &v[2], &v[3]);
}

static void DrawDownArrow(float x, float y, uint32_t color)
{
    DrawSolidRect(x,     y,     8.0f, 1.0f, color);
    DrawSolidRect(x + 1, y + 1, 6.0f, 1.0f, color);
    DrawSolidRect(x + 2, y + 2, 4.0f, 1.0f, color);
    DrawSolidRect(x + 3, y + 3, 2.0f, 1.0f, color);
}

static void RenderWinePlate(float x, float y, float w, float h, bool hover, bool disabled = false)
{
    if (w <= 0 || h <= 0) return;
    DrawOutlineRect(x, y, w, h, 0xFF000000);
    float innerX = x + 1.0f;
    float innerY = y + 1.0f;
    float innerW = w - 2.0f;
    float innerH = h - 2.0f;
    float halfH = floorf(innerH * 0.5f);

    if (disabled) {
        DrawGouraudQuad(innerX, innerY, innerW, halfH,
                        0xFF644D4B, 0xFF644D4B, 0xFF3A2421, 0xFF3A2421);
        DrawGouraudQuad(innerX, innerY + halfH, innerW, innerH - halfH,
                        0xFF3A2421, 0xFF3A2421, 0xFF180806, 0xFF180806);
        DrawSolidRect(innerX, innerY, innerW, 1.0f, 0xFF745D5B);
    } else if (hover) {
        DrawGouraudQuad(innerX, innerY, innerW, halfH,
                        0xFFFFDD33, 0xFFFFDD33, 0xFFFFBB00, 0xFFFFBB00);
        DrawGouraudQuad(innerX, innerY + halfH, innerW, innerH - halfH,
                        0xFFEE9900, 0xFFEE9900, 0xFFCC6600, 0xFFCC6600);
        DrawSolidRect(innerX, innerY, innerW, 1.0f, 0xFFFFFF88);
    } else {
        DrawGouraudQuad(innerX, innerY, innerW, halfH,
                        0xFF947D7B, 0xFF947D7B, 0xFF5A3431, 0xFF5A3431);
        DrawGouraudQuad(innerX, innerY + halfH, innerW, innerH - halfH,
                        0xFF5A3431, 0xFF5A3431, 0xFF210C08, 0xFF210C08);
        DrawSolidRect(innerX, innerY, innerW, 1.0f, 0xFFB49D9B);
    }
}

static void DrawHatchRect(float x, float y, float w, float h, uint32_t color)
{
    if (w <= 0 || h <= 0) return;
    THRASH_settexture(NULL);
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_DEFAULT);
    THRASH_setstate(THRASH_STATE_CULL, THRASH_CULL_NONE);
    THRASH_setstate(THRASH_STATE_DEPTHBUFFER, 0);

    for (float py = y; py < y + h; py += 1.0f) {
        int yOff = (int)(py - y) % 4;
        for (float px = x + yOff; px < x + w; px += 4.0f) {
            THRASHVERTEX v[4];
            v[0].x = px;        v[0].y = py;        v[0].z = 0.5f; v[0].w = 1.0f; v[0].color = color; v[0].specular = 0; v[0].u = 0.0f; v[0].v = 0.0f;
            v[1].x = px + 1.0f; v[1].y = py;        v[1].z = 0.5f; v[1].w = 1.0f; v[1].color = color; v[1].specular = 0; v[1].u = 0.0f; v[1].v = 0.0f;
            v[2].x = px + 1.0f; v[2].y = py + 1.0f; v[2].z = 0.5f; v[2].w = 1.0f; v[2].color = color; v[2].specular = 0; v[2].u = 0.0f; v[2].v = 0.0f;
            v[3].x = px;        v[3].y = py + 1.0f; v[3].z = 0.5f; v[3].w = 1.0f; v[3].color = color; v[3].specular = 0; v[3].u = 0.0f; v[3].v = 0.0f;
            THRASH_drawquad(&v[0], &v[1], &v[2], &v[3]);
        }
    }
}

static void DrawTexturedQuad(float x, float y, float w, float h,
                             THRASHTEXTURE *tex,
                             float u0, float v0, float u1, float v1,
                             uint32_t color = 0xFFFFFFFF)
{
    if (!tex || w <= 0 || h <= 0) return;
    THRASH_settexture(tex);
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_DEFAULT);
    THRASH_setstate(THRASH_STATE_CULL, THRASH_CULL_NONE);
    THRASH_setstate(THRASH_STATE_DEPTHBUFFER, 0);

    THRASHVERTEX v[4];
    v[0].x = x;     v[0].y = y;     v[0].z = 0.5f; v[0].w = 1.0f; v[0].color = color; v[0].specular = 0; v[0].u = u0; v[0].v = v0;
    v[1].x = x + w; v[1].y = y;     v[1].z = 0.5f; v[1].w = 1.0f; v[1].color = color; v[1].specular = 0; v[1].u = u1; v[1].v = v0;
    v[2].x = x + w; v[2].y = y + h; v[2].z = 0.5f; v[2].w = 1.0f; v[2].color = color; v[2].specular = 0; v[2].u = u1; v[2].v = v1;
    v[3].x = x;     v[3].y = y + h; v[3].z = 0.5f; v[3].w = 1.0f; v[3].color = color; v[3].specular = 0; v[3].u = u0; v[3].v = v1;

    THRASH_drawquad(&v[0], &v[1], &v[2], &v[3]);
}

MenuManager& MenuManager::Instance()
{
    static MenuManager s_instance;
    return s_instance;
}

MenuManager::MenuManager()
    : m_state(SCREEN_SELECT_NAME)
    , m_running(false)
    , m_returnCode(0)
    , m_garageBgTex(nullptr)
    , m_selectedProfile(0)
    , m_newPlayerAvatar(0)
    , m_cursorBlinkTimer(0)
    , m_mouseX(320)
    , m_mouseY(240)
    , m_mouseDown(false)
    , m_hoverMenuButton(-1)
    , m_isDraggingCar(false)
    , m_dragStartX(0)
    , m_dragStartY(0)
    , m_dragLastX(0)
    , m_dragLastY(0)
    , m_dragDist(0)
    , m_exitConfirmPrevState(SCREEN_MAIN_MENU)
    , m_hoverExitConfirmButton(-1)
    , m_optionsTab(0)
    , m_hoverOptionsTab(-1)
    , m_optionsSubTab(0)
    , m_hoverOptionsSubTab(-1)
    , m_optionsPrevState(SCREEN_MAIN_MENU)
    , m_optVolMusic(100)
    , m_optVolSfx(100)
    , m_optVolEngine(100)
    , m_optVolSpeech(100)
    , m_optVolAmbient(100)
    , m_opt3DAudio(false)
    , m_optAudioQuality(0)
    , m_cdPlayerState(0)
    , m_selectedCamera(0)
    , m_hoverCamera(-1)
    , m_optScreenSize(0)
    , m_optWideScreen(0)
    , m_optCarDetail(0)
    , m_optCarLighting(0)
    , m_optWorldQuality(0)
    , m_optViewDistance(0)
    , m_optHeadlights(0)
    , m_optLensFlare(1)
    , m_optSkyRendering(1)
    , m_optGamma(25)
    , m_hoverGraphicsRow(-1)
    , m_optScreenLayout(2)
    , m_optSpeedometer(0)
    , m_optSpeedUnits(0)
    , m_optTachometer(0)
    , m_optDamageDisplay(0)
    , m_optMapRadar(0)
    , m_optMapScale(0)
    , m_optRearViewMirror(0)
    , m_optOpponentList(0)
    , m_optSplitTime(0)
    , m_optTranslucency(0)
    , m_optHudColor(0)
    , m_optRecordTime(1)
    , m_optGear(1)
    , m_hoverDisplayRow(-1)
    , m_hoverControllerRow(-1)
    , m_draggingSlider(-1)
    , m_sliderDragStartX(0)
    , m_raceLoadingProgress(0.0f)
    , m_raceLoadingStartTick(0)
    , m_inRaceTime(8.50f)
    , m_playerCarSpeed(62.0f)
    , m_playerCarRPM(5200.0f)
    , m_playerCarGear(1)
    , m_playerCarX(0.0f)
    , m_playerCarZ(0.0f)
    , m_playerCarSteer(0.0f)
    , m_cameraMode(0)
    , m_keyAccelerate(false)
    , m_keyBrake(false)
    , m_keySteerLeft(false)
    , m_keySteerRight(false)
    , m_raceCountdownActive(false)
    , m_raceCountdownTimer(0.0f)
    , m_raceCountdownDigit(-1)
    , m_damageDrivetrain(0.0f)
    , m_damageSteering(0.0f)
    , m_damageBody(0.0f)
    , m_damageHandling(0.0f)
    , m_wrongWayActive(false)
    , m_wrongWayBlink(0.0f)
    , m_headBobX(0.0f)
    , m_headBobY(0.0f)
    , m_collisionImpact(0.0f)
    , m_raceCinematicActive(true)
    , m_raceCinematicTime(0.0f)
    , m_playerWheelRot(0.0f)
    , m_camX(0.0f)
    , m_camY(0.0f)
    , m_camZ(0.0f)
    , m_camLookX(0.0f)
    , m_camLookY(0.0f)
    , m_camLookZ(0.0f)
    , m_camInitialized(false)
    , m_difficultyDropdownOpen(false)
    , m_hoverDifficultyOption(-1)
    , m_colorDropdownOpen(false)
    , m_hoverColorOption(-1)
    , m_showRemoveConfirm(false)
    , m_hoverRemoveConfirmButton(-1)
    , m_activeCursorShape(0)
    , m_cursorHotX(0)
    , m_cursorHotY(0)
{
    // Profiles matching authentic reference video nfs-2026-09-15_01.54.33.mp4
    m_profiles.clear();
    m_profiles.push_back({"1 2 3", 0});
    m_profiles.push_back({"555555", 1});
    m_profiles.push_back({"ALEX", 2});
    m_selectedProfile = 2; // Default to ALEX
    m_newPlayerName = "PLAYER 4";
}

MenuManager::~MenuManager()
{
    Shutdown();
}

void MenuManager::LoadLocFile(const char *path)
{
    size_t sz = 0;
    uint8_t *data = (uint8_t*)VFS_ReadFile(path, &sz);
    if (!data || sz < 64) {
        if (data) VFS_FreeFile(data);
        return;
    }

    if (memcmp(data, "LOCH", 4) != 0) {
        VFS_FreeFile(data);
        return;
    }

    uint32_t num_langs = *(uint32_t*)(data + 12);
    if (num_langs == 0 || num_langs > 32) {
        VFS_FreeFile(data);
        return;
    }

    uint32_t lang0_offset = *(uint32_t*)(data + 16);
    size_t loci_pos = 16 + num_langs * 4;
    if (loci_pos + 12 > sz) {
        VFS_FreeFile(data);
        return;
    }

    uint32_t num_entries = *(uint32_t*)(data + loci_pos + 8);
    size_t entry_pos = loci_pos + 12;

    std::map<uint16_t, uint16_t> id_to_idx;
    for (uint32_t i = 0; i < num_entries && entry_pos + 4 <= sz; ++i, entry_pos += 4) {
        uint16_t sid = *(uint16_t*)(data + entry_pos);
        uint16_t sidx = *(uint16_t*)(data + entry_pos + 2);
        id_to_idx[sid] = sidx;
    }

    if (lang0_offset + 16 <= sz) {
        uint32_t num_strings = *(uint32_t*)(data + lang0_offset + 12);
        const uint32_t *offsets = (const uint32_t*)(data + lang0_offset + 16);
        if (lang0_offset + 16 + num_strings * 4 <= sz) {
            for (auto &pair : id_to_idx) {
                uint16_t sid = pair.first;
                uint16_t sidx = pair.second;
                if (sidx < num_strings) {
                    size_t str_off = lang0_offset + offsets[sidx];
                    if (str_off < sz) {
                        const char *s = (const char*)(data + str_off);
                        size_t max_len = sz - str_off;
                        size_t len = 0;
                        while (len < max_len && s[len] != '\0') {
                            len++;
                        }
                        m_locStrings[sid] = std::string(s, len);
                    }
                }
            }
        }
    }

    VFS_FreeFile(data);
}

void MenuManager::Init()
{
    // Load layouts
    LoadLayout("FEDATA/Layouts/GameSetup.lay", m_gameSetupLay);
    LoadLayout("FEDATA/Layouts/ScreenMovieOval.lay", m_screenMovieOvalLay);
    LoadLayout("FEDATA/Layouts/ScreenOptionOval.lay", m_screenOptionOvalLay);
    LoadLayout("FEDATA/Layouts/bottombar.lay", m_bottomBarLay);
    LoadLayout("FEDATA/Layouts/selectname.lay", m_selectNameLay);
    LoadLayout("FEDATA/Layouts/createplayer.lay", m_createPlayerLay);
    LoadLayout("FEDATA/Layouts/singleplayer.lay", m_singlePlayerLay);

    // Initialize localized string table with authentic defaults
    m_locStrings[12400] = "main menu";
    m_locStrings[12402] = "singleplayer";
    m_locStrings[12403] = "multiplayer";
    m_locStrings[12404] = "evolution...";
    m_locStrings[12405] = "load game";
    m_locStrings[12406] = "porsche chronicle...";
    m_locStrings[12407] = "credits...";
    m_locStrings[12409] = "factory driver...";
    m_locStrings[12413] = "load replay";
    m_locStrings[15308] = "SELECT USER:";
    m_locStrings[15303] = "create player";
    m_locStrings[15300] = "remove";
    m_locStrings[15306] = "continue";
    m_locStrings[20000] = "enter name:";
    m_locStrings[20001] = "cancel";
    m_locStrings[20002] = "done";
    m_locStrings[21200] = "SELECT YOUR DRIVER:";
    m_locStrings[10500] = "exit";
    m_locStrings[10501] = "back";
    m_locStrings[10503] = "options...";
    m_locStrings[10504] = "ACCOUNT";
    m_locStrings[15700] = "knockout...";
    m_locStrings[15701] = "cancel";
    m_locStrings[15704] = "quick race...";
    m_locStrings[15705] = "quick knockout...";
    m_locStrings[15706] = "s i n g l e   p l a y e r";
    m_locStrings[15707] = "difficulty";
    m_locStrings[450] = "beginner";
    m_locStrings[451] = "advanced";
    m_locStrings[452] = "expert";
    m_locStrings[15001] = "single race";
    m_locStrings[15002] = "car compare...";
    m_locStrings[15003] = "location";
    m_locStrings[15004] = "opponents";
    m_locStrings[15005] = "opponents";
    m_locStrings[15006] = "quick race";
    m_locStrings[15007] = "car";
    m_locStrings[15008] = "color";
    m_locStrings[15011] = "location setup...";
    m_locStrings[15012] = "settings";

    // Fallback options strings
    m_locStrings[14102] = "audio";
    m_locStrings[14101] = "controllers";
    m_locStrings[14100] = "cameras";
    m_locStrings[14104] = "graphics";
    m_locStrings[14103] = "display";
    m_locStrings[1175] = "Modify the audio settings";
    m_locStrings[1176] = "Modify the controller settings";
    m_locStrings[1177] = "Modify the camera settings";
    m_locStrings[1178] = "Modify the graphics settings";
    m_locStrings[1179] = "Modify the display settings";
    m_locStrings[11505] = "game controls";
    m_locStrings[11507] = "advanced controls";
    m_locStrings[11500] = "force feedback";
    m_locStrings[11504] = "predefined keys";
    m_locStrings[11501] = "deadzone";
    m_locStrings[13001] = "settings";
    m_locStrings[13000] = "advanced settings";

    // Load authentic layouts
    LoadLayout("FEDATA/Layouts/QuickRace.lay", m_quickRaceLay);

    // Load authentic strings from festrings.loc (overrides defaults if present)
    LoadLocFile("FEDATA/Locale/festrings.loc");

    // Load authentic fonts
    LoadFont("Univers7b.ffn");
    LoadFont("Univers8b.ffn");
    LoadFont("Univers10b.ffn");
    LoadFont("Univers14b.ffn");
    LoadFont("Univers17b.ffn");
    LoadFont("Universc11b.ffn");

    // Initialize authentic 3D rotating garage
    FEGarage3D_Init();

    m_profiles.clear();
    m_profiles.push_back({"1 2 3", 0});
    m_profiles.push_back({"555555", 1});
    m_profiles.push_back({"ALEX", 2});
    m_selectedProfile = 2;
    m_newPlayerAvatar = 0;
    m_newPlayerName = "PLAYER 4";
    FEGarage3D_SetLicensePlateText("ALEX");

    m_difficulty = 1; // advanced default matching reference video
    m_hoverSingleplayerButton = -1;
    AI_SetDifficulty(m_difficulty);

    ResetKeyBindings();
    m_creditsLines.clear();
    for (int sid = 6025; sid <= 6452; ++sid) {
        const char *ln = GetLocalizedString(sid, nullptr);
        if (ln) {
            m_creditsLines.push_back(ln);
        }
    }
    Audio_Init();
    ApplyAudioSettings();

    m_quickRaceCarIndex = 0;
    m_quickRaceColorIndex = 8; // Zenith Blue Metallic matching nfs5-2026-10-21_07.35.06.mp4
    m_quickRaceLocationIndex = 0; // Normandie
    m_quickRaceOpponentsCount = 7; // 7 opponents (8 cars total) matching nfs5-2026-10-21_07.35.06.mp4
    m_hoverQuickRaceControl = -1;
    FEGarage3D_SetCarColor(0xFF009FFF);
    FEGarage3D_SetCarVariant(m_quickRaceCarIndex, m_raceRoofOpen ? 1 : 0);
    AI_SetOpponentCount(7);
    m_playerRank = 8;
    InitInRaceOpponents();

    const char *initState = getenv("NFS5_INITIAL_STATE");
    if (initState && strcmp(initState, "mainmenu") == 0) {
        SetState(SCREEN_MAIN_MENU);
    } else if (initState && strcmp(initState, "credits") == 0) {
        SetState(SCREEN_CREDITS);
    } else if (initState && strcmp(initState, "chronicle") == 0) {
        SetState(SCREEN_CHRONICLE);
    } else if (initState && strcmp(initState, "singleplayer") == 0) {
        SetState(SCREEN_SINGLEPLAYER);
    } else if (initState && strcmp(initState, "quickrace") == 0) {
        SetState(SCREEN_QUICK_RACE);
    } else if (initState && strcmp(initState, "loading") == 0) {
        SetState(SCREEN_RACE_LOADING);
    } else if (initState && strcmp(initState, "race") == 0) {
        SetState(SCREEN_IN_RACE);
    } else if (initState && strcmp(initState, "options") == 0) {
        SetState(SCREEN_OPTIONS);
        const char *initTab = getenv("NFS5_OPTIONS_TAB");
        if (initTab) m_optionsTab = atoi(initTab);
        const char *initSubTab = getenv("NFS5_OPTIONS_SUBTAB");
        if (initSubTab) m_optionsSubTab = atoi(initSubTab);
    } else {
        SetState(SCREEN_SELECT_NAME);
    }
}

void MenuManager::Shutdown()
{
    FEGarage3D_Shutdown();
    m_selectedCamera = 0;
    m_raceReverse = false;
    m_mainNoticeActive = false;
    m_rebindingRow = -1;

    for (auto &pair : m_textureCache) {
        if (pair.second) {
            THRASH_tfree((THRASHTEXTURE*)pair.second);
        }
    }
    m_textureCache.clear();
    m_textureSizes.clear();

    for (auto &pair : m_fonts) {
        if (pair.second.thrash_tex) {
            THRASH_tfree((THRASHTEXTURE*)pair.second.thrash_tex);
            pair.second.thrash_tex = nullptr;
        }
    }
    m_fonts.clear();

    if (m_garageBgTex) {
        THRASH_tfree((THRASHTEXTURE*)m_garageBgTex);
        m_garageBgTex = nullptr;
    }

}

bool MenuManager::LoadLayout(const std::string &filename, LayoutDef &outLayout)
{
    outLayout.filename = filename;
    outLayout.controls.clear();

    size_t sz = 0;
    void *buf = VFS_ReadFile(filename.c_str(), &sz);
    if (!buf) {
        fprintf(stderr, "FELayout: Failed to open layout %s\n", filename.c_str());
        return false;
    }

    std::string content((const char*)buf, sz);
    VFS_FreeFile(buf);

    std::stringstream ss(content);
    std::string line;
    ControlDef curControl;
    bool inControl = false;

    while (std::getline(ss, line)) {
        TrimString(line);
        if (line.empty() || line[0] == ';' || line[0] == '#') continue;

        if (line.front() == '[' && line.back() == ']') {
            if (inControl) {
                outLayout.controls.push_back(curControl);
            }
            curControl = ControlDef();
            curControl.sectionName = line.substr(1, line.length() - 2);
            curControl.align = 0;
            curControl.color = 0xFFFFFFFF;
            curControl.cUL = curControl.cUR = curControl.cBL = curControl.cBR = 0xFFFFFFFF;
            curControl.mainColor = 0xFFBC0000;
            curControl.hoverColor = 0xFFFFBB00;
            curControl.disabledColor = 0x30FF0000;
            curControl.horizontal = -1;
            curControl.shapeIndex = 0;
            curControl.flip = 0;
            curControl.ournumber = 0;
            curControl.stemleftheight = 0;
            curControl.stemrightheight = 0;
            inControl = true;
            continue;
        }

        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;

        std::string key = line.substr(0, eq);
        std::string val = line.substr(eq + 1);
        TrimString(key);
        TrimString(val);

        if (key == "id") curControl.typeId = val;
        else if (key == "name") curControl.name = val;
        else if (key == "screen") outLayout.screenType = val;
        else if (key == "pos" || key == "posx") {
            size_t comma = val.find(',');
            if (comma != std::string::npos) {
                curControl.x = atoi(val.substr(0, comma).c_str());
                curControl.y = atoi(val.substr(comma + 1).c_str());
            } else {
                curControl.x = atoi(val.c_str());
            }
        }
        else if (key == "posy") curControl.y = atoi(val.c_str());
        else if (key == "size") {
            size_t comma = val.find(',');
            if (comma != std::string::npos) {
                curControl.width = atoi(val.substr(0, comma).c_str());
                curControl.height = atoi(val.substr(comma + 1).c_str());
            }
        }
        else if (key == "width") curControl.width = atoi(val.c_str());
        else if (key == "height") curControl.height = atoi(val.c_str());
        else if (key == "color" || key == "col") curControl.color = ParseColor(val);
        else if (key == "cUL") curControl.cUL = ParseColor(val);
        else if (key == "cUR") curControl.cUR = ParseColor(val);
        else if (key == "cBL") curControl.cBL = ParseColor(val);
        else if (key == "cBR") curControl.cBR = ParseColor(val);
        else if (key == "maincolor") curControl.mainColor = ParseColor(val, 0xFFBC0000);
        else if (key == "hovercolor") curControl.hoverColor = ParseColor(val, 0xFFFFBB00);
        else if (key == "disabledcolor") curControl.disabledColor = ParseColor(val, 0x30FF0000);
        else if (key == "horizontal") curControl.horizontal = atoi(val.c_str());
        else if (key == "fontPathName") curControl.fontPathName = val;
        else if (key == "stringID") curControl.stringID = atoi(val.c_str());
        else if (key == "align") curControl.align = atoi(val.c_str());
        else if (key == "destination") curControl.destination = val;
        else if (key == "callback") curControl.callback = val;
        else if (key == "shapePathName") curControl.shapePathName = val;
        else if (key == "shapeIndex") curControl.shapeIndex = atoi(val.c_str());
        else if (key == "flip") curControl.flip = atoi(val.c_str());
        else if (key == "ournumber") curControl.ournumber = atoi(val.c_str());
        else if (key == "stemleftheight") curControl.stemleftheight = atoi(val.c_str());
        else if (key == "stemrightheight") curControl.stemrightheight = atoi(val.c_str());
    }

    if (inControl) {
        outLayout.controls.push_back(curControl);
    }

    return true;
}

FFNFont* MenuManager::LoadFont(const std::string &path)
{
    std::string key = path;
    size_t lastSlash = key.find_last_of("/\\");
    if (lastSlash != std::string::npos) {
        key = key.substr(lastSlash + 1);
    }

    auto it = m_fonts.find(key);
    if (it != m_fonts.end() && it->second.loaded) {
        return &it->second;
    }

    FFNFont &target = m_fonts[key];
    target.path = "FEDATA/Art/" + key;

    size_t sz = 0;
    uint8_t *data = (uint8_t*)VFS_ReadFile(target.path.c_str(), &sz);
    if (!data || sz < 32 || memcmp(data, "FNTF", 4) != 0) {
        if (data) VFS_FreeFile(data);
        return &target;
    }

    uint32_t data_offset = *(uint32_t*)(data + 28); // offset 0x1C

    // Parse glyph descriptors between 0x20 and data_offset
    for (size_t pos = 0x20; pos + 11 <= data_offset && pos + 11 <= sz; pos += 11) {
        uint16_t ch = *(uint16_t*)(data + pos);
        if (ch < 256) {
            FFNFont::Glyph &g = target.glyphs[ch];
            g.ch = ch;
            g.w = data[pos + 2];
            g.h = data[pos + 3];
            g.u = *(uint16_t*)(data + pos + 4);
            g.v = *(uint16_t*)(data + pos + 6);
            g.adv = data[pos + 8];
            g.bx = (int8_t)data[pos + 9];
            g.by = (int8_t)data[pos + 10];
        }
    }

    // Atlas header at data_offset
    if (data_offset + 16 <= sz) {
        target.atlas_w = *(uint16_t*)(data + data_offset + 4);
        target.atlas_h = *(uint16_t*)(data + data_offset + 6);
        if (target.atlas_w <= 0) target.atlas_w = 128;
        if (target.atlas_h <= 0) target.atlas_h = 105;

        size_t pixel_bytes = (size_t)target.atlas_w * target.atlas_h / 2;
        const uint8_t *raw_pixels = data + data_offset + 16;

        if (data_offset + 16 + pixel_bytes <= sz) {
            std::vector<uint32_t> rgba(target.atlas_w * target.atlas_h, 0);
            int pitch = target.atlas_w / 2;

            for (int py = 0; py < target.atlas_h; ++py) {
                for (int px = 0; px < target.atlas_w; ++px) {
                    uint8_t b = raw_pixels[py * pitch + (px / 2)];
                    uint8_t nibble = (px % 2 == 0) ? (b >> 4) : (b & 0x0F);
                    uint32_t alpha = (uint32_t)(nibble * 17);
                    rgba[py * target.atlas_w + px] = (alpha << 24) | 0x00FFFFFF;
                }
            }

            THRASHTEXTURE *tex = THRASH_talloc(target.atlas_w, target.atlas_h, THRASHPF_ARGB8888, 1, NULL);
            if (tex) {
                THRASH_tupdate(tex, rgba.data(), target.atlas_w * 4);
                target.thrash_tex = tex;
                target.loaded = true;
            }
        }
    }

    VFS_FreeFile(data);
    return &target;
}

void* MenuManager::LoadTextureFSH(const std::string &path, int shapeIndex, int *outW, int *outH)
{
    char key[256];
    snprintf(key, sizeof(key), "%s:%d", path.c_str(), shapeIndex);
    auto it = m_textureCache.find(key);
    if (it != m_textureCache.end()) {
        if (outW && outH) {
            auto &sz = m_textureSizes[key];
            *outW = sz.first;
            *outH = sz.second;
        }
        return it->second;
    }

    std::string fullPath = path;
    if (fullPath.find("FEDATA") == std::string::npos && fullPath.find('/') == std::string::npos) {
        fullPath = "FEDATA/Art/" + path;
    }

    FSHContainer *fsh = FSH_Open(fullPath.c_str());
    if (!fsh) {
        fprintf(stderr, "FELayout: Could not load FSH: %s\n", fullPath.c_str());
        return nullptr;
    }

    int count = FSH_GetImageCount(fsh);
    if (shapeIndex < 0 || shapeIndex >= count) {
        shapeIndex = 0;
    }

    FSHImage *img = FSH_GetImage(fsh, shapeIndex);
    if (!img) {
        FSH_Close(fsh);
        return nullptr;
    }

    THRASHTEXTURE *tex = FSH_CreateThrashTexture(img);
    int w = img->width;
    int h = img->height;

    // Cache texture for all images in container
    for (int i = 0; i < count; ++i) {
        FSHImage *item = FSH_GetImage(fsh, i);
        if (item) {
            char itemKey[256];
            snprintf(itemKey, sizeof(itemKey), "%s:%d", path.c_str(), i);
            if (m_textureCache.find(itemKey) == m_textureCache.end()) {
                THRASHTEXTURE *itemTex = (i == shapeIndex) ? tex : FSH_CreateThrashTexture(item);
                m_textureCache[itemKey] = itemTex;
                m_textureSizes[itemKey] = {item->width, item->height};
            }
            // Detach texture from FSH container so FSH_Close won't free it
            item->thrash_tex = nullptr;
        }
    }

    FSH_Close(fsh);

    if (outW) *outW = w;
    if (outH) *outH = h;
    return tex;
}

const char* MenuManager::GetLocalizedString(int stringID, const char *fallback)
{
    auto it = m_locStrings.find(stringID);
    if (it != m_locStrings.end()) {
        return it->second.c_str();
    }
    return fallback;
}

int MenuManager::GetStringWidth(FFNFont *font, const char *text)
{
    if (!font || !text) return 0;
    int w = 0;
    for (const char *p = text; *p; ++p) {
        uint8_t ch = (uint8_t)*p;
        const FFNFont::Glyph &g = font->glyphs[ch];
        w += (g.adv > 0) ? g.adv : 6;
    }
    return w;
}

void MenuManager::DrawString(FFNFont *font, int x, int y, const char *text, uint32_t color, int align)
{
    if (!font || !font->loaded || !font->thrash_tex || !text || !text[0]) return;

    int totalW = GetStringWidth(font, text);
    int curX = x;
    if (align == 1) {
        curX -= totalW / 2;
    } else if (align == 2) {
        curX -= totalW;
    }

    float invW = 1.0f / (float)font->atlas_w;
    float invH = 1.0f / (float)font->atlas_h;

    for (const char *p = text; *p; ++p) {
        uint8_t ch = (uint8_t)*p;
        const FFNFont::Glyph &g = font->glyphs[ch];

        if (g.w > 0 && g.h > 0) {
            float gx = (float)(curX + g.bx);
            float gy = (float)(y + g.by);
            float u0 = (float)g.u * invW;
            float v0 = (float)g.v * invH;
            float u1 = (float)(g.u + g.w) * invW;
            float v1 = (float)(g.v + g.h) * invH;

            DrawTexturedQuad(gx, gy, (float)g.w, (float)g.h,
                             (THRASHTEXTURE*)font->thrash_tex,
                             u0, v0, u1, v1, color);
        }

        curX += (g.adv > 0) ? g.adv : 6;
    }
}

void MenuManager::ResetKeyBindings()
{
    m_keyBindings[0] = 1073741906; // accelerate: Up Arrow
    m_keyBindings[1] = 1073741905; // brake: Down Arrow
    m_keyBindings[2] = ' ';        // hand brake: Space
    m_keyBindings[3] = 1073741904; // steer left: Left Arrow
    m_keyBindings[4] = 1073741903; // steer right: Right Arrow
    m_keyBindings[5] = 'e';        // shift up
    m_keyBindings[6] = 'q';        // shift down
    m_keyBindings[7] = 'r';        // reset car
    m_keyBindings[8] = 'c';        // camera cycle
    m_keyBindings[9] = 'b';        // look behind
    m_rebindingRow = -1;
}

void MenuManager::ApplyAudioSettings()
{
    Audio_SetVolumes(m_optVolMusic, m_optVolSfx, m_optVolEngine, m_optVolSpeech, m_optVolAmbient);
    Audio_SetQuality(m_optAudioQuality, m_opt3DAudio ? 1 : 0);
}

void MenuManager::CheckHoverAudio()
{
    int sig = -1;
    if (m_state == SCREEN_MAIN_MENU && m_hoverMenuButton >= 0) sig = 100 + m_hoverMenuButton;
    else if (m_state == SCREEN_SINGLEPLAYER && m_hoverSingleplayerButton >= 0) sig = 200 + m_hoverSingleplayerButton;
    else if (m_state == SCREEN_QUICK_RACE && m_hoverQuickRaceControl >= 0) sig = 300 + m_hoverQuickRaceControl;
    else if (m_state == SCREEN_QUICK_RACE_SETTINGS && m_hoverSettingsRow >= 0) sig = 400 + m_hoverSettingsRow;
    else if (m_state == SCREEN_OPTIONS) {
        if (m_hoverOptionsTab >= 0) sig = 500 + m_hoverOptionsTab;
        else if (m_hoverOptionsSubTab >= 0) sig = 520 + m_hoverOptionsSubTab;
        else if (m_hoverGraphicsRow >= 0) sig = 540 + m_hoverGraphicsRow;
        else if (m_hoverDisplayRow >= 0) sig = 560 + m_hoverDisplayRow;
        else if (m_hoverControllerRow >= 0) sig = 580 + m_hoverControllerRow;
    } else if (m_state == SCREEN_CHRONICLE && m_hoverChronicleBtn >= 0) sig = 600 + m_hoverChronicleBtn;
    else if (m_state == SCREEN_IN_RACE && m_racePaused && m_hoverPauseItem >= 0) sig = 700 + m_hoverPauseItem;
    else if (m_state == SCREEN_RACE_RESULTS && m_hoverResultsButton >= 0) sig = 800 + m_hoverResultsButton;
    else if (m_mouseY >= 450 && m_mouseY <= 480) {
        if (m_mouseX >= 5 && m_mouseX <= 80) sig = 900;
        else if (m_mouseX >= 320 && m_mouseX <= 385) sig = 901;
        else if (m_mouseX >= 435 && m_mouseX <= 535) sig = 902;
        else if (m_mouseX >= 580 && m_mouseX <= 640) sig = 903;
    }

    if (sig >= 0 && sig != m_lastHoverSig && m_state != SCREEN_IN_RACE) {
        Audio_PlayUISound(AUDIO_UI_HOVER);
    }
    m_lastHoverSig = sig;
}

void MenuManager::SetState(ScreenState newState)
{
    m_state = newState;
    m_mainNoticeActive = false;
    m_carDropdownOpen = false;
    m_colorDropdownOpen = false;
    m_trackDropdownOpen = false;
    m_oppDropdownOpen = false;
    m_rebindingRow = -1;
    if (m_state != SCREEN_IN_RACE) {
        Audio_UpdateEngine(0, 900.0f, 0.0f, 0.0f, 6800.0f);
        Audio_UpdateSurface(0, 0.0f, 0.0f, 0.0f);
        Audio_UpdateWorldAmbient(0, 0.0f, 0.0f, 0.0f);
    }
    if (m_state == SCREEN_CREDITS) {
        FEGarage3D_SetRenderCar(0);
        FE_Credits_Init();
        m_creditsScrollY = 160.0f;
    } else if (m_state == SCREEN_CHRONICLE) {
        FEGarage3D_SetRenderCar(0);
        FEChronicle_InitTimeline();
        FEChronicle_SelectEntry(m_chronicleEra * 10);
    }
    if (m_state == SCREEN_CREATE_PLAYER) {
        char defaultName[32];
        snprintf(defaultName, sizeof(defaultName), "PLAYER %d", (int)m_profiles.size() + 1);
        m_newPlayerName = defaultName;
        m_newPlayerAvatar = 0;
    } else if (m_state == SCREEN_QUICK_RACE) {
        FEGarage3D_SetRenderCar(1);
        FEGarage3D_SetOrbitYaw(-0.54f);
        const char *envAngle = getenv("NFS5_TURNTABLE_ANGLE");
        if (envAngle) {
            FEGarage3D_SetTurntableAngle((float)atof(envAngle));
        } else {
            FEGarage3D_SetTurntableAngle(0.58f);
        }
        const char *envAutoRot = getenv("NFS5_AUTO_ROTATE");
        if (envAutoRot) {
            FEGarage3D_SetAutoRotate(atoi(envAutoRot) != 0);
        }
        const char *envDoors = getenv("NFS5_DOORS_OPEN");
        if (envDoors && atoi(envDoors) != 0) {
            FEGarage3D_SetDoorsImmediate(1.0f);
        }
        const char *envDriver = getenv("NFS5_DOOR_DRIVER");
        if (envDriver && atoi(envDriver) != 0) {
            FEGarage3D_SetPartOpenImmediate(0, 1.0f);
        }
        const char *envHood = getenv("NFS5_HOOD_OPEN");
        if (envHood && atoi(envHood) != 0) {
            FEGarage3D_SetPartOpenImmediate(2, 1.0f);
        }
        const char *envTrunk = getenv("NFS5_TRUNK_OPEN");
        if (envTrunk && atoi(envTrunk) != 0) {
            FEGarage3D_SetPartOpenImmediate(3, 1.0f);
        }
        SetQuickRaceColorIndex(m_quickRaceColorIndex);
        FEGarage3D_SetCarVariant(m_quickRaceCarIndex % 7, m_raceRoofOpen ? 1 : 0);
        if (m_selectedProfile >= 0 && m_selectedProfile < (int)m_profiles.size()) {
            FEGarage3D_SetLicensePlateText(m_profiles[m_selectedProfile].name.c_str());
        }
    } else if (m_state == SCREEN_RACE_LOADING) {
        FEGarage3D_SetRenderCar(0);
        AI_SetDifficulty(m_difficulty);
        AI_SetOpponentCount(m_quickRaceOpponentsCount);
        FETrackSelect_SelectTrack(m_quickRaceLocationIndex + 1);
        FETrackSelect_SetLaps(m_raceTotalLaps);
        TrackSelect_SetSelectedTrack(m_quickRaceLocationIndex + 1);
        m_raceLoadingProgress = 0.0f;
        m_raceLoadingStartTick = Timer_GetTicksMs();
    } else if (m_state == SCREEN_QUICK_RACE_SETTINGS) {
        FEGarage3D_SetRenderCar(1);
        FEGarage3D_SetCarColor(GetCurrentCarColor());
        FEGarage3D_SetCarVariant(m_quickRaceCarIndex % 7, m_raceRoofOpen ? 1 : 0);
        m_hoverSettingsRow = -1;
    } else if (m_state == SCREEN_RACE_RESULTS) {
        FEGarage3D_SetRenderCar(0);
        m_racePaused = false;
        m_racePauseConfirmQuit = false;
        m_hoverResultsButton = -1;
    } else if (m_state == SCREEN_IN_RACE) {
        if (m_optionsReturnState == SCREEN_IN_RACE) {
            m_optionsReturnState = SCREEN_MAIN_MENU;
            m_racePaused = true;
            m_racePauseConfirmQuit = false;
            return;
        }
        NormandieTrack3D_SetReverse(m_raceReverse ? 1 : 0);
        NormandieTrack3D_SetRenderOptions(m_optSkyRendering,
                                          m_optViewDistance == 0 ? 0.65f : (m_optViewDistance == 1 ? 0.85f : 1.0f));
        NormandieTrack3D_Init();
        FEGarage3D_SetRenderCar(0);
        FEGarage3D_SetCarColor(GetCurrentCarColor());
        FEGarage3D_SetCarVariant(m_quickRaceCarIndex % 7, m_raceRoofOpen ? 1 : 0);
        FEGarage3D_SetHeadlights(m_optHeadlights);
        PhysParts_Init();
        PhysParts_LoadSimFile(s_quickRaceCarSims[m_quickRaceCarIndex % 7]);
        CarSpecs_Init();
        BWorld_Init();
        BWorld_LoadTrackBin(m_quickRaceLocationIndex + 1);
        AI_SetOpponentCount(m_quickRaceOpponentsCount);
        Race_Init();
        Race_StartCountdown();
        RaceFinish_Init(std::min(m_quickRaceOpponentsCount, 7) + 1);
        RaceResult_Init();
        Audio_Init();
        ApplyAudioSettings();
        m_inRaceTime = 0.0f;
        m_playerCarSpeed = 0.0f;
        m_playerCarRPM = 1000.0f;
        m_playerCarGear = 1;
        m_playerCarX = 0.0f;
        m_playerCarZ = 0.0f;
        m_playerCarSteer = 0.0f;
        m_playerWheelRot = 0.0f;
        m_cameraMode = (m_selectedCamera >= 0 && m_selectedCamera <= 3) ? m_selectedCamera : 0;
        m_camInitialized = false;
        m_raceCinematicActive = true;
        m_raceCinematicTime = 0.0f;
        m_keyAccelerate = false;
        m_keyBrake = false;
        m_keySteerLeft = false;
        m_keySteerRight = false;
        m_keyLookBack = false;
        m_raceCountdownActive = true;
        m_raceCountdownTimer = 4.0f;
        m_raceCountdownDigit = 3;
        m_damageDrivetrain = 0.0f;
        m_damageSteering = 0.0f;
        m_damageBody = 0.0f;
        m_damageHandling = 0.0f;
        m_wrongWayActive = false;
        m_wrongWayBlink = 0.0f;
        m_headBobX = 0.0f;
        m_headBobY = 0.0f;
        m_collisionImpact = 0.0f;
        m_racePaused = false;
        m_racePauseConfirmQuit = false;
        m_hoverPauseItem = -1;
        m_hoverPauseConfirmItem = -1;
        m_playerLap = 1;
        m_currentLapTime = 0.0f;
        m_bestLapTime = 0.0f;
        m_lastLapTime = 0.0f;
        m_splitDisplayTimer = 0.0f;
        m_raceFinished = false;
        m_raceFinishTimer = 0.0f;
        m_hoverResultsButton = -1;
        m_carResetCooldown = 0.0f;
        m_lastShiftTime = 0.0f;
        m_lastCountdownTone = -1;
        m_engineAudioAccum = 0.0f;
        m_surfaceFriction = 1.0f;
        InitInRaceOpponents();
        const char *skipCd = getenv("NFS5_SKIP_COUNTDOWN");
        if (skipCd && atoi(skipCd) != 0) {
            m_raceCinematicActive = false;
            m_raceCountdownActive = false;
            m_raceCountdownDigit = -1;
            m_playerCarSpeed = 62.0f;
            m_playerCarRPM = 5200.0f;
            m_inRaceTime = 8.50f;
            Race_Update(4.5f);
        }
        const char *envCam = getenv("NFS5_CAMERA_MODE");
        if (envCam) {
            m_cameraMode = atoi(envCam);
        }
        const char *envDmg = getenv("NFS5_TEST_DAMAGE");
        if (envDmg) {
            float d = (float)atof(envDmg);
            m_damageDrivetrain = d * 0.4f;
            m_damageSteering = d * 0.8f;
            m_damageBody = d * 0.9f;
            m_damageHandling = d * 0.6f;
        }
        const char *envWW = getenv("NFS5_TEST_WRONG_WAY");
        if (envWW && atoi(envWW) != 0) {
            m_wrongWayActive = true;
            m_playerCarGear = 0;
            m_playerCarSpeed = -20.0f;
            m_inRaceTime = 5.0f;
        }
        const char *envOvertake = getenv("NFS5_TEST_OVERTAKE");
        if (envOvertake && atoi(envOvertake) != 0) {
            m_playerCarZ = 20.0f;
            m_playerCarSpeed = 160.0f;
            m_inRaceTime = 10.5f;
            m_raceCountdownActive = false;
            m_raceCountdownDigit = -1;
            Race_Update(4.5f);
            UpdateLeaderboardRanks();
        }
    } else {
        FEGarage3D_SetRenderCar(0);
    }
}

void MenuManager::SetQuickRaceColorIndex(int idx)
{
    static const uint32_t s_colors[10] = {
        0xFFFF0000, // 0: Guards Red
        0xFFFFFFFF, // 1: Grand Prix White
        0xFFF8FFC5, // 2: Light Ivory / Cream
        0xFF770A00, // 3: Arena Red Metallic
        0xFFFF2222, // 4: Bright Red / Carmine
        0xFF151515, // 5: Black
        0xFFFFDE00, // 6: Speed Yellow
        0xFF0B4F26, // 7: Irish Green
        0xFF009FFF, // 8: Zenith Blue Metallic
        0xFF001F5C  // 9: Midnight Blue Metallic
    };
    if (idx < 0) idx = 0;
    m_quickRaceColorIndex = idx % 10;
    FEGarage3D_SetCarColor(s_colors[m_quickRaceColorIndex]);
}

uint32_t MenuManager::GetCurrentCarColor() const
{
    static const uint32_t s_colors[10] = {
        0xFFFF0000, // 0: Guards Red
        0xFFFFFFFF, // 1: Grand Prix White
        0xFFF8FFC5, // 2: Light Ivory / Cream
        0xFF770A00, // 3: Arena Red Metallic
        0xFFFF2222, // 4: Bright Red / Carmine
        0xFF151515, // 5: Black
        0xFFFFDE00, // 6: Speed Yellow
        0xFF0B4F26, // 7: Irish Green
        0xFF009FFF, // 8: Zenith Blue Metallic
        0xFF001F5C  // 9: Midnight Blue Metallic
    };
    int idx = m_quickRaceColorIndex;
    if (idx < 0) idx = 0;
    return s_colors[idx % 10];
}

void MenuManager::InitInRaceOpponents()
{
    // Authentic 7 opponents matching nfs5-2026-10-21_07.35.06.mp4
    // 0: Swift (Cyan)
    // 1: Skid (Red)
    // 2: Gearhead (Dark Blue)
    // 3: Nitro (Cyan)
    // 4: Franky (White)
    // 5: Burnout (Cream)
    // 6: Deuce (Medium Blue)
    static const struct {
        const char *name;
        uint32_t color;
        float startDist;
        float latOffset;
        float initialSpeed;
        float targetSpeed;
    } s_initOpponents[7] = {
        { "Swift",    0xFF00BFFF, 72.0f, -0.30f, 146.0f, 155.0f },
        { "Skid",     0xFFD01010, 62.0f,  0.25f, 148.0f, 175.0f },
        { "Gearhead", 0xFF003080, 52.0f, -0.20f, 143.0f, 152.0f },
        { "Nitro",    0xFF00BFFF, 42.0f,  0.30f, 141.0f, 160.0f },
        { "Franky",   0xFFFFFFFF, 32.0f, -0.35f, 139.0f, 166.0f },
        { "Burnout",  0xFFFFF0A0, 22.0f,  0.20f, 136.0f, 150.0f },
        { "Deuce",    0xFF1050A0, 12.0f, -0.25f, 133.0f, 145.0f }
    };

    for (int i = 0; i < 7; ++i) {
        snprintf(m_opponents[i].name, sizeof(m_opponents[i].name), "%s", s_initOpponents[i].name);
        m_opponents[i].color = s_initOpponents[i].color;
        m_opponents[i].trackDist = s_initOpponents[i].startDist;
        m_opponents[i].lateralOffset = s_initOpponents[i].latOffset;
        m_opponents[i].speedKmh = s_initOpponents[i].initialSpeed;
        m_opponents[i].targetSpeedKmh = s_initOpponents[i].targetSpeed;
        m_opponents[i].splitDiff = 0.0f;
        m_opponents[i].currentRank = i + 1;
        m_opponents[i].isPlayer = false;
    }
    m_playerRank = std::min(m_quickRaceOpponentsCount, 7) + 1;
    UpdateLeaderboardRanks();
}

void MenuManager::UpdateInRaceOpponents(float dt)
{
    if (dt <= 0.0f) return;
    int oppCount = std::min(m_quickRaceOpponentsCount, 7);
    int diff = AI_GetDifficulty();
    float diffScale = (diff <= 0) ? 0.82f : ((diff == 1) ? 1.00f : 1.16f);
    float trackLen = NormandieTrack3D_GetTotalLength();
    if (trackLen < 100.0f) trackLen = 12000.0f;
    float finishDist = trackLen * (float)std::max(1, m_raceTotalLaps);

    for (int i = 0; i < oppCount; ++i) {
        float desiredKmh = m_opponents[i].targetSpeedKmh * diffScale;
        if (!m_raceFinished && m_inRaceTime > 3.0f) {
            float gap = m_playerCarZ - m_opponents[i].trackDist;
            if (gap > 120.0f) desiredKmh *= 1.08f;
            else if (gap < -220.0f) desiredKmh *= 0.94f;
        }
        // Accelerate smoothly toward difficulty-scaled target speed
        m_opponents[i].speedKmh += (desiredKmh - m_opponents[i].speedKmh) * 0.25f * dt;
        float prevDist = m_opponents[i].trackDist;
        m_opponents[i].trackDist += (m_opponents[i].speedKmh / 3.6f) * dt;
        // Lane curvature / gentle weaving
        m_opponents[i].lateralOffset += sinf(m_inRaceTime * 0.6f + (float)i * 1.3f) * 0.04f * dt;
        if (m_opponents[i].lateralOffset > 0.8f) m_opponents[i].lateralOffset = 0.8f;
        if (m_opponents[i].lateralOffset < -0.8f) m_opponents[i].lateralOffset = -0.8f;

        if (prevDist < finishDist && m_opponents[i].trackDist >= finishDist) {
            float avgLap = m_inRaceTime / (float)std::max(1, m_raceTotalLaps);
            RaceFinish_OnCrossFinishLine(i + 1, m_inRaceTime, avgLap);
        }
    }
    UpdateLeaderboardRanks();
}

void MenuManager::UpdateLeaderboardRanks()
{
    int oppCount = std::min(m_quickRaceOpponentsCount, 7);
    int totalCars = oppCount + 1;

    struct RankEntry {
        InRaceOpponent *opp;
        float dist;
        bool isPlayer;
    };
    std::vector<RankEntry> list;
    list.reserve(totalCars);

    for (int i = 0; i < oppCount; ++i) {
        RankEntry re;
        re.opp = &m_opponents[i];
        re.dist = m_opponents[i].trackDist;
        re.isPlayer = false;
        list.push_back(re);
    }
    RankEntry pe;
    pe.opp = nullptr;
    pe.dist = m_playerCarZ;
    pe.isPlayer = true;
    list.push_back(pe);

    std::sort(list.begin(), list.end(), [](const RankEntry &a, const RankEntry &b) {
        return a.dist > b.dist;
    });

    float refSpeed = std::max(fabsf(m_playerCarSpeed), 25.0f) / 3.6f;
    for (int r = 0; r < totalCars; ++r) {
        if (list[r].isPlayer) {
            m_playerRank = r + 1;
        } else {
            list[r].opp->currentRank = r + 1;
            float diffDist = list[r].opp->trackDist - m_playerCarZ;
            list[r].opp->splitDiff = diffDist / refSpeed;
        }
    }
}

void MenuManager::DrawCornerBrackets(float cx, float cy, float w, float h, float tickLen, uint32_t color)
{
    float left = cx - w * 0.5f;
    float right = cx + w * 0.5f;
    float top = cy - h * 0.5f;
    float bottom = cy + h * 0.5f;
    float th = 2.0f;

    // Top-Left: ┌
    DrawSolidRect(left, top, tickLen, th, color);
    DrawSolidRect(left, top, th, tickLen, color);

    // Top-Right: ┐
    DrawSolidRect(right - tickLen, top, tickLen, th, color);
    DrawSolidRect(right - th, top, th, tickLen, color);

    // Bottom-Left: └
    DrawSolidRect(left, bottom - th, tickLen, th, color);
    DrawSolidRect(left, bottom - tickLen, th, tickLen, color);

    // Bottom-Right: ┘
    DrawSolidRect(right - tickLen, bottom - th, tickLen, th, color);
    DrawSolidRect(right - th, bottom - tickLen, th, tickLen, color);
}

void MenuManager::SelectProfile(int index)
{
    if (index >= 0 && index < (int)m_profiles.size()) {
        m_selectedProfile = index;
    }
}

void MenuManager::RemoveCurrentProfile()
{
    if (m_profiles.size() > 1 && m_selectedProfile >= 0 && m_selectedProfile < (int)m_profiles.size()) {
        m_profiles.erase(m_profiles.begin() + m_selectedProfile);
        if (m_selectedProfile >= (int)m_profiles.size()) {
            m_selectedProfile = (int)m_profiles.size() - 1;
        }
    }
}

void MenuManager::AddProfile(const std::string &name, int avatarIndex)
{
    std::string safeName = name;
    TrimString(safeName);
    if (safeName.empty()) {
        char buf[32];
        snprintf(buf, sizeof(buf), "PLAYER %d", (int)m_profiles.size() + 1);
        safeName = buf;
    }
    m_profiles.push_back({safeName, avatarIndex});
    m_selectedProfile = (int)m_profiles.size() - 1;
}

void MenuManager::RenderLayout(const LayoutDef &layout)
{
    for (const auto &ctrl : layout.controls) {
        if (ctrl.typeId == "NFS5.GOURAUDBOX") {
            DrawGouraudQuad((float)ctrl.x, (float)ctrl.y, (float)ctrl.width, (float)ctrl.height,
                            ctrl.cUL, ctrl.cUR, ctrl.cBL, ctrl.cBR);
        } else if (ctrl.typeId == "NFS5.Rectangle") {
            DrawSolidRect((float)ctrl.x, (float)ctrl.y, (float)ctrl.width, (float)ctrl.height, ctrl.color);
        } else if (ctrl.typeId == "NFS5.GLINTYLINE") {
            if (ctrl.horizontal == 1) {
                DrawSolidRect((float)ctrl.x, (float)ctrl.y, (float)ctrl.width, 1.0f, ctrl.color);
            } else {
                DrawSolidRect((float)ctrl.x, (float)ctrl.y, 1.0f, (float)ctrl.height, ctrl.color);
            }
        } else if (ctrl.typeId == "NFS5.OutlineRectangle" || ctrl.typeId == "NFS5.GlintyRectangle") {
            DrawOutlineRect((float)ctrl.x, (float)ctrl.y, (float)ctrl.width, (float)ctrl.height, ctrl.color);
        } else if (ctrl.typeId == "NFS5.PICTURE" && !ctrl.shapePathName.empty()) {
            int w = 0, h = 0;
            void *tex = LoadTextureFSH(ctrl.shapePathName, ctrl.shapeIndex, &w, &h);
            if (tex && w > 0 && h > 0) {
                float u0 = (ctrl.flip & 1) ? 1.0f : 0.0f;
                float u1 = (ctrl.flip & 1) ? 0.0f : 1.0f;
                float v0 = (ctrl.flip & 2) ? 1.0f : 0.0f;
                float v1 = (ctrl.flip & 2) ? 0.0f : 1.0f;
                DrawTexturedQuad((float)ctrl.x, (float)ctrl.y, (float)w, (float)h,
                                 (THRASHTEXTURE*)tex, u0, v0, u1, v1, 0xFFFFFFFF);
            }
        }
    }
}

void MenuManager::RenderMainMenuBackground()
{
    // 1. Authentic 3D rotating garage backdrop
    FEGarage3D_Render(0.016f);

    // 2. Authentic "main menu" header text (pos 6, 4) with Univers17b.ffn
    if (m_state != FERT::SCREEN_OPTIONS) {
        DrawString(LoadFont("Univers17b.ffn"), 6, 4, GetLocalizedString(12400, "main menu"), 0xFFFFFFFF, 0);
    }

    // 3. 8 Main Menu Buttons from GameSetup.lay
    if (m_state != FERT::SCREEN_OPTIONS) {
        FFNFont *btnFont = LoadFont("Univers8b.ffn");

        for (int i = 0; i < 8; ++i) {
            const auto &btn = s_mainMenuButtons[i];
            bool isHovered = (m_hoverMenuButton == i);
            bool isFeatureEnabled = (i == 0 || i == 4 || i == 5 || i == 7);

        if (m_state == SCREEN_MAIN_MENU && isFeatureEnabled) {
            RenderButtonPlate(btn.x, btn.y, btn.w, btn.h, isHovered, true);
            const char *text = GetLocalizedString(btn.stringID, btn.defaultText);
            DrawString(btnFont, (int)btn.x + 8, (int)btn.y + 2, text, isHovered ? 0xFF000000 : 0xFFFFFFFF, 0);
        } else {
            // Secondary / network modes on dark burgundy plate
            DrawOutlineRect(btn.x, btn.y, btn.w, btn.h, 0xFF000000);

            if (m_state == SCREEN_MAIN_MENU && isHovered) {
                DrawGouraudQuad(btn.x + 1.0f, btn.y + 1.0f, btn.w - 2.0f, 8.0f,
                                0xFFFFDD33, 0xFFFFDD33, 0xFFFFBB00, 0xFFFFBB00);
                DrawGouraudQuad(btn.x + 1.0f, btn.y + 9.0f, btn.w - 2.0f, 8.0f,
                                0xFFEE9900, 0xFFEE9900, 0xFFCC6600, 0xFFCC6600);
                DrawSolidRect(btn.x + 1.0f, btn.y + 1.0f, btn.w - 2.0f, 1.0f, 0xFFFFFF88);
                const char *text = GetLocalizedString(btn.stringID, btn.defaultText);
                DrawString(btnFont, (int)btn.x + 8, (int)btn.y + 2, text, 0xFF000000, 0);
            } else {
                DrawGouraudQuad(btn.x + 1.0f, btn.y + 1.0f, btn.w - 2.0f, 8.0f,
                                0xFF947D7B, 0xFF947D7B, 0xFF5A3431, 0xFF5A3431);
                DrawGouraudQuad(btn.x + 1.0f, btn.y + 9.0f, btn.w - 2.0f, 8.0f,
                                0xFF5A3431, 0xFF5A3431, 0xFF210C08, 0xFF210C08);
                DrawSolidRect(btn.x + 1.0f, btn.y + 1.0f, btn.w - 2.0f, 1.0f, 0xFFB49D9B);
                const char *text = GetLocalizedString(btn.stringID, btn.defaultText);
                uint32_t textColor = (m_state == SCREEN_MAIN_MENU || m_state == SCREEN_SINGLEPLAYER) ? 0xFFD8C2C0 : 0xFFFFFFFF;
                DrawString(btnFont, (int)btn.x + 8, (int)btn.y + 2, text, textColor, 0);
            }
        }

        // Connecting stem lines
        if (btn.stemRightHeight > 0) {
            DrawSolidRect(btn.x + btn.w - 1.0f, btn.y + btn.h, 1.0f, (float)btn.stemRightHeight, 0xFF000000);
        }
        if (btn.stemLeftHeight > 0) {
            DrawSolidRect(btn.x, btn.y + btn.h, 1.0f, (float)btn.stemLeftHeight, 0xFF000000);
        }
    }
    }
}

void MenuManager::RenderPopupCircle()
{
    int pw = 0, ph = 0;
    void *popTex = LoadTextureFSH("PopUp.fsh", 0, &pw, &ph);
    if (!popTex || pw <= 0 || ph <= 0) return;

    // PopUp.ctr: 4 quadrants of PopUp.fsh shape 0 (207x175) at center (320, 275)
    // p1: (113, 100), flip=0
    DrawTexturedQuad(113.0f, 100.0f, 207.0f, 175.0f, (THRASHTEXTURE*)popTex, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);

    // p2: (320, 100), flip=1 (horizontal flip)
    DrawTexturedQuad(320.0f, 100.0f, 207.0f, 175.0f, (THRASHTEXTURE*)popTex, 1.0f, 0.0f, 0.0f, 1.0f, 0xFFFFFFFF);

    // p3: (113, 275), flip=2 (vertical flip)
    DrawTexturedQuad(113.0f, 275.0f, 207.0f, 175.0f, (THRASHTEXTURE*)popTex, 0.0f, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);

    // p4: (320, 275), flip=3 (horizontal + vertical flip)
    DrawTexturedQuad(320.0f, 275.0f, 207.0f, 175.0f, (THRASHTEXTURE*)popTex, 1.0f, 1.0f, 0.0f, 0.0f, 0xFFFFFFFF);
}

void MenuManager::RenderMovieCircle()
{
    // 0. Dark solid oval background from MovieOval.fsh (shapes 5 and 6: dov1 and dov2)
    int dw = 0, dh = 0;
    void *dov1 = LoadTextureFSH("MovieOval.fsh", 5, &dw, &dh);
    void *dov2 = LoadTextureFSH("MovieOval.fsh", 6, &dw, &dh);
    if (dov1 && dov2) {
        // sec 8: (320, 274), shape 5, flip 3
        DrawTexturedQuad(320.0f, 274.0f, 231.0f, 225.0f, (THRASHTEXTURE*)dov1, 1.0f, 1.0f, 0.0f, 0.0f, 0xFFFFFFFF);
        // sec 9: (89, 274), shape 5, flip 2
        DrawTexturedQuad(89.0f, 274.0f, 231.0f, 225.0f, (THRASHTEXTURE*)dov1, 0.0f, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
        // sec 12: (320, 49), shape 5, flip 1
        DrawTexturedQuad(320.0f, 49.0f, 231.0f, 225.0f, (THRASHTEXTURE*)dov1, 1.0f, 0.0f, 0.0f, 1.0f, 0xFFFFFFFF);
        // sec 13: (89, 49), shape 5, flip 0
        DrawTexturedQuad(89.0f, 49.0f, 231.0f, 225.0f, (THRASHTEXTURE*)dov1, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);

        // sec 7: (551, 274), shape 6, flip 3
        DrawTexturedQuad(551.0f, 274.0f, 36.0f, 113.0f, (THRASHTEXTURE*)dov2, 1.0f, 1.0f, 0.0f, 0.0f, 0xFFFFFFFF);
        // sec 10: (53, 274), shape 6, flip 2
        DrawTexturedQuad(53.0f, 274.0f, 36.0f, 113.0f, (THRASHTEXTURE*)dov2, 0.0f, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
        // sec 11: (551, 161), shape 6, flip 1
        DrawTexturedQuad(551.0f, 161.0f, 36.0f, 113.0f, (THRASHTEXTURE*)dov2, 1.0f, 0.0f, 0.0f, 1.0f, 0xFFFFFFFF);
        // sec 14: (53, 161), shape 6, flip 0
        DrawTexturedQuad(53.0f, 161.0f, 36.0f, 113.0f, (THRASHTEXTURE*)dov2, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
    }

    // 1. Circular crosshair reticle from movieline.fsh (4 quadrants at 112, 98)
    int lw = 0, lh = 0;
    void *lineTex = LoadTextureFSH("movieline.fsh", 0, &lw, &lh);
    if (lineTex) {
        // Top-left: (112, 98), flip=0
        DrawTexturedQuad(112.0f, 98.0f, 208.0f, 176.0f, (THRASHTEXTURE*)lineTex, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
        // Top-right: (320, 98), flip=1
        DrawTexturedQuad(320.0f, 98.0f, 208.0f, 176.0f, (THRASHTEXTURE*)lineTex, 1.0f, 0.0f, 0.0f, 1.0f, 0xFFFFFFFF);
        // Bottom-left: (112, 274), flip=2
        DrawTexturedQuad(112.0f, 274.0f, 208.0f, 176.0f, (THRASHTEXTURE*)lineTex, 0.0f, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
        // Bottom-right: (320, 274), flip=3
        DrawTexturedQuad(320.0f, 274.0f, 208.0f, 176.0f, (THRASHTEXTURE*)lineTex, 1.0f, 1.0f, 0.0f, 0.0f, 0xFFFFFFFF);
    }

    // 2. Thin glint crosshairs matching Porsche_original.exe
    DrawSolidRect(116.0f, 182.0f, 408.0f, 1.0f, 0x804A4E4A);
    DrawSolidRect(116.0f, 249.0f, 408.0f, 1.0f, 0x804A4E4A);
    DrawSolidRect(180.0f, 399.0f, 280.0f, 1.0f, 0x804A4E4A);

    DrawSolidRect(391.0f, 114.0f, 1.0f, 320.0f, 0x804A4E4A);
    DrawSolidRect(398.0f, 114.0f, 1.0f, 320.0f, 0x804A4E4A);
    DrawSolidRect(481.0f, 178.0f, 1.0f, 192.0f, 0x804A4E4A);

    // 3. Curved "NEED FOR SPEED" arc text at top of circle
    FFNFont *nfsFont = LoadFont("Univers8b.ffn");
    if (!nfsFont) nfsFont = LoadFont("Univers7b.ffn");
    if (nfsFont) {
        const char *arcText = "NEED FOR SPEED";
        int len = (int)strlen(arcText);
        for (int c = 0; c < len; ++c) {
            char chStr[2] = { arcText[c], '\0' };
            if (chStr[0] == ' ') continue;
            float t = ((float)c - 6.5f) / 6.5f; // -1..1
            float ang = t * 0.28f;
            float cx = 320.0f + sinf(ang) * 195.0f;
            float cy = 274.0f - cosf(ang) * 168.0f;
            DrawString(nfsFont, (int)cx, (int)cy, chStr, 0xFF656965, 1);
        }
    }

    // 4. Beveled outer rim accents from MovieOval.fsh (shapes 7 and 8)
    int ow = 0, oh = 0;
    void *mov1 = LoadTextureFSH("MovieOval.fsh", 7, &ow, &oh);
    void *mov2 = LoadTextureFSH("MovieOval.fsh", 8, &ow, &oh);
    if (mov1 && mov2) {
        // sec 1: pos=448,274, shape=7, flip=3
        DrawTexturedQuad(448.0f, 274.0f, 80.0f, 140.0f, (THRASHTEXTURE*)mov1, 1.0f, 1.0f, 0.0f, 0.0f, 0xFFFFFFFF);
        // sec 2: pos=320,410, shape=8, flip=3
        DrawTexturedQuad(320.0f, 410.0f, 128.0f, 40.0f, (THRASHTEXTURE*)mov2, 1.0f, 1.0f, 0.0f, 0.0f, 0xFFFFFFFF);
        // sec 3: pos=192,410, shape=8, flip=2
        DrawTexturedQuad(192.0f, 410.0f, 128.0f, 40.0f, (THRASHTEXTURE*)mov2, 0.0f, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
        // sec 4: pos=112,274, shape=7, flip=2
        DrawTexturedQuad(112.0f, 274.0f, 80.0f, 140.0f, (THRASHTEXTURE*)mov1, 0.0f, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
        // sec 5: pos=448,134, shape=7, flip=1
        DrawTexturedQuad(448.0f, 134.0f, 80.0f, 140.0f, (THRASHTEXTURE*)mov1, 1.0f, 0.0f, 0.0f, 1.0f, 0xFFFFFFFF);
        // sec 6: pos=320,98,  shape=8, flip=1
        DrawTexturedQuad(320.0f, 98.0f, 128.0f, 40.0f, (THRASHTEXTURE*)mov2, 1.0f, 0.0f, 0.0f, 1.0f, 0xFFFFFFFF);
        // sec 7: pos=192,98,  shape=8, flip=0
        DrawTexturedQuad(192.0f, 98.0f, 128.0f, 40.0f, (THRASHTEXTURE*)mov2, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
        // sec 8: pos=112,134, shape=7, flip=0
        DrawTexturedQuad(112.0f, 134.0f, 80.0f, 140.0f, (THRASHTEXTURE*)mov1, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
    }
}

void MenuManager::RenderButtonPlate(float x, float y, float w, float h, bool hover, bool active)
{
    if (w <= 0 || h <= 0) return;

    // 1px black outline
    DrawOutlineRect(x, y, w, h, 0xFF000000);

    float innerX = x + 1.0f;
    float innerY = y + 1.0f;
    float innerW = w - 2.0f;
    float innerH = h - 2.0f;
    float halfH = floorf(innerH * 0.5f);

    if (!active) {
        // Disabled state: authentic tan/beige gradient with diagonal hatch stripes
        DrawGouraudQuad(innerX, innerY, innerW, halfH,
                        0xFFB99176, 0xFFB99176, 0xFFA07457, 0xFFA07457);
        DrawGouraudQuad(innerX, innerY + halfH, innerW, innerH - halfH,
                        0xFFA07457, 0xFFA07457, 0xFF735844, 0xFF735844);
        DrawHatchRect(innerX, innerY, innerW, innerH, 0x40FFFFFF);
        return;
    }

    if (hover) {
        // Hover state: gold/amber gradient matching authentic hovercolor 0xFFFFBB00
        DrawGouraudQuad(innerX, innerY, innerW, halfH,
                        0xFFFFDD33, 0xFFFFDD33, 0xFFFFBB00, 0xFFFFBB00);
        DrawGouraudQuad(innerX, innerY + halfH, innerW, innerH - halfH,
                        0xFFEE9900, 0xFFEE9900, 0xFFCC6600, 0xFFCC6600);
        DrawSolidRect(innerX, innerY, innerW, 1.0f, 0xFFFFEE88);
    } else {
        // Normal state: glossy red gradient matching authentic 0xFFDE7173 down to 0xFF520000
        DrawGouraudQuad(innerX, innerY, innerW, halfH,
                        0xFFDE7173, 0xFFDE7173, 0xFFBD0000, 0xFFBD0000);
        DrawGouraudQuad(innerX, innerY + halfH, innerW, innerH - halfH,
                        0xFFAD0000, 0xFFAD0000, 0xFF520000, 0xFF520000);
        DrawSolidRect(innerX, innerY, innerW, 1.0f, 0xFFEAA0A2);
    }
}

void MenuManager::RenderSelectNameUI()
{
    // 1. Horizontal center background glow strips (sections 27 & 28)
    DrawGouraudQuad(136.0f, 199.0f, 184.0f, 127.0f, 0x00FFFFFF, 0x66FFFFFF, 0x00FFFFFF, 0x66FFFFFF);
    DrawGouraudQuad(320.0f, 199.0f, 183.0f, 127.0f, 0x66FFFFFF, 0x00FFFFFF, 0x66FFFFFF, 0x00FFFFFF);

    // 2. Central metallic box background (section 26: 199, 212, 244, 114)
    DrawGouraudQuad(199.0f, 212.0f, 244.0f, 114.0f, 0x803C687D, 0x803C687D, 0x80B5CCE6, 0x80B5CCE6);

    // 3. 3D Bevels around central box (sections 22..25)
    // Top shadow (section 25)
    DrawGouraudQuad(199.0f, 212.0f, 244.0f, 6.0f, 0x80000000, 0x80000000, 0x0C000000, 0x0C000000);
    // Bottom highlight (section 24)
    DrawGouraudQuad(199.0f, 320.0f, 244.0f, 6.0f, 0x19FFFFFF, 0x19FFFFFF, 0x66FFFFFF, 0xB2FFFFFF);
    // Left shadow (section 23)
    DrawGouraudQuad(199.0f, 212.0f, 6.0f, 114.0f, 0x80000000, 0x0C000000, 0x80000000, 0x0C000000);
    // Right highlight (section 22)
    DrawGouraudQuad(437.0f, 212.0f, 6.0f, 114.0f, 0x19FFFFFF, 0x66FFFFFF, 0x19FFFFFF, 0xB2FFFFFF);

    // 4. Glint lines and title background
    DrawSolidRect(134.0f, 199.0f, 372.0f, 1.0f, 0xFF000000);
    DrawGouraudQuad(136.0f, 200.0f, 184.0f, 11.0f, 0x00FFFFFF, 0x99FFFFFF, 0x00FFFFFF, 0x99FFFFFF);
    DrawGouraudQuad(320.0f, 200.0f, 183.0f, 11.0f, 0x99FFFFFF, 0x00FFFFFF, 0x99FFFFFF, 0x00FFFFFF);
    DrawSolidRect(128.0f, 211.0f, 384.0f, 1.0f, 0xFF000000);
    DrawSolidRect(123.0f, 326.0f, 394.0f, 1.0f, 0xFF000000);

    // Crosshair lines
    DrawSolidRect(198.0f, 212.0f, 1.0f, 115.0f, 0x80626262);
    DrawSolidRect(443.0f, 212.0f, 1.0f, 115.0f, 0x80626262);
    DrawSolidRect(377.0f, 107.0f, 1.0f, 92.0f, 0x80000000);
    DrawSolidRect(320.0f, 410.0f, 1.0f, 40.0f, 0x80000000);

    // 5. Title: "SELECT USER:" in authentic black bold text at (320, 201)
    DrawString(LoadFont("Univers7b.ffn"), 320, 201, GetLocalizedString(15308, "SELECT USER:"), 0xFF000000, 1);

    // 6. Driver avatar portrait at (216, 236)
    int curAvatar = 0;
    if (m_selectedProfile >= 0 && m_selectedProfile < (int)m_profiles.size()) {
        curAvatar = m_profiles[m_selectedProfile].avatarIndex;
    }
    int aw = 0, ah = 0;
    void *avatarTex = LoadTextureFSH("ALLdrivr.fsh", curAvatar, &aw, &ah);
    if (avatarTex) {
        DrawTexturedQuad(216.0f, 236.0f, 56.0f, 66.0f, (THRASHTEXTURE*)avatarTex, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
    }
    // Sunken frame around avatar
    DrawGouraudQuad(218.0f, 235.0f, 56.0f, 3.0f, 0xCC000000, 0xCC000000, 0x19000000, 0x19000000);
    DrawGouraudQuad(215.0f, 238.0f, 3.0f, 66.0f, 0xCC000000, 0x19000000, 0xCC000000, 0x19000000);
    DrawGouraudQuad(271.0f, 238.0f, 3.0f, 66.0f, 0x19000000, 0x19000000, 0xCC000000, 0xCC000000);
    DrawGouraudQuad(218.0f, 301.0f, 56.0f, 3.0f, 0x19000000, 0xCC000000, 0x19000000, 0x19000000);
    DrawOutlineRect(215.0f, 235.0f, 58.0f, 68.0f, 0x4CFFFFFF);

    // 7. User list box at (283, 218, 152, 102)
    DrawOutlineRect(283.0f, 218.0f, 152.0f, 102.0f, 0xFF000000);

    FFNFont *listFont = LoadFont("Univers8b.ffn");
    int listY = 220;
    int itemH = 16;
    for (size_t i = 0; i < m_profiles.size() && i < 5; ++i) {
        int iy = listY + (int)i * itemH;
        bool isSel = ((int)i == m_selectedProfile);

        if (isSel) {
            // Authentic solid bright red bar for selected user
            DrawSolidRect(284.0f, (float)iy, 150.0f, 15.0f, 0xFFBC0000);
            DrawString(listFont, 288, iy + 2, m_profiles[i].name.c_str(), 0xFFFFFFFF, 0);
        } else {
            DrawString(listFont, 288, iy + 2, m_profiles[i].name.c_str(), 0xFF000000, 0);
        }
    }

    // 8. Three authentic glossy red buttons with lowercase centered black text
    // CREATE PLAYER button at (245, 344, 152, 18)
    bool hoverCreate = (m_mouseX >= 245 && m_mouseX <= 245 + 152 && m_mouseY >= 344 && m_mouseY <= 344 + 18);
    RenderButtonPlate(245.0f, 344.0f, 152.0f, 18.0f, hoverCreate, true);
    DrawString(listFont, 245 + 76, 344 + 3, GetLocalizedString(15303, "create player"), 0xFF000000, 1);

    // REMOVE button at (245, 368, 152, 18)
    bool activeRemove = (m_profiles.size() > 1);
    bool hoverRemove = activeRemove && (m_mouseX >= 245 && m_mouseX <= 245 + 152 && m_mouseY >= 368 && m_mouseY <= 368 + 18);
    RenderButtonPlate(245.0f, 368.0f, 152.0f, 18.0f, hoverRemove, activeRemove);
    DrawString(listFont, 245 + 76, 368 + 3, GetLocalizedString(15300, "remove"), activeRemove ? 0xFF000000 : 0x80333333, 1);

    // CONTINUE button at (245, 392, 152, 18)
    bool hoverContinue = (m_mouseX >= 245 && m_mouseX <= 245 + 152 && m_mouseY >= 392 && m_mouseY <= 392 + 18);
    RenderButtonPlate(245.0f, 392.0f, 152.0f, 18.0f, hoverContinue, true);
    DrawString(listFont, 245 + 76, 392 + 3, GetLocalizedString(15306, "continue"), 0xFF000000, 1);

    // 9. Remove Profile Confirmation Dialog
    if (m_showRemoveConfirm) {
        DrawGouraudQuad(158.0f, 204.0f, 324.0f, 88.0f, 0xFF9EB5C7, 0xFF9EB5C7, 0xFFEAC864, 0xFFEAC864);
        DrawOutlineRect(158.0f, 204.0f, 324.0f, 88.0f, 0xFF000000);
        DrawSolidRect(159.0f, 205.0f, 322.0f, 1.0f, 0xFFFFFFFF);
        DrawSolidRect(159.0f, 205.0f, 1.0f, 86.0f, 0xFFFFFFFF);
        DrawSolidRect(159.0f, 290.0f, 322.0f, 1.0f, 0xFF444444);
        DrawSolidRect(480.0f, 205.0f, 1.0f, 86.0f, 0xFF444444);

        DrawString(listFont, 320, 218, "Are you sure?", 0xFF000000, 1);

        bool hoverOk = (m_hoverRemoveConfirmButton == 0);
        RenderButtonPlate(280.0f, 242.0f, 80.0f, 18.0f, hoverOk, true);
        DrawString(listFont, 320, 245, "ok", hoverOk ? 0xFF000000 : 0xFFFFFFFF, 1);

        bool hoverCancel = (m_hoverRemoveConfirmButton == 1);
        RenderButtonPlate(280.0f, 266.0f, 80.0f, 18.0f, hoverCancel, true);
        DrawString(listFont, 320, 269, "cancel", hoverCancel ? 0xFF000000 : 0xFFFFFFFF, 1);
    }
}

void MenuManager::RenderCreatePlayerUI()
{
    // 1. Horizontal background glows (sections 51 & 52)
    DrawGouraudQuad(143.0f, 186.0f, 177.0f, 169.0f, 0x00FFFFFF, 0x66FFFFFF, 0x00FFFFFF, 0x66FFFFFF);
    DrawGouraudQuad(320.0f, 186.0f, 176.0f, 169.0f, 0x66FFFFFF, 0x00FFFFFF, 0x66FFFFFF, 0x00FFFFFF);

    // 2. Central metallic box background (section 50: 177, 199, 286, 156)
    DrawGouraudQuad(177.0f, 199.0f, 286.0f, 156.0f, 0x803C687D, 0x803C687D, 0x80B5CCE6, 0x80B5CCE6);

    // 3. Glint lines and borders
    DrawSolidRect(135.0f, 198.0f, 370.0f, 1.0f, 0xFF000000);
    DrawSolidRect(137.0f, 355.0f, 366.0f, 1.0f, 0xFF000000);
    DrawSolidRect(176.0f, 198.0f, 288.0f, 1.0f, 0x80626262);
    DrawSolidRect(176.0f, 355.0f, 288.0f, 1.0f, 0x80626262);
    DrawSolidRect(189.0f, 256.0f, 263.0f, 1.0f, 0x80626262);

    DrawGouraudQuad(160.0f, 187.0f, 160.0f, 11.0f, 0x00FFFFFF, 0x99FFFFFF, 0x00FFFFFF, 0x99FFFFFF);
    DrawGouraudQuad(320.0f, 187.0f, 160.0f, 11.0f, 0x99FFFFFF, 0x00FFFFFF, 0x99FFFFFF, 0x00FFFFFF);
    DrawSolidRect(142.0f, 186.0f, 356.0f, 1.0f, 0xFF000000);

    // Crosshair lines
    DrawSolidRect(320.0f, 410.0f, 1.0f, 40.0f, 0x80000000);
    DrawSolidRect(377.0f, 107.0f, 1.0f, 56.0f, 0x80000000);

    // 4. Title: "SELECT YOUR DRIVER:" at (320, 188) in black bold text
    DrawString(LoadFont("Univers7b.ffn"), 320, 188, GetLocalizedString(21200, "SELECT YOUR DRIVER:"), 0xFF000000, 1);

    // 5. Label: "enter name:" at (267, 164), right aligned, black text
    DrawString(LoadFont("Univers8b.ffn"), 267, 164, GetLocalizedString(20000, "enter name:"), 0xFF000000, 2);

    // 6. Name input box at (277, 160, 157, 20)
    DrawSolidRect(277.0f, 160.0f, 157.0f, 20.0f, 0x99000000);
    DrawOutlineRect(277.0f, 160.0f, 157.0f, 20.0f, 0x66FFFFFF);

    std::string dispName = m_newPlayerName;
    if ((m_cursorBlinkTimer / 500) % 2 == 0) {
        dispName += "_";
    }
    DrawString(LoadFont("Univers8b.ffn"), 282, 163, dispName.c_str(), 0xFFFFFFFF, 0);

    // 7. 8 Avatar driver pictures (4x2 grid)
    int avatarXs[4] = {199, 262, 325, 388};
    int avatarYs[2] = {208, 280};

    for (int row = 0; row < 2; ++row) {
        for (int col = 0; col < 4; ++col) {
            int idx = row * 4 + col;
            int ax = avatarXs[col];
            int ay = avatarYs[row];

            int w = 0, h = 0;
            void *aTex = LoadTextureFSH("ALLdrivr.fsh", idx, &w, &h);
            if (aTex) {
                DrawTexturedQuad((float)ax, (float)ay, 56.0f, 66.0f, (THRASHTEXTURE*)aTex, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
            }

            if (idx == m_newPlayerAvatar) {
                // Double gold outline for selected avatar
                DrawOutlineRect((float)(ax - 1), (float)(ay - 1), 58.0f, 68.0f, 0xFFFFBB00);
                DrawOutlineRect((float)(ax - 2), (float)(ay - 2), 60.0f, 70.0f, 0xFFFFBB00);
            } else {
                DrawOutlineRect((float)(ax - 1), (float)(ay - 1), 58.0f, 68.0f, 0x4CFFFFFF);
            }
        }
    }

    // 8. Buttons: "cancel" and "done" with glossy red plates and lowercase centered black text
    // CANCEL button at (245, 368, 152, 18)
    bool hoverCancel = (m_mouseX >= 245 && m_mouseX <= 245 + 152 && m_mouseY >= 368 && m_mouseY <= 368 + 18);
    RenderButtonPlate(245.0f, 368.0f, 152.0f, 18.0f, hoverCancel, true);
    DrawString(LoadFont("Univers8b.ffn"), 245 + 76, 368 + 3, GetLocalizedString(20001, "cancel"), 0xFF000000, 1);

    // DONE button at (245, 392, 152, 18)
    bool hoverDone = (m_mouseX >= 245 && m_mouseX <= 245 + 152 && m_mouseY >= 392 && m_mouseY <= 392 + 18);
    RenderButtonPlate(245.0f, 392.0f, 152.0f, 18.0f, hoverDone, true);
    DrawString(LoadFont("Univers8b.ffn"), 245 + 76, 392 + 3, GetLocalizedString(20002, "done"), 0xFF000000, 1);
}

void MenuManager::RenderSinglePlayerUI()
{
    // 1. Two vertical glint lines from singleplayer.lay
    // Top glint line: pos=314,100 size=1,106 color=0xff000000
    DrawSolidRect(314.0f, 100.0f, 1.0f, 106.0f, 0xFF000000);
    // Bottom glint line: pos=320,369 size=1,80 color=0xff000000
    DrawSolidRect(320.0f, 369.0f, 1.0f, 80.0f, 0xFF000000);

    // 2. Title label: "s i n g l e   p l a y e r" at pos 154, 175 with Univers17b.ffn
    FFNFont *font17 = LoadFont("Univers17b.ffn");
    DrawString(font17, 154, 175, GetLocalizedString(15706, "s i n g l e   p l a y e r"), 0x4CFFFFFF, 0);

    FFNFont *btnFont = LoadFont("Univers8b.ffn");

    // 3. Difficulty ComboBoxSlider: pos=243,206 width=152 height=18
    bool hoverDiff = (m_hoverSingleplayerButton == 0);
    RenderButtonPlate(243.0f, 206.0f, 152.0f, 18.0f, hoverDiff, true);

    // 1px black divider line at x=303
    DrawSolidRect(303.0f, 207.0f, 1.0f, 16.0f, 0xFF000000);

    // Left section: "difficulty"
    DrawString(btnFont, 246, 210, GetLocalizedString(15707, "difficulty"), hoverDiff ? 0xFF000000 : 0xFFFFFFFF, 0);

    // Right section: current difficulty text + downward arrow
    const char *diffNames[3] = { "beginner", "advanced", "expert" };
    int diffId = 450 + (m_difficulty % 3);
    const char *diffStr = GetLocalizedString(diffId, diffNames[m_difficulty % 3]);
    DrawString(btnFont, 377, 210, diffStr, 0xFF000000, 2);

    // Downward arrow triangle in black at x=382..389, y=213..218
    DrawSolidRect(382.0f, 213.0f, 8.0f, 1.0f, 0xFF000000);
    DrawSolidRect(383.0f, 214.0f, 6.0f, 2.0f, 0xFF000000);
    DrawSolidRect(384.0f, 216.0f, 4.0f, 1.0f, 0xFF000000);
    DrawSolidRect(385.0f, 217.0f, 2.0f, 2.0f, 0xFF000000);

    // 4. Quick Race button: pos=243,254 width=152 height=18
    bool hoverQuick = (m_hoverSingleplayerButton == 1);
    RenderButtonPlate(243.0f, 254.0f, 152.0f, 18.0f, hoverQuick, true);
    DrawString(btnFont, 319, 258, GetLocalizedString(15704, "quick race..."), hoverQuick ? 0xFF000000 : 0xFFFFFFFF, 1);

    // 5. Quick Knockout button: pos=243,278 width=152 height=18 (disabled)
    RenderButtonPlate(243.0f, 278.0f, 152.0f, 18.0f, false, false);
    DrawString(btnFont, 319, 282, GetLocalizedString(15705, "quick knockout..."), 0x803B1E14, 1);

    // 6. Knockout button: pos=243,302 width=152 height=18 (disabled)
    RenderButtonPlate(243.0f, 302.0f, 152.0f, 18.0f, false, false);
    DrawString(btnFont, 319, 306, GetLocalizedString(15700, "knockout..."), 0x803B1E14, 1);

    // 7. Cancel button: pos=243,351 width=152 height=18
    bool hoverCancel = (m_hoverSingleplayerButton == 2);
    RenderButtonPlate(243.0f, 351.0f, 152.0f, 18.0f, hoverCancel, true);
    DrawString(btnFont, 319, 355, GetLocalizedString(15701, "cancel"), hoverCancel ? 0xFF000000 : 0xFFFFFFFF, 1);

    // 8. Difficulty Dropdown Menu
    if (m_difficultyDropdownOpen) {
        DrawSolidRect(243.0f, 224.0f, 152.0f, 54.0f, 0xFFF0AC0E);
        DrawOutlineRect(243.0f, 224.0f, 152.0f, 54.0f, 0xFF000000);

        for (int i = 0; i < 3; ++i) {
            float ry = 224.0f + (float)i * 18.0f;
            bool isHover = (m_hoverDifficultyOption == i);
            if (isHover) {
                DrawSolidRect(244.0f, ry, 150.0f, 18.0f, 0xFFBC0000);
                DrawString(btnFont, 246, (int)ry + 3, diffNames[i], 0xFFFFFFFF, 0);
            } else {
                DrawString(btnFont, 246, (int)ry + 3, diffNames[i], 0xFF000000, 0);
            }
        }

        if (m_hoverDifficultyOption >= 0 && m_hoverDifficultyOption < 3) {
            const char *tipText = GetLocalizedString(1258, "Select the opponent difficulty level");
            DrawTooltip(352, 225, tipText);
        }
    }
}

void MenuManager::RenderQuickRaceUI()
{
    // 1. Title "quick race" at (6, 4) in Univers17b.ffn
    DrawString(LoadFont("Univers17b.ffn"), 6, 4, GetLocalizedString(15006, "quick race"), 0xFFFFFFFF, 0);

    FFNFont *f8b = LoadFont("Univers8b.ffn");

    // 2. Left side controls:
    // a) "car" ComboBox at (152, 47, 162, 18)
    // Left label: (152, 47, 60, 18)
    RenderButtonPlate(152.0f, 47.0f, 60.0f, 18.0f, false, true);
    DrawString(f8b, 158, 49, GetLocalizedString(15007, "car"), 0xFFFFFFFF, 0);

    // Right value box: (212, 47, 102, 18)
    bool hoverCar = (m_hoverQuickRaceControl == 0);
    RenderButtonPlate(212.0f, 47.0f, 102.0f, 18.0f, hoverCar, true);
    const char *carName = s_quickRaceCarNames[m_quickRaceCarIndex % 7];
    uint32_t colCarText = hoverCar ? 0xFF000000 : 0xFFFFFFFF;
    DrawString(f8b, 218, 49, carName, colCarText, 0);
    DrawDownArrow(302.0f, 54.0f, colCarText);

    // Stem line right of car (section 7: stemrightheight=35, pos=152..314) -> x=313, y=65..100
    DrawSolidRect(313.0f, 65.0f, 1.0f, 35.0f, 0xFF000000);

    // b) "color" ColorBox at (101, 71, 162, 18)
    // Left label: (101, 71, 60, 18)
    RenderButtonPlate(101.0f, 71.0f, 60.0f, 18.0f, false, true);
    DrawString(f8b, 107, 73, GetLocalizedString(15008, "color"), 0xFFFFFFFF, 0);

    // Right swatch box: (161, 71, 102, 18)
    bool hoverColor = (m_hoverQuickRaceControl == 1);
    RenderButtonPlate(161.0f, 71.0f, 102.0f, 18.0f, hoverColor, true);
    static const uint32_t s_colors[10] = {
        0xFFFF0000, // 0: Guards Red
        0xFFFFFFFF, // 1: Grand Prix White
        0xFFF8FFC5, // 2: Light Ivory / Cream
        0xFF770A00, // 3: Arena Red Metallic
        0xFFFF2222, // 4: Bright Red / Carmine
        0xFF151515, // 5: Black
        0xFFFFDE00, // 6: Speed Yellow
        0xFF0B4F26, // 7: Irish Green
        0xFF009FFF, // 8: Zenith Blue Metallic
        0xFF001F5C  // 9: Midnight Blue Metallic
    };
    uint32_t activeColor = s_colors[m_quickRaceColorIndex % 10];
    DrawSolidRect(201.0f, 75.0f, 22.0f, 10.0f, 0xFF000000);
    DrawSolidRect(202.0f, 76.0f, 20.0f, 8.0f, activeColor);
    DrawDownArrow(251.0f, 78.0f, hoverColor ? 0xFF000000 : 0xFFFFFFFF);

    // Stem line right of color (section 10: stemrightheight=17, pos=101..263) -> x=262, y=89..106
    DrawSolidRect(262.0f, 89.0f, 1.0f, 17.0f, 0xFF000000);

    // c) "settings" Button at (50, 95, 162, 18)
    bool hoverSettings = (m_hoverQuickRaceControl == 2);
    RenderButtonPlate(50.0f, 95.0f, 162.0f, 18.0f, hoverSettings, true);
    DrawString(f8b, 58, 97, GetLocalizedString(15012, "settings"), hoverSettings ? 0xFF000000 : 0xFFFFFFFF, 0);

    // Stem line right of settings (section 8: stemrightheight=13, pos=50..212) -> x=211, y=113..126
    DrawSolidRect(211.0f, 113.0f, 1.0f, 13.0f, 0xFF000000);

    // d) "car compare..." Button at (9, 119, 152, 18) (disabled)
    RenderButtonPlate(9.0f, 119.0f, 152.0f, 18.0f, false, false);
    DrawString(f8b, 17, 121, GetLocalizedString(15002, "car compare..."), 0xFF684E42, 0);

    // Stem line right of car compare (section 9: stemrightheight=26, pos=9..161) -> x=160, y=137..163
    DrawSolidRect(160.0f, 137.0f, 1.0f, 26.0f, 0xFF000000);

    // 3. Right side controls:
    // e) "location" ComboBox at (326, 47, 162, 18)
    // Stem line left of location (section 3: stemleftheight=35, pos=326) -> x=326, y=65..100
    DrawSolidRect(326.0f, 65.0f, 1.0f, 35.0f, 0xFF000000);

    bool hoverLoc = (m_hoverQuickRaceControl == 3);
    RenderButtonPlate(326.0f, 47.0f, 60.0f, 18.0f, false, true);
    DrawString(f8b, 332, 49, GetLocalizedString(15003, "location"), 0xFFFFFFFF, 0);

    RenderButtonPlate(386.0f, 47.0f, 102.0f, 18.0f, hoverLoc, true);
    static const char *s_tracks[7] = { "Normandie", "Corsica", "Pyrenees", "Autobahn", "Cote d'Azur", "Schwarzwald", "Alps" };
    const char *trackName = s_tracks[m_quickRaceLocationIndex % 7];
    uint32_t colLocText = hoverLoc ? 0xFF000000 : 0xFFFFFFFF;
    DrawString(f8b, 392, 49, trackName, colLocText, 0);
    DrawDownArrow(476.0f, 54.0f, colLocText);

    // f) "location setup..." Button at (377, 71, 162, 18) -> active Forward / Reverse selector
    // Stem line left of location setup (section 4: stemleftheight=17, pos=377) -> x=377, y=89..106
    DrawSolidRect(377.0f, 89.0f, 1.0f, 17.0f, 0xFF000000);
    bool hoverLocSetup = (m_hoverQuickRaceControl == 5);
    RenderButtonPlate(377.0f, 71.0f, 162.0f, 18.0f, hoverLocSetup, true);
    char locSetupBuf[32];
    snprintf(locSetupBuf, sizeof(locSetupBuf), "dir: %s", m_raceReverse ? "reverse" : "forward");
    DrawString(f8b, 385, 73, locSetupBuf, hoverLocSetup ? 0xFF000000 : 0xFFFFFFFF, 0);

    // g) "opponents" class ComboBox at (428, 95, 162, 18) -> mirrors car class
    // Stem line left of opponents class (section 5: stemleftheight=13, pos=428) -> x=428, y=113..126
    DrawSolidRect(428.0f, 113.0f, 1.0f, 13.0f, 0xFF000000);
    RenderButtonPlate(428.0f, 95.0f, 90.0f, 18.0f, false, false);
    DrawString(f8b, 434, 97, GetLocalizedString(15004, "opponents"), 0xFFD0B8B8, 0);
    RenderButtonPlate(518.0f, 95.0f, 72.0f, 18.0f, false, false);
    DrawString(f8b, 524, 97, "993 Class", 0xFFD0B8B8, 0);

    // h) "opponents" count ComboBox at (479, 119, 152, 18)
    // Stem line left of opponents count (section 6: stemleftheight=27, pos=479) -> x=479, y=137..164
    DrawSolidRect(479.0f, 137.0f, 1.0f, 27.0f, 0xFF000000);
    RenderButtonPlate(479.0f, 119.0f, 90.0f, 18.0f, false, true);
    DrawString(f8b, 485, 121, GetLocalizedString(15005, "opponents"), 0xFFFFFFFF, 0);

    bool hoverOpp = (m_hoverQuickRaceControl == 4);
    RenderButtonPlate(569.0f, 119.0f, 62.0f, 18.0f, hoverOpp, true);
    char oppBuf[16];
    snprintf(oppBuf, sizeof(oppBuf), "%d", m_quickRaceOpponentsCount);
    uint32_t colOppText = hoverOpp ? 0xFF000000 : 0xFFFFFFFF;
    DrawString(f8b, 578, 121, oppBuf, colOppText, 0);
    DrawDownArrow(618.0f, 126.0f, colOppText);

    // 4. Circular framing arcs from showcurve.fsh (shapes 0 and 1: curv, 191x105)
    int scw = 0, sch = 0;
    void *sc0 = LoadTextureFSH("showcurve.fsh", 0, &scw, &sch);
    void *sc1 = LoadTextureFSH("showcurve.fsh", 1, &scw, &sch);
    if (sc0 && sc1) {
        DrawTexturedQuad(129.0f, 99.0f, 191.0f, 105.0f, (THRASHTEXTURE*)sc0, 0.0f, 0.0f, 1.0f, 1.0f, 0x90FFFFFF);
        DrawTexturedQuad(320.0f, 99.0f, 191.0f, 105.0f, (THRASHTEXTURE*)sc1, 0.0f, 0.0f, 1.0f, 1.0f, 0x90FFFFFF);
        DrawTexturedQuad(129.0f, 275.0f, 191.0f, 105.0f, (THRASHTEXTURE*)sc0, 0.0f, 1.0f, 1.0f, 0.0f, 0x90FFFFFF);
        DrawTexturedQuad(320.0f, 275.0f, 191.0f, 105.0f, (THRASHTEXTURE*)sc1, 0.0f, 1.0f, 1.0f, 0.0f, 0x90FFFFFF);
    }

    // 5. Bottom-Right Gouraud Metallic Plate and Carrera Logo:
    // Section 2: GLINTYLINE pos=320, 413, size=320, 1
    DrawSolidRect(320.0f, 413.0f, 320.0f, 1.0f, 0xFF000000);

    // Section 14: GOURAUDBOX pos=321, 414, size=319, 42
    DrawGouraudQuad(321.0f, 414.0f, 319.0f, 42.0f, 0x80FFFFFF, 0x0CFFFFFF, 0x4CFFFFFF, 0x00FFFFFF);

    // Authentic Carrera cursive emblem
    int lw = 0, lh = 0;
    void *carrTex = LoadTextureFSH("911logos.fsh", 12, &lw, &lh);
    if (carrTex && lw > 0 && lh > 0) {
        DrawTexturedQuad(336.0f, 425.0f, (float)lw, (float)lh, (THRASHTEXTURE*)carrTex, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
    } else {
        int lw1 = 0, lh1 = 0;
        void *logoTex1 = LoadTextureFSH("Finallogos2.fsh", 14, &lw1, &lh1);
        int lw2 = 0, lh2 = 0;
        void *logoTex2 = LoadTextureFSH("Finallogos2.fsh", 15, &lw2, &lh2);
        if (logoTex1 && logoTex2 && lw1 > 0 && lh1 > 0 && lw2 > 0 && lh2 > 0) {
            DrawTexturedQuad(336.0f, 424.0f, (float)lw1, (float)lh1, (THRASHTEXTURE*)logoTex1, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
            DrawTexturedQuad(336.0f + (float)lw1, 424.0f, (float)lw2, (float)lh2, (THRASHTEXTURE*)logoTex2, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
        }
    }

    // 6. Color Dropdown Palette (matches QuickRace.lay & reference video)
    if (m_colorDropdownOpen) {
        static const uint32_t s_colors[10] = {
            0xFFFF0000, 0xFFFFFFFF, 0xFFF8FFC5, 0xFF770A00, 0xFFFF2222,
            0xFF151515, 0xFFFFDE00, 0xFF0B4F26, 0xFF009FFF, 0xFF001F5C
        };

        // Dropdown Header: pos=(101, 71), width=162, height=18
        DrawSolidRect(101.0f, 71.0f, 162.0f, 18.0f, 0xFFF0AC0E);
        DrawOutlineRect(101.0f, 71.0f, 162.0f, 18.0f, 0xFF000000);
        DrawString(f8b, 107, 73, GetLocalizedString(15008, "color"), 0xFF000000, 0);
        DrawSolidRect(201.0f, 75.0f, 22.0f, 10.0f, 0xFF000000);
        DrawSolidRect(202.0f, 76.0f, 20.0f, 8.0f, s_colors[m_quickRaceColorIndex % 10]);
        // Up arrow in header
        DrawSolidRect(251.0f, 81.0f, 8.0f, 1.0f, 0xFF000000);
        DrawSolidRect(252.0f, 80.0f, 6.0f, 1.0f, 0xFF000000);
        DrawSolidRect(253.0f, 79.0f, 4.0f, 1.0f, 0xFF000000);
        DrawSolidRect(254.0f, 78.0f, 2.0f, 1.0f, 0xFF000000);

        // Dropdown Body: (101, 89, 162, 166)
        DrawSolidRect(101.0f, 89.0f, 162.0f, 166.0f, 0xFFF0AC0E);
        DrawOutlineRect(101.0f, 89.0f, 162.0f, 166.0f, 0xFF000000);

        // Scrollbar on right: (247, 89, 16, 166)
        DrawSolidRect(247.0f, 89.0f, 16.0f, 166.0f, 0xFFB4C8D8);
        DrawOutlineRect(247.0f, 89.0f, 16.0f, 166.0f, 0xFF000000);
        // Up button
        DrawSolidRect(247.0f, 89.0f, 16.0f, 16.0f, 0xFFF0AC0E);
        DrawOutlineRect(247.0f, 89.0f, 16.0f, 16.0f, 0xFF000000);
        DrawSolidRect(251.0f, 99.0f, 8.0f, 1.0f, 0xFF000000);
        DrawSolidRect(252.0f, 98.0f, 6.0f, 1.0f, 0xFF000000);
        DrawSolidRect(253.0f, 97.0f, 4.0f, 1.0f, 0xFF000000);
        DrawSolidRect(254.0f, 96.0f, 2.0f, 1.0f, 0xFF000000);
        // Down button
        DrawSolidRect(247.0f, 239.0f, 16.0f, 16.0f, 0xFFF0AC0E);
        DrawOutlineRect(247.0f, 239.0f, 16.0f, 16.0f, 0xFF000000);
        DrawSolidRect(251.0f, 244.0f, 8.0f, 1.0f, 0xFF000000);
        DrawSolidRect(252.0f, 245.0f, 6.0f, 1.0f, 0xFF000000);
        DrawSolidRect(253.0f, 246.0f, 4.0f, 1.0f, 0xFF000000);
        DrawSolidRect(254.0f, 247.0f, 2.0f, 1.0f, 0xFF000000);
        // Slider thumb
        DrawSolidRect(248.0f, 107.0f, 14.0f, 32.0f, 0xFFD8E4EC);
        DrawOutlineRect(248.0f, 107.0f, 14.0f, 32.0f, 0xFF555555);

        // 10 Swatch rows
        for (int i = 0; i < 10; ++i) {
            float ry = 90.0f + (float)i * 16.5f;
            if (m_hoverColorOption == i) {
                DrawSolidRect(102.0f, ry - 1.0f, 144.0f, 16.0f, 0xFFBC0000);
            }
            DrawSolidRect(106.0f, ry + 2.0f, 22.0f, 10.0f, 0xFF000000);
            DrawSolidRect(107.0f, ry + 3.0f, 20.0f, 8.0f, s_colors[i]);
        }

        // Tooltip: "Select the car’s color"
        if (m_hoverColorOption >= 0 && m_hoverColorOption < 10) {
            const char *tipText = GetLocalizedString(1162, "Select the car's color");
            DrawTooltip(145, 90 + (int)(m_hoverColorOption * 16.5f) - 12, tipText);
        }
    }

    // 7. Car variant dropdown (7 authentic Porsche 993 models)
    if (m_carDropdownOpen) {
        DrawSolidRect(152.0f, 65.0f, 162.0f, 126.0f, 0xFFF0AC0E);
        DrawOutlineRect(152.0f, 65.0f, 162.0f, 126.0f, 0xFF000000);
        for (int i = 0; i < 7; ++i) {
            float ry = 65.0f + (float)i * 18.0f;
            bool hov = (m_hoverCarOption == i || (i == (m_quickRaceCarIndex % 7) && m_hoverCarOption < 0));
            if (hov) DrawSolidRect(153.0f, ry + 1.0f, 160.0f, 16.0f, 0xFFBC0000);
            DrawString(f8b, 160, (int)(ry + 3), s_quickRaceCarNames[i], hov ? 0xFFFFFFFF : 0xFF000000, 0);
        }
    }

    // 8. Opponents count dropdown (0..7)
    if (m_oppDropdownOpen) {
        DrawSolidRect(569.0f, 137.0f, 62.0f, 128.0f, 0xFFF0AC0E);
        DrawOutlineRect(569.0f, 137.0f, 62.0f, 128.0f, 0xFF000000);
        for (int i = 0; i <= 7; ++i) {
            float ry = 137.0f + (float)i * 16.0f;
            bool hov = (m_hoverOppOption == i || (i == m_quickRaceOpponentsCount && m_hoverOppOption < 0));
            if (hov) DrawSolidRect(570.0f, ry + 1.0f, 60.0f, 14.0f, 0xFFBC0000);
            char ob[8];
            snprintf(ob, sizeof(ob), "%d", i);
            DrawString(f8b, 600, (int)(ry + 2), ob, hov ? 0xFFFFFFFF : 0xFF000000, 1);
        }
    }
}

// ---------------------------------------------------------------------------
// Helper: draw a filled ellipse using triangle fan
// (used by RenderOptionsUI background; popup/movie circles use texture-based versions above)
// ---------------------------------------------------------------------------
static void DrawFilledOval(float cx, float cy, float rx, float ry, uint32_t color)
{
    const int N = 64;
    THRASH_settexture(NULL);
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_DEFAULT);
    THRASH_setstate(THRASH_STATE_CULL, THRASH_CULL_NONE);
    THRASH_setstate(THRASH_STATE_DEPTHBUFFER, 0);
    for (int i = 0; i < N; ++i) {
        float a0 = (float)(i)     / N * 2.0f * 3.14159265f;
        float a1 = (float)(i + 1) / N * 2.0f * 3.14159265f;
        THRASHVERTEX v[3];
        v[0].x = cx; v[0].y = cy; v[0].z = 0.5f; v[0].w = 1.0f; v[0].color = color; v[0].specular = 0; v[0].u = 0.5f; v[0].v = 0.5f;
        v[1].x = cx + rx * cosf(a0); v[1].y = cy + ry * sinf(a0); v[1].z = 0.5f; v[1].w = 1.0f; v[1].color = color; v[1].specular = 0; v[1].u = 0.0f; v[1].v = 0.0f;
        v[2].x = cx + rx * cosf(a1); v[2].y = cy + ry * sinf(a1); v[2].z = 0.5f; v[2].w = 1.0f; v[2].color = color; v[2].specular = 0; v[2].u = 0.0f; v[2].v = 0.0f;
        THRASH_drawtri(&v[0], &v[1], &v[2]);
    }
}

static void FormatRaceTimeStr(float sec, char *buf, size_t bufSize, bool signedNeg = false)
{
    if (sec < 0.0f) sec = 0.0f;
    int totalSec = (int)sec;
    int minutes = totalSec / 60;
    int seconds = totalSec % 60;
    int centisec = (int)((sec - (float)totalSec) * 100.0f);
    if (centisec > 99) centisec = 99;
    snprintf(buf, bufSize, signedNeg ? "-%02d:%02d.%02d" : "%02d:%02d.%02d",
             minutes, seconds, centisec);
}

static const char* GetRankSuffix(int rank)
{
    if (rank == 1) return "st";
    if (rank == 2) return "nd";
    if (rank == 3) return "rd";
    return "th";
}

void MenuManager::HandleGearShift(int delta)
{
    if (m_racePaused || m_raceFinished) return;
    const PhysPartsSimData *sim = PhysParts_GetSimData();
    int maxGear = (sim && sim->numGears >= 4 && sim->numGears <= 7) ? sim->numGears : 6;
    int nextGear = m_playerCarGear + delta;
    if (nextGear < 0) nextGear = 0;
    if (nextGear > maxGear) nextGear = maxGear;
    if (nextGear != m_playerCarGear) {
        m_playerCarGear = nextGear;
        m_lastShiftTime = m_inRaceTime;
        if (m_optVolSfx > 0) {
            Audio_PlayGearShift(nextGear);
        }
    }
}

void MenuManager::ResetPlayerCarToTrack()
{
    if (m_racePaused || m_raceFinished) return;
    m_playerCarX = 0.0f;
    m_playerCarSteer = 0.0f;
    if (m_playerCarSpeed < 0.0f) m_playerCarSpeed = 0.0f;
    m_playerCarSpeed *= 0.25f;
    if (m_playerCarGear == 0) m_playerCarGear = 1;
    m_wrongWayActive = false;
    m_carResetCooldown = 1.5f;
    if (m_optVolSfx > 0) {
        Audio_PlayUISound(AUDIO_UI_CONFIRM);
    }
}

void MenuManager::CompleteRaceNow()
{
    if (m_raceFinished) return;
    m_raceFinished = true;
    m_raceFinishTimer = 0.0f;
    float effBest = (m_bestLapTime > 0.0f) ? m_bestLapTime : (m_inRaceTime / (float)std::max(1, m_raceTotalLaps));
    m_bestLapTime = effBest;
    UpdateLeaderboardRanks();
    RaceFinish_OnCrossFinishLine(0, m_inRaceTime, effBest);

    float trackLen = NormandieTrack3D_GetTotalLength();
    if (trackLen < 100.0f) trackLen = 12000.0f;
    float finishDist = trackLen * (float)std::max(1, m_raceTotalLaps);
    int oppCount = std::min(m_quickRaceOpponentsCount, 7);
    for (int i = 0; i < oppCount; ++i) {
        RaceFinishRecord *rec = RaceFinish_GetRecord(i + 1);
        if (rec && !rec->hasFinished) {
            float rem = finishDist - m_opponents[i].trackDist;
            float spd = std::max(20.0f, m_opponents[i].speedKmh / 3.6f);
            float estTotal = std::max(0.1f, m_inRaceTime + rem / spd);
            RaceFinish_OnCrossFinishLine(i + 1, estTotal, estTotal / (float)std::max(1, m_raceTotalLaps));
        }
    }
    RaceResult_SetPlayerRank(m_playerRank);
    if (m_optVolSpeech > 0) {
        if (m_playerRank == 1) {
            Audio_PlaySpeech("place-youwonrace.bnk");
        } else {
            static const char *s_placeClips[8] = {
                "place-youin1st.bnk", "place-youin2nd.bnk", "place-youin3rd.bnk", "place-youin4th.bnk",
                "place-youin5th.bnk", "place-youin6th.bnk", "place-youin7th.bnk", "place-youin8th.bnk"
            };
            int rIdx = std::max(0, std::min(7, m_playerRank - 1));
            Audio_PlaySpeech(s_placeClips[rIdx]);
        }
    }
}

void MenuManager::UpdateRaceGameplay(float dt)
{
    if (m_racePaused || dt <= 0.0f) {
        Audio_UpdateEngine(0, m_playerCarRPM, 0.0f, 0.0f, 6800.0f);
        Audio_UpdateSurface(0, 0.0f, 0.0f, 0.0f);
        return;
    }

    if (m_splitDisplayTimer > 0.0f) {
        m_splitDisplayTimer = std::max(0.0f, m_splitDisplayTimer - dt);
    }
    if (m_carResetCooldown > 0.0f) {
        m_carResetCooldown = std::max(0.0f, m_carResetCooldown - dt);
    }

    // 1. Race starting countdown progression & speech/tone cue (zzzxeng.viv)
    if (m_raceCountdownActive) {
        m_raceCountdownTimer -= dt;
        if (m_raceCountdownTimer > 3.0f) {
            m_raceCountdownDigit = 3;
        } else if (m_raceCountdownTimer > 2.0f) {
            m_raceCountdownDigit = 2;
        } else if (m_raceCountdownTimer > 1.0f) {
            m_raceCountdownDigit = 1;
        } else if (m_raceCountdownTimer > 0.0f) {
            m_raceCountdownDigit = 0; // "GO!"
        } else {
            m_raceCountdownActive = false;
            m_raceCountdownDigit = -1;
        }
        Race_Update(dt);

        if (m_raceCountdownDigit >= 0 && m_raceCountdownDigit != m_lastCountdownTone) {
            m_lastCountdownTone = m_raceCountdownDigit;
            if (m_optVolSpeech > 0) {
                if (m_raceCountdownDigit == 3) Audio_PlaySpeech("sor-a-3.bnk");
                else if (m_raceCountdownDigit == 2) Audio_PlaySpeech("sor-a-2.bnk");
                else if (m_raceCountdownDigit == 1) Audio_PlaySpeech("sor-a-1.bnk");
                else if (m_raceCountdownDigit == 0) Audio_PlaySpeech("sor-a-go.bnk");
            }
            if (m_optVolSfx > 0) {
                Audio_PlayTone(m_raceCountdownDigit > 0 ? 440.0f : 880.0f, m_raceCountdownDigit > 0 ? 0.08f : 0.18f);
            }
        }
    } else if (!m_raceFinished) {
        m_inRaceTime += dt;
        m_currentLapTime += dt;
        Race_Update(dt);
    }

    m_raceCinematicActive = (m_raceCountdownActive && m_raceCountdownTimer > 1.0f);
    m_raceCinematicTime = std::max(0.0f, 4.0f - m_raceCountdownTimer);

    // 2. Post-race cooldown coast before Race Summary screen
    if (m_raceFinished) {
        m_raceFinishTimer += dt;
        m_playerCarSpeed *= std::max(0.0f, 1.0f - 0.65f * dt);
        m_playerCarZ += (m_playerCarSpeed / 3.6f) * dt;
        UpdateInRaceOpponents(dt);
        m_playerWheelRot += (m_playerCarSpeed / 3.6f) * dt * (360.0f / (2.0f * (float)M_PI * 0.32f));
        if (m_raceFinishTimer >= 3.0f) {
            SetState(SCREEN_RACE_RESULTS);
        }
        return;
    }

    // 3. Starting grid red lights: rev engine, keep grid locked until "GO!"
    if (m_raceCountdownActive && m_raceCountdownDigit > 0) {
        if (m_keyAccelerate) {
            m_playerCarRPM = std::min(m_playerCarRPM + 7000.0f * dt, 6500.0f);
        } else {
            m_playerCarRPM = std::max(m_playerCarRPM - 4000.0f * dt, 1000.0f);
        }
        m_playerCarSpeed = 0.0f;
        m_playerWheelRot += (m_playerCarSpeed / 3.6f) * dt * (360.0f / (2.0f * (float)M_PI * 0.32f));
        Audio_UpdateEngine(1, m_playerCarRPM, m_keyAccelerate ? 1.0f : 0.0f, 0.0f, 6800.0f);
        Audio_UpdateSurface(1, 0.0f, 0.0f, 0.0f);
        return;
    }

    // 4. Advance AI opponents (difficulty-scaled in UpdateInRaceOpponents)
    UpdateInRaceOpponents(dt);

    // 5. Real .sim Physics Integration + Assists (Transmission, ABS, TC, BWorld surface)
    const PhysPartsSimData *sim = PhysParts_GetSimData();
    int maxGears = (sim && sim->numGears >= 4 && sim->numGears <= 7) ? sim->numGears : 6;
    float simMaxKmh = (sim && sim->maxSpeedKmh >= 120.0f) ? sim->maxSpeedKmh : 245.0f;
    float simMassKg = (sim && sim->massKg >= 800.0f) ? sim->massKg : 1370.0f;
    float simRedline = (sim && sim->redlineRpm >= 4500.0f) ? sim->redlineRpm : 6700.0f;

    BSurfaceType surface = (fabsf(m_playerCarX) > 2.55f) ? BSURFACE_GRASS : BSURFACE_ASPHALT;
    m_surfaceFriction = BWorld_GetSurfaceFriction(surface);
    float surfaceTopMult = (surface == BSURFACE_GRASS) ? 0.68f : 1.0f;
    float dmgPowerMult = (m_raceDamageMode == 2) ? (0.55f + 0.45f * PhysParts_GetPartHealth(0)) : 1.0f;
    float topSpeed = simMaxKmh * surfaceTopMult * dmgPowerMult;

    bool isAWD = (m_quickRaceCarIndex % 5 == 1 || m_quickRaceCarIndex % 5 == 3 || m_quickRaceCarIndex % 5 == 4);
    float baseAccel = isAWD ? 30.0f : 28.0f;
    float torqueFactor = PhysParts_GetTorqueAtRPM(m_playerCarRPM) / 225.0f;
    if (torqueFactor < 0.45f) torqueFactor = 0.45f;
    if (torqueFactor > 1.75f) torqueFactor = 1.75f;
    float massScale = 1370.0f / simMassKg;
    float accelRate = baseAccel * torqueFactor * massScale * (isAWD || m_raceTractionCtrl ? 1.0f : 0.92f);

    if (m_keyAccelerate) {
        if (m_playerCarGear == 0) {
            if (!m_raceManualTrans) {
                m_playerCarSpeed += 50.0f * dt;
                if (m_playerCarSpeed >= 0.0f) {
                    m_playerCarGear = 1;
                    m_wrongWayActive = false;
                }
            } else {
                // In manual Reverse, throttle drives backwards
                m_playerCarSpeed -= 18.0f * dt;
                if (m_playerCarSpeed < -45.0f) m_playerCarSpeed = -45.0f;
            }
        } else {
            float gearRatio = (sim && m_playerCarGear <= maxGears) ? sim->gearRatios[m_playerCarGear] : 1.0f;
            float ratioMult = std::max(0.55f, std::min(1.65f, gearRatio / 1.56f));
            // Per-gear speed ceiling in manual transmission
            float gearCeiling = topSpeed;
            if (m_raceManualTrans && m_playerCarGear < maxGears) {
                gearCeiling = std::min(topSpeed, (simMaxKmh * (float)m_playerCarGear / (float)maxGears) * 1.08f);
            }
            if (m_playerCarSpeed < gearCeiling) {
                m_playerCarSpeed += accelRate * ratioMult * dt;
                if (m_playerCarSpeed > gearCeiling) m_playerCarSpeed = gearCeiling;
            } else if (m_playerCarSpeed > topSpeed) {
                m_playerCarSpeed -= 18.0f * dt;
            }
        }
    } else if (m_keyBrake) {
        if (m_playerCarSpeed > 1.0f) {
            float brakeDecel = m_raceABS ? 56.0f : 46.0f;
            m_playerCarSpeed -= brakeDecel * dt;
            if (m_playerCarSpeed < 0.0f) m_playerCarSpeed = 0.0f;
            if (!m_raceABS && fabsf(m_playerCarSpeed) > 90.0f) {
                m_playerCarSteer += sinf(m_inRaceTime * 9.0f) * 0.25f * dt;
            }
        } else if (!m_raceManualTrans || m_playerCarGear == 0) {
            m_playerCarGear = 0;
            m_playerCarSpeed -= 18.0f * dt;
            if (m_playerCarSpeed < -45.0f) m_playerCarSpeed = -45.0f;
        }
    } else {
        float coastDrag = (surface == BSURFACE_GRASS) ? 14.0f : 4.5f;
        if (m_playerCarSpeed > 0.0f) {
            m_playerCarSpeed = std::max(0.0f, m_playerCarSpeed - coastDrag * dt);
        } else if (m_playerCarSpeed < 0.0f) {
            m_playerCarSpeed = std::min(0.0f, m_playerCarSpeed + 6.5f * dt);
        }
    }

    // Grass verge rolling resistance while on throttle above threshold
    if (surface == BSURFACE_GRASS && m_playerCarSpeed > topSpeed) {
        m_playerCarSpeed = std::max(topSpeed, m_playerCarSpeed - 20.0f * dt);
    }

    if (!m_raceManualTrans && m_keyAccelerate && m_playerCarGear == 0 && m_playerCarSpeed >= -0.5f) {
        m_playerCarGear = 1;
    }

    if (m_playerCarSpeed < -1.0f || (m_playerCarGear == 0 && m_playerCarSpeed < -0.1f)) {
        m_wrongWayActive = true;
    } else if (m_playerCarSpeed > 0.5f) {
        m_wrongWayActive = false;
    }

    // Steering responsiveness & traction
    float steerScale = m_raceABS || !m_keyBrake ? 1.0f : 0.65f;
    if (m_raceDamageMode == 2) {
        steerScale *= (1.0f - 0.25f * m_damageSteering);
    }
    if (m_keySteerLeft) {
        m_playerCarSteer = std::max(m_playerCarSteer - 3.0f * steerScale * dt, -1.0f);
    } else if (m_keySteerRight) {
        m_playerCarSteer = std::min(m_playerCarSteer + 3.0f * steerScale * dt, 1.0f);
    } else {
        m_playerCarSteer *= std::max(0.0f, 1.0f - 5.0f * dt);
    }

    if (!m_raceTractionCtrl && !isAWD && m_keyAccelerate && m_playerCarSpeed > 5.0f && m_playerCarSpeed < 65.0f) {
        m_playerCarSteer += sinf(m_inRaceTime * 11.0f) * 0.12f * dt;
    }

    m_playerCarX += m_playerCarSteer * (fabsf(m_playerCarSpeed) / 30.0f) * dt * 2.5f * (0.7f + 0.3f * m_surfaceFriction);

    // 6. Wall / barrier collision
    if (m_playerCarX < -3.2f || m_playerCarX > 3.2f) {
        bool leftWall = (m_playerCarX < -3.2f);
        m_playerCarX = leftWall ? -3.2f : 3.2f;
        if (fabsf(m_playerCarSpeed) > 12.0f) {
            float impact = fabsf(m_playerCarSpeed) / 80.0f;
            if (m_raceDamageMode > 0) ApplyCollisionDamage(impact);
            if (m_raceDamageMode == 2) PhysParts_ApplyDamage(0, impact * 0.12f);
            m_playerCarSpeed *= 0.65f;
            m_playerCarSteer = leftWall ? 0.25f : -0.25f;
            if (m_optVolSfx > 0) Audio_PlayCollision(impact, leftWall ? -0.65f : 0.65f);
        }
    }

    // 7. Car-to-Car AI collisions
    int oppCount = std::min(m_quickRaceOpponentsCount, 7);
    for (int i = 0; i < oppCount; ++i) {
        float oppLat = 4.6f * m_opponents[i].lateralOffset;
        float dz = m_playerCarZ - m_opponents[i].trackDist;
        float dx = m_playerCarX - oppLat;
        if (fabsf(dz) < 4.3f && fabsf(dx) < 1.85f) {
            float relKmh = fabsf(m_playerCarSpeed - m_opponents[i].speedKmh);
            if (fabsf(dx) > 1.15f) {
                float push = (dx >= 0.0f) ? 0.35f : -0.35f;
                m_playerCarX = std::max(-3.1f, std::min(3.1f, m_playerCarX + push));
                m_opponents[i].lateralOffset = std::max(-0.8f, std::min(0.8f, m_opponents[i].lateralOffset - push * 0.15f));
            } else {
                float avg = m_playerCarSpeed * 0.65f + m_opponents[i].speedKmh * 0.35f;
                m_opponents[i].speedKmh = std::max(m_opponents[i].speedKmh, m_playerCarSpeed * 0.85f);
                m_playerCarSpeed = avg;
                if (dz <= 0.0f) {
                    m_playerCarZ = m_opponents[i].trackDist - 4.4f;
                } else {
                    m_playerCarZ = m_opponents[i].trackDist + 4.4f;
                }
            }
            if (relKmh > 12.0f) {
                float imp = std::min(1.5f, relKmh / 65.0f);
                if (m_raceDamageMode > 0) ApplyCollisionDamage(imp);
                if (m_raceDamageMode == 2) PhysParts_ApplyDamage(0, imp * 0.10f);
                if (m_optVolSfx > 0) Audio_PlayCollision(imp, dx > 0.0f ? -0.45f : 0.45f);
            }
        }
    }

    m_playerCarZ += (m_playerCarSpeed / 3.6f) * dt;

    // 8. Transmission & RPM calculation from active gear ratios
    if (m_playerCarGear == 0) {
        m_playerCarRPM = 1000.0f + (fabsf(m_playerCarSpeed) / 45.0f) * 4500.0f;
    } else {
        if (!m_raceManualTrans) {
            int autoGear = 1;
            float span = simMaxKmh / (float)maxGears;
            for (int g = 1; g < maxGears; ++g) {
                if (m_playerCarSpeed >= span * (float)g) autoGear = g + 1;
            }
            m_playerCarGear = autoGear;
        }
        int g = std::max(1, std::min(maxGears, m_playerCarGear));
        float gLow = (g == 1) ? 0.0f : (simMaxKmh * (float)(g - 1) / (float)maxGears) * 0.85f;
        float gHigh = (simMaxKmh * (float)g / (float)maxGears) * 1.05f;
        float norm = (m_playerCarSpeed - gLow) / std::max(10.0f, gHigh - gLow);
        norm = std::max(0.0f, std::min(1.1f, norm));
        m_playerCarRPM = (g == 1 ? 1000.0f : 3200.0f) + norm * (simRedline - (g == 1 ? 1000.0f : 3200.0f));
        if (!m_raceTractionCtrl && !isAWD && m_keyAccelerate && g == 1 && m_playerCarSpeed < 45.0f) {
            m_playerCarRPM += 600.0f;
        }
    }
    if (m_playerCarRPM > simRedline + 400.0f) m_playerCarRPM = simRedline + 400.0f;
    if (m_playerCarRPM < 850.0f) m_playerCarRPM = 850.0f;

    // 9. Lap progression & Checkered Flag Finish Detection (FUN_00416320)
    float trackLen = NormandieTrack3D_GetTotalLength();
    if (trackLen < 100.0f) trackLen = 12000.0f;
    int lapNow = (m_playerCarZ > 0.0f) ? ((int)(m_playerCarZ / trackLen) + 1) : 1;
    if (lapNow > m_playerLap) {
        m_lastLapTime = m_currentLapTime;
        if (m_bestLapTime <= 0.0f || m_lastLapTime < m_bestLapTime) {
            m_bestLapTime = m_lastLapTime;
        }
        m_splitDisplayTimer = 3.5f;
        if (m_playerLap >= m_raceTotalLaps) {
            CompleteRaceNow();
        } else {
            m_playerLap = lapNow;
            m_currentLapTime = 0.0f;
            if (m_optVolSpeech > 0) {
                Audio_PlaySpeech("record-newlap.bnk");
            }
        }
    }

    // 10. Cockpit head bob, wheel rotation, leaderboard & continuous multi-channel sound
    float bobFreq = (fabsf(m_playerCarSpeed) / 20.0f) * 12.0f;
    m_headBobX = sinf(m_inRaceTime * bobFreq) * 0.0015f * (fabsf(m_playerCarSpeed) / 100.0f);
    m_headBobY = fabsf(cosf(m_inRaceTime * bobFreq * 1.3f)) * 0.0025f * (fabsf(m_playerCarSpeed) / 100.0f);
    m_playerWheelRot += (m_playerCarSpeed / 3.6f) * dt * (360.0f / (2.0f * (float)M_PI * 0.32f));
    UpdateLeaderboardRanks();

    float lateralSlip = fabsf(m_playerCarSteer) * (fabsf(m_playerCarSpeed) / 120.0f);
    if (m_keyBrake && !m_raceABS && fabsf(m_playerCarSpeed) > 65.0f) lateralSlip = std::max(lateralSlip, 0.7f);
    Audio_UpdateEngine(1, m_playerCarRPM, m_keyAccelerate ? 1.0f : 0.0f, m_playerCarSpeed, simRedline);
    Audio_UpdateSurface(1, m_playerCarSpeed, lateralSlip, (surface == BSURFACE_GRASS) ? 1.0f : 0.0f);
}

void MenuManager::RenderQuickRaceSettingsUI()
{
    static const char *s_dmgNames[3] = { "off", "visual", "full" };
    const PhysPartsSimData *sim = PhysParts_GetSimData();

    const float px = 140.0f, py = 148.0f, pw = 360.0f, ph = 286.0f;
    DrawGouraudQuad(px, py, pw, ph, 0xE8D8C480, 0xE8D8C480, 0xE8B49A52, 0xE8B49A52);
    DrawOutlineRect(px, py, pw, ph, 0xFF000000);
    DrawOutlineRect(px + 1.0f, py + 1.0f, pw - 2.0f, ph - 2.0f, 0xFF998866);

    FFNFont *f7 = LoadFont("Univers7b.ffn");
    FFNFont *f8 = LoadFont("Univers8b.ffn");
    if (!f8) f8 = f7;

    // Selected car header & real .sim summary strip
    DrawSolidRect(160.0f, 160.0f, 14.0f, 12.0f, GetCurrentCarColor());
    DrawOutlineRect(160.0f, 160.0f, 14.0f, 12.0f, 0xFF000000);
    DrawString(f8, 182, 159, s_quickRaceCarNames[m_quickRaceCarIndex % 7], 0xFF201008, 0);
    DrawString(f8, 482, 159, "RACE SETTINGS", 0xFF700000, 2);

    if (f7 && sim) {
        char specBuf[96];
        snprintf(specBuf, sizeof(specBuf), "%.0fkg  |  %d-spd  |  %.0f km/h  |  %.0f RPM",
                 sim->massKg, sim->numGears, sim->maxSpeedKmh, sim->redlineRpm);
        DrawString(f7, 320, 179, specBuf, 0xFF332818, 1);
    }
    DrawSolidRect(150.0f, 199.0f, 340.0f, 1.0f, 0x80000000);

    char lapsBuf[16];
    snprintf(lapsBuf, sizeof(lapsBuf), "%d", m_raceTotalLaps);
    struct SettingRow { const char *label; const char *val; };
    SettingRow rows[6] = {
        { GetLocalizedString(24040, "transmission"), m_raceManualTrans ? "manual" : "automatic" },
        { GetLocalizedString(24039, "ABS"),          m_raceABS ? "on" : "off" },
        { GetLocalizedString(24038, "traction"),     m_raceTractionCtrl ? "on" : "off" },
        { GetLocalizedString(24037, "roof"),         m_raceRoofOpen ? "open" : "closed" },
        { GetLocalizedString(24036, "damage"),       s_dmgNames[m_raceDamageMode % 3] },
        { "laps",                                    lapsBuf }
    };

    for (int r = 0; r < 6; ++r) {
        float ry = 213.0f + (float)r * 30.0f;
        bool hov = (m_hoverSettingsRow == r);
        DrawString(f8, 228, (int)(ry + 2), rows[r].label, 0xFF181008, 2);
        RenderWinePlate(239.0f, ry, 162.0f, 18.0f, hov);
        DrawString(f7, 314, (int)(ry + 4), rows[r].val, hov ? 0xFF000000 : 0xFFFFFFFF, 1);
        DrawDownArrow(388.0f, ry + 6.0f, hov ? 0xFF000000 : 0xFFD0D0D0);
    }

    // Back / Done button matching settings.lay section.11 (280, 407, 80, 18)
    bool hovBack = (m_hoverSettingsRow == 6);
    RenderWinePlate(280.0f, 407.0f, 80.0f, 18.0f, hovBack);
    DrawString(f8, 320, 410, GetLocalizedString(24048, "ok"), hovBack ? 0xFF000000 : 0xFFFFFFFF, 1);
}

void MenuManager::RenderInRacePauseOverlay()
{
    DrawSolidRect(0.0f, 0.0f, 640.0f, 480.0f, 0x90000000);

    const float bx = 200.0f, by = 118.0f, bw = 240.0f, bh = 224.0f;
    DrawGouraudQuad(bx, by, bw, bh, 0xF0E8D89C, 0xF0E8D89C, 0xF0C8AC5E, 0xF0C8AC5E);
    DrawOutlineRect(bx, by, bw, bh, 0xFF000000);
    DrawOutlineRect(bx + 1.0f, by + 1.0f, bw - 2.0f, bh - 2.0f, 0xFF705820);

    FFNFont *f8 = LoadFont("Univers8b.ffn");
    FFNFont *f7 = LoadFont("Univers7b.ffn");
    if (!f8) f8 = f7;

    if (!m_racePauseConfirmQuit) {
        DrawString(f8, 320, 132, "Game Paused", 0xFF100804, 1);
        DrawSolidRect(bx + 16.0f, 154.0f, bw - 32.0f, 1.0f, 0x80000000);
        static const char *s_pauseItems[4] = { "Continue", "Restart", "Options", "Quit Race" };
        for (int i = 0; i < 4; ++i) {
            float py = 168.0f + (float)i * 36.0f;
            bool hov = (m_hoverPauseItem == i);
            RenderWinePlate(230.0f, py, 180.0f, 24.0f, hov);
            DrawString(f8, 320, (int)(py + 6), s_pauseItems[i], hov ? 0xFF000000 : 0xFFFFFFFF, 1);
        }
    } else {
        DrawString(f8, 320, 146, "Quit Race", 0xFF700000, 1);
        DrawString(f7, 320, 190, "Are you sure?", 0xFF100804, 1);
        bool hovYes = (m_hoverPauseConfirmItem == 0);
        bool hovNo = (m_hoverPauseConfirmItem == 1);
        RenderWinePlate(230.0f, 246.0f, 82.0f, 24.0f, hovYes);
        DrawString(f8, 271, 252, "Yes", hovYes ? 0xFF000000 : 0xFFFFFFFF, 1);
        RenderWinePlate(328.0f, 246.0f, 82.0f, 24.0f, hovNo);
        DrawString(f8, 369, 252, "No", hovNo ? 0xFF000000 : 0xFFFFFFFF, 1);
    }
}

void MenuManager::RenderRaceResultsUI()
{
    static const char *s_tracks[7] = { "Normandie", "Corsica", "Pyrenees", "Autobahn", "Cote d'Azur", "Schwarzwald", "Alps" };

    const float bx = 80.0f, by = 48.0f, bw = 480.0f, bh = 382.0f;
    DrawGouraudQuad(bx, by, bw, bh, 0xEE18100C, 0xEE18100C, 0xEE080402, 0xEE080402);
    DrawOutlineRect(bx, by, bw, bh, 0xFFD4B86A);

    int cw = 0, ch = 0;
    void *cTex = LoadTextureFSH("GameData/DashHud/congrats1.fsh", 0, &cw, &ch);
    if (cTex && cw > 0 && ch > 0) {
        DrawTexturedQuad(bx + 12.0f, by + 10.0f, (float)std::min(cw, 110), (float)std::min(ch, 50),
                         (THRASHTEXTURE*)cTex, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
    }

    FFNFont *f10 = LoadFont("Univers10b.ffn");
    FFNFont *f8 = LoadFont("Univers8b.ffn");
    FFNFont *f7 = LoadFont("Univers7b.ffn");
    if (!f10) f10 = f8;
    if (!f8) f8 = f7;

    DrawString(f10, 320, 58, "RACE SUMMARY", 0xFFFFCC33, 1);

    char subBuf[96];
    snprintf(subBuf, sizeof(subBuf), "%s (%s)  -  %s  (%d %s)",
             s_tracks[m_quickRaceLocationIndex % 7], m_raceReverse ? "Rev" : "Fwd",
             s_quickRaceCarNames[m_quickRaceCarIndex % 7],
             m_raceTotalLaps, m_raceTotalLaps == 1 ? "lap" : "laps");
    DrawString(f7, 320, 80, subBuf, 0xFFDDDDDD, 1);

    char rankHeadline[64];
    snprintf(rankHeadline, sizeof(rankHeadline), "Finish %d%s Place!", m_playerRank, GetRankSuffix(m_playerRank));
    DrawString(f8, 320, 102, rankHeadline, (m_playerRank <= 3) ? 0xFF55FF66 : 0xFFFFBB00, 1);

    char finishSummary[128];
    float effBest = (m_bestLapTime > 0.0f) ? m_bestLapTime : (m_inRaceTime / (float)std::max(1, m_raceTotalLaps));
    RaceFinish_FormatTimeStr(finishSummary, sizeof(finishSummary), m_inRaceTime, effBest);
    DrawString(f7, 320, 122, finishSummary, 0xFFFFFFFF, 1);

    DrawSolidRect(bx + 20.0f, 144.0f, bw - 40.0f, 1.0f, 0xFF887744);
    DrawString(f7, 106, 152, "Pos", 0xFFFFCC33, 0);
    DrawString(f7, 156, 152, "Driver", 0xFFFFCC33, 0);
    DrawString(f7, 380, 152, "Time / Split", 0xFFFFCC33, 0);

    int oppCount = std::min(m_quickRaceOpponentsCount, 7);
    int totalCars = oppCount + 1;
    const char *playerName = (m_selectedProfile >= 0 && m_selectedProfile < (int)m_profiles.size())
                             ? m_profiles[m_selectedProfile].name.c_str() : "Player";
    uint32_t playerColor = GetCurrentCarColor();

    for (int r = 0; r < totalCars; ++r) {
        int rank = r + 1;
        int ry = 174 + r * 24;
        const char *rowName = playerName;
        uint32_t rowCol = playerColor;
        bool isPlayerRow = (m_playerRank == rank);
        char rowTime[32];

        if (isPlayerRow) {
            FormatRaceTimeStr(m_inRaceTime, rowTime, sizeof(rowTime));
            DrawSolidRect(bx + 16.0f, (float)(ry - 2), bw - 32.0f, 20.0f, 0x45FFBB00);
        } else {
            rowTime[0] = '\0';
            for (int i = 0; i < oppCount; ++i) {
                if (m_opponents[i].currentRank == rank) {
                    rowName = m_opponents[i].name;
                    rowCol = m_opponents[i].color;
                    const RaceFinishRecord *rec = RaceFinish_GetRecord(i + 1);
                    if (rec && rec->hasFinished) {
                        FormatRaceTimeStr(rec->totalTimeSec, rowTime, sizeof(rowTime));
                    } else if (m_opponents[i].splitDiff >= 0.0f) {
                        FormatRaceTimeStr(m_opponents[i].splitDiff, rowTime, sizeof(rowTime), false);
                    } else {
                        FormatRaceTimeStr(-m_opponents[i].splitDiff, rowTime, sizeof(rowTime), true);
                    }
                    break;
                }
            }
        }

        char posStr[16];
        snprintf(posStr, sizeof(posStr), "%d%s", rank, GetRankSuffix(rank));
        DrawString(f8, 106, ry + 2, posStr, isPlayerRow ? 0xFFFFEE55 : 0xFFE0E0E0, 0);
        DrawSolidRect(142.0f, (float)(ry + 5), 8.0f, 8.0f, rowCol);
        DrawOutlineRect(142.0f, (float)(ry + 5), 8.0f, 8.0f, 0xFF000000);
        DrawString(f8, 158, ry + 2, rowName, isPlayerRow ? 0xFFFFFFFF : 0xFFCCCCCC, 0);
        DrawString(f8, 380, ry + 2, rowTime, isPlayerRow ? 0xFF66FF77 : 0xFFE04040, 0);
    }

    bool hovRestart = (m_hoverResultsButton == 0);
    bool hovContinue = (m_hoverResultsButton == 1);
    RenderWinePlate(190.0f, 396.0f, 110.0f, 22.0f, hovRestart);
    DrawString(f8, 245, 401, "Restart", hovRestart ? 0xFF000000 : 0xFFFFFFFF, 1);

    RenderWinePlate(340.0f, 396.0f, 110.0f, 22.0f, hovContinue);
    DrawString(f8, 395, 401, "Continue", hovContinue ? 0xFF000000 : 0xFFFFFFFF, 1);
}

void MenuManager::RenderCreditsUI()
{
    m_creditsScrollY += 0.35f;
    float totalH = (float)std::max((size_t)20, m_creditsLines.size()) * 16.0f + 260.0f;
    if (m_creditsScrollY > totalH) {
        m_creditsScrollY = 0.0f;
    }

    const float bx = 138.0f, by = 132.0f, bw = 364.0f, bh = 286.0f;
    DrawGouraudQuad(bx, by, bw, bh, 0xE8241C16, 0xE8241C16, 0xE8100C08, 0xE8100C08);
    DrawOutlineRect(bx, by, bw, bh, 0xFFD4B86A);

    FFNFont *f10 = LoadFont("Univers10b.ffn");
    FFNFont *f8 = LoadFont("Univers8b.ffn");
    FFNFont *f7 = LoadFont("Univers7b.ffn");
    if (!f10) f10 = f8;
    if (!f8) f8 = f7;

    DrawString(f10, 320, 140, "NEED FOR SPEED: PORSCHE UNLEASHED", 0xFFFFCC33, 1);
    DrawSolidRect(bx + 16.0f, 160.0f, bw - 32.0f, 1.0f, 0x80D4B86A);

    // Clip vertically inside credits box
    int rowTop = 166;
    int rowBot = 382;
    for (size_t i = 0; i < m_creditsLines.size(); ++i) {
        int y = (int)(rowBot - m_creditsScrollY + (float)i * 16.0f);
        if (y < rowTop || y > rowBot - 12) continue;
        const std::string &ln = m_creditsLines[i];
        if (ln.empty()) continue;
        if (ln[0] == '#') {
            DrawString(f8, 320, y, ln.c_str() + 1, 0xFFFFCC33, 1);
        } else if (ln[0] == '!') {
            DrawString(f8, 320, y, ln.c_str() + 1, 0xFFFF6644, 1);
        } else if (ln[0] == '*') {
            DrawString(f7, 320, y, ln.c_str() + 1, 0xFFAAAAAA, 1);
        } else {
            DrawString(f7, 320, y, ln.c_str(), 0xFFFFFFFF, 1);
        }
    }

    RenderWinePlate(265.0f, 392.0f, 110.0f, 18.0f, m_hoverChronicleBtn == 0);
    DrawString(f7, 320, 396, GetLocalizedString(10501, "back"), (m_hoverChronicleBtn == 0) ? 0xFF000000 : 0xFFFFFFFF, 1);
}

void MenuManager::RenderChronicleUI()
{
    static const char *s_eraTitles[5] = {
        "1948 - 1965 : 356 Lineage",
        "1964 - 1973 : Early 911 & Carrera RS",
        "1974 - 1989 : 930 Turbo & 959",
        "1976 - 1995 : 924 / 944 / 968 / 928",
        "1993 - 2000 : 993 / Boxster / 996"
    };
    static const int s_eraHelpIds[5] = { 1169, 1170, 1171, 1172, 1173 };
    static const char *s_eraFacts[5][4] = {
        { "1948 Porsche 356 No.1 Roadster", "Air-cooled flat-4 boxer (40 - 130 hp)", "Lightweight aluminum & steel monocoque", "Birth of Porsche sports heritage in Gmund" },
        { "1964 Porsche 911 (2.0L Flat-6)", "1973 911 Carrera RS 2.7 Ducktail", "Iconic 210 hp Rennsport homologation", "Dominated Targa Florio & endurance stages" },
        { "1975 Porsche 930 Turbo (3.0L / 3.3L)", "1987 Porsche 959 Twin-Turbo AWD (450 hp)", "Electronic AWD & sequential twin turbos", "Pioneered supercar aerodynamics & traction" },
        { "1976 Porsche 924 & 1978 928 V8", "Front-engine, rear-transaxle 50:50 balance", "1986 944 Turbo & 1992 968 Club Sport", "GT refinement with agile chassis handling" },
        { "1994 - 1998 Porsche 911 (993) 3.6L", "Final air-cooled flat-6 (272 - 430 hp)", "1997 Boxster & 1998 911 Carrera (996)", "Inspiration for Need For Speed: Porsche Unleashed" }
    };

    const float bx = 128.0f, by = 132.0f, bw = 384.0f, bh = 286.0f;
    DrawGouraudQuad(bx, by, bw, bh, 0xEED8C480, 0xEED8C480, 0xEEB49A52, 0xEEB49A52);
    DrawOutlineRect(bx, by, bw, bh, 0xFF000000);

    FFNFont *f10 = LoadFont("Univers10b.ffn");
    FFNFont *f8 = LoadFont("Univers8b.ffn");
    FFNFont *f7 = LoadFont("Univers7b.ffn");
    if (!f10) f10 = f8;
    if (!f8) f8 = f7;

    DrawString(f10, 320, 140, "PORSCHE CHRONICLE", 0xFF700000, 1);

    // 5 Era selection tabs
    for (int e = 0; e < 5; ++e) {
        float ex = bx + 12.0f + (float)e * 73.0f;
        bool active = (m_chronicleEra == e);
        bool hov = (m_hoverChronicleBtn == (10 + e));
        RenderButtonPlate(ex, 166.0f, 68.0f, 18.0f, hov || active, true);
        static const char *s_shortEra[5] = { "356", "Early 911", "Turbo/959", "924-968", "993/996" };
        DrawString(f7, (int)(ex + 34.0f), 170, s_shortEra[e], (hov || active) ? 0xFFFFFFFF : 0xFFDDDDDD, 1);
    }

    int era = m_chronicleEra % 5;
    DrawSolidRect(bx + 14.0f, 194.0f, bw - 28.0f, 174.0f, 0xCC1C1410);
    DrawOutlineRect(bx + 14.0f, 194.0f, bw - 28.0f, 174.0f, 0xFF604828);

    DrawString(f8, 320, 206, s_eraTitles[era], 0xFFFFCC33, 1);
    DrawString(f7, 320, 224, GetLocalizedString(s_eraHelpIds[era], ""), 0xFFCCCCCC, 1);
    DrawSolidRect(bx + 32.0f, 240.0f, bw - 64.0f, 1.0f, 0x80FFCC33);

    for (int k = 0; k < 4; ++k) {
        DrawString(f7, 320, 256 + k * 24, s_eraFacts[era][k], 0xFFFFFFFF, 1);
    }

    RenderWinePlate(150.0f, 384.0f, 90.0f, 18.0f, m_hoverChronicleBtn == 1);
    DrawString(f7, 195, 388, "< prev", (m_hoverChronicleBtn == 1) ? 0xFF000000 : 0xFFFFFFFF, 1);
    RenderWinePlate(275.0f, 384.0f, 90.0f, 18.0f, m_hoverChronicleBtn == 0);
    DrawString(f7, 320, 388, GetLocalizedString(10501, "back"), (m_hoverChronicleBtn == 0) ? 0xFF000000 : 0xFFFFFFFF, 1);
    RenderWinePlate(400.0f, 384.0f, 90.0f, 18.0f, m_hoverChronicleBtn == 2);
    DrawString(f7, 445, 388, "next >", (m_hoverChronicleBtn == 2) ? 0xFF000000 : 0xFFFFFFFF, 1);
}

void MenuManager::RenderExitConfirmUI()
{
    // Dialog box: white/gold border over dark background inside oval
    // Box size ~270×90 centered at (320, 243)
    const float bx = 185.0f, by = 197.0f, bw = 270.0f, bh = 90.0f;

    // Background: beige/cream gradient (from video)
    DrawGouraudQuad(bx, by, bw, bh,
                    0xFFE8D89C, 0xFFE8D89C, 0xFFD4B86A, 0xFFD4B86A);
    // Border: dark outline
    DrawOutlineRect(bx, by, bw, bh, 0xFF000000);
    DrawOutlineRect(bx + 1.0f, by + 1.0f, bw - 2.0f, bh - 2.0f, 0xFF808060);

    // Text: "Are you sure you wish to exit to system?"
    FFNFont *f7 = LoadFont("Univers7b.ffn");
    if (f7) {
        DrawString(f7, (int)(bx + bw / 2.0f), (int)(by + 16), "Are you sure you wish to exit to system?", 0xFF000000, 1);
    }

    // Buttons: "ok" and "cancel"
    const float okX = bx + 40.0f, okW = 80.0f, okY = by + 42.0f, okH = 18.0f;
    const float cancelX = bx + 150.0f, cancelW = 80.0f, cancelY = by + 42.0f, cancelH = 18.0f;

    bool hoverOk     = (m_hoverExitConfirmButton == 0);
    bool hoverCancel = (m_hoverExitConfirmButton == 1);

    RenderWinePlate(okX, okY, okW, okH, hoverOk);
    DrawString(f7, (int)(okX + okW / 2.0f), (int)(okY + 4), "ok", hoverOk ? 0xFF000000 : 0xFFFFFFFF, 1);

    RenderWinePlate(cancelX, cancelY, cancelW, cancelH, hoverCancel);
    DrawString(f7, (int)(cancelX + cancelW / 2.0f), (int)(cancelY + 4), "cancel", hoverCancel ? 0xFF000000 : 0xFFFFFFFF, 1);
}

void MenuManager::RenderOptionsUI()
{
    // 1. Authentic background from ScreenOptionOval.lay / OptOval.fsh (45 tiles covering 640x480)
    if (!m_screenOptionOvalLay.controls.empty()) {
        RenderLayout(m_screenOptionOvalLay);
    } else {
        const float cx = 320.0f, cy = 243.0f;
        DrawFilledOval(cx, cy, 216.0f, 206.0f, 0xE8C8B880);
    }

    // 2. Authentic top-arch curved fan tabs (tabs.fsh)
    RenderOptionsTopTabs();

    // 3. Tab content
    switch (m_optionsTab) {
    case 0: RenderAudioTab(); break;
    case 1: RenderControllersTab(); break;
    case 2: RenderCamerasTab(); break;
    case 3: RenderGraphicsTab(); break;
    case 4: RenderDisplayTab(); break;
    default: break;
    }

    // 4. Hover tooltip box
    RenderOptionsTooltip();
}

void MenuManager::RenderOptionsTopTabs()
{
    struct TopTabDef {
        float x;
        float textCenterX;
        int shapeSelected;   // in tabs.fsh
        int shapeHover;      // in tabs.fsh
        int shapeMouseDown;  // in tabs.fsh
        int flip;
        int stringID;
        const char *fallback;
    };
    static const TopTabDef s_tabs[5] = {
        {  59.0f, 120.0f, 0, 6, 3, 0, 14102, "audio" },
        { 154.0f, 219.0f, 1, 7, 4, 0, 14101, "controllers" },
        { 263.0f, 320.0f, 2, 8, 5, 0, 14100, "cameras" },
        { 354.0f, 423.0f, 1, 7, 4, 1, 14104, "graphics" },
        { 414.0f, 521.0f, 0, 6, 3, 1, 14103, "display" },
    };

    FFNFont *tabFont = LoadFont("Univers8b.ffn");
    if (!tabFont) tabFont = LoadFont("Univers7b.ffn");

    for (int t = 0; t < 5; ++t) {
        const auto &tab = s_tabs[t];
        bool isSelected = (m_optionsTab == t);
        bool isHover = (m_hoverOptionsTab == t);

        int shape = -1;
        if (isSelected) {
            shape = tab.shapeSelected;
        } else if (isHover) {
            shape = m_mouseDown ? tab.shapeMouseDown : tab.shapeHover;
        }

        if (shape >= 0) {
            int tw = 0, th = 0;
            void *tex = LoadTextureFSH("tabs.fsh", shape, &tw, &th);
            if (tex && tw > 0 && th > 0) {
                float u0 = (tab.flip & 1) ? 1.0f : 0.0f;
                float u1 = (tab.flip & 1) ? 0.0f : 1.0f;
                DrawTexturedQuad(tab.x, 0.0f, (float)tw, (float)th, (THRASHTEXTURE*)tex, u0, 0.0f, u1, 1.0f, 0xFFFFFFFF);
            }
        }

        uint32_t textCol = 0xFFFFFFFF;
        if (isHover && !isSelected) {
            textCol = 0xFF000000;
        } else if (!isSelected) {
            textCol = 0xFFD8D8D8;
        }
        if (tabFont) {
            DrawString(tabFont, (int)tab.textCenterX, 10, GetLocalizedString(tab.stringID, tab.fallback), textCol, 1);
        }
    }
}

void MenuManager::RenderOptionsTooltip()
{
    const char *tipText = nullptr;
    if (m_hoverOptionsTab >= 0 && m_hoverOptionsTab < 5) {
        static const int s_helpIds[5] = { 1175, 1176, 1177, 1178, 1179 };
        static const char *s_helpFallbacks[5] = {
            "Modify the audio settings",
            "Modify the controller settings",
            "Modify the camera settings",
            "Modify the graphics settings",
            "Modify the display settings"
        };
        tipText = GetLocalizedString(s_helpIds[m_hoverOptionsTab], s_helpFallbacks[m_hoverOptionsTab]);
    }

    if (tipText && tipText[0] != '\0') {
        FFNFont *f7 = LoadFont("Univers7b.ffn");
        int tw = GetStringWidth(f7, tipText);
        float bx = 320.0f - (tw / 2.0f) - 12.0f;
        float by = 432.0f;
        float bw = (float)tw + 24.0f;
        float bh = 18.0f;
        DrawGouraudQuad(bx, by, bw, bh, 0xE0201010, 0xE0201010, 0xE0100808, 0xE0100808);
        DrawOutlineRect(bx, by, bw, bh, 0xFF887755);
        if (f7) DrawString(f7, 320, (int)(by + 4), tipText, 0xFFFFFFFF, 1);
    }
}

void MenuManager::RenderAudioTab()
{
    const float panelX = 100.0f, panelY = 46.0f, panelW = 440.0f, panelH = 380.0f;

    FFNFont *f7 = LoadFont("Univers7b.ffn");
    FFNFont *f8 = LoadFont("Univers8b.ffn");
    if (!f8) f8 = f7;

    static const char *s_sliderLabels[] = {
        "music", "sound effects", "engine volume", "speech volume", "ambient world sounds"
    };
    const int volVals[5] = { m_optVolMusic, m_optVolSfx, m_optVolEngine, m_optVolSpeech, m_optVolAmbient };

    for (int s = 0; s < 5; ++s) {
        float rowY = panelY + 14.0f + s * 24.0f;
        if (f8) DrawString(f8, (int)(panelX + 130.0f), (int)(rowY + 3), s_sliderLabels[s], 0xFFFFFFFF, 2);

        char valBuf[16];
        snprintf(valBuf, sizeof(valBuf), "%d %%", volVals[s]);
        DrawGouraudQuad(panelX + 138.0f, rowY, 44.0f, 14.0f,
                        0xFF880000, 0xFF880000, 0xFF440000, 0xFF440000);
        DrawOutlineRect(panelX + 138.0f, rowY, 44.0f, 14.0f, 0xFF300000);
        if (f7) DrawString(f7, (int)(panelX + 160.0f), (int)(rowY + 3), valBuf, 0xFFFFFFFF, 1);

        DrawGouraudQuad(panelX + 188.0f, rowY + 3.0f, 180.0f, 8.0f,
                        0xFF602020, 0xFF602020, 0xFF401010, 0xFF401010);
        DrawOutlineRect(panelX + 188.0f, rowY + 3.0f, 180.0f, 8.0f, 0xFF300000);

        float fillW = (float)volVals[s] / 100.0f * 178.0f;
        if (fillW > 0.0f) {
            DrawGouraudQuad(panelX + 189.0f, rowY + 4.0f, fillW, 6.0f,
                            0xFFFFCC00, 0xFFFFCC00, 0xFFCC8800, 0xFFCC8800);
        }
    }

    float rowY3D = panelY + 14.0f + 5 * 24.0f + 2.0f;
    if (f8) DrawString(f8, (int)(panelX + 130.0f), (int)(rowY3D + 3), "3D audio", 0xFFFFFFFF, 2);
    DrawGouraudQuad(panelX + 138.0f, rowY3D, 44.0f, 14.0f, 0xFF880000, 0xFF880000, 0xFF440000, 0xFF440000);
    DrawOutlineRect(panelX + 138.0f, rowY3D, 44.0f, 14.0f, 0xFF300000);
    if (f7) DrawString(f7, (int)(panelX + 160.0f), (int)(rowY3D + 3), m_opt3DAudio ? "on" : "off", 0xFFFFFFFF, 1);
    DrawDownArrow(panelX + 184.0f, rowY3D + 3.0f, 0xFF909090);

    float rowYAQ = rowY3D + 20.0f;
    if (f8) DrawString(f8, (int)(panelX + 130.0f), (int)(rowYAQ + 3), "audio quality", 0xFFFFFFFF, 2);
    static const char *s_quality[] = { "low", "medium", "high" };
    DrawGouraudQuad(panelX + 138.0f, rowYAQ, 44.0f, 14.0f, 0xFF880000, 0xFF880000, 0xFF440000, 0xFF440000);
    DrawOutlineRect(panelX + 138.0f, rowYAQ, 44.0f, 14.0f, 0xFF300000);
    if (f7) DrawString(f7, (int)(panelX + 160.0f), (int)(rowYAQ + 3), s_quality[m_optAudioQuality % 3], 0xFFFFFFFF, 1);
    DrawDownArrow(panelX + 184.0f, rowYAQ + 3.0f, 0xFF909090);

    // Music CD player widget at bottom
    float playerY = panelY + panelH - 105.0f;
    DrawGouraudQuad(panelX + 8.0f, playerY, panelW - 16.0f, 96.0f,
                    0xFF404040, 0xFF404040, 0xFF282828, 0xFF282828);
    DrawOutlineRect(panelX + 8.0f, playerY, panelW - 16.0f, 96.0f, 0xFF607050);

    static const char *s_playerRows[] = { "play list", "view", "options", "title" };
    for (int r = 0; r < 4; ++r) {
        float ry = playerY + 4.0f + r * 20.0f;
        DrawGouraudQuad(panelX + 10.0f, ry, 58.0f, 16.0f,
                        0xFF880000, 0xFF880000, 0xFF440000, 0xFF440000);
        if (f7) DrawString(f7, (int)(panelX + 39.0f), (int)(ry + 4), s_playerRows[r], 0xFFFFFFFF, 1);
        DrawDownArrow(panelX + 68.0f, ry + 6.0f, 0xFF909090);
    }

    DrawSolidRect(panelX + 80.0f, playerY + 4.0f, 160.0f, 36.0f, 0xFF000000);
    if (f8) {
        static const char *s_cdTracks[4] = {
            "01. Porsche Anthem", "02. Normandie Sunset", "03. Autobahn Drive", "04. Pit Lane Pulse"
        };
        const char *stText = Audio_IsMusicPlaying() ? "playing..." : ((m_cdPlayerState == 2) ? "paused." : "stopped.");
        float el = Audio_GetMusicElapsedSec();
        int mm = (int)el / 60;
        int ss_sec = (int)el % 60;
        char cdTime[32];
        snprintf(cdTime, sizeof(cdTime), "%02d:%02d", mm, ss_sec);
        DrawString(f8, (int)(panelX + 160.0f), (int)(playerY + 7), s_cdTracks[Audio_GetMusicTrack() & 3], 0xFF70EE80, 1);
        DrawString(f7, (int)(panelX + 160.0f), (int)(playerY + 23), stText, 0xFFCCCCCC, 1);
        DrawString(f7, (int)(panelX + 232.0f), (int)(playerY + 23), cdTime, 0xFFFFCC33, 2);
    }

    float ctlY = playerY + 42.0f;
    const char *ctlLabels[] = { "|<", ">", ">|", "=" };
    for (int c = 0; c < 4; ++c) {
        float cx2 = panelX + 82.0f + c * 36.0f;
        DrawGouraudQuad(cx2, ctlY, 28.0f, 14.0f, 0xFF880000, 0xFF880000, 0xFF440000, 0xFF440000);
        DrawOutlineRect(cx2, ctlY, 28.0f, 14.0f, 0xFF300000);
        if (f7) DrawString(f7, (int)(cx2 + 14.0f), (int)(ctlY + 3), ctlLabels[c], 0xFFFFFFFF, 1);
    }

    if (f7) {
        char timeBuf[64];
        snprintf(timeBuf, sizeof(timeBuf), "total time:  00:00m:s  track time: 3710:44 m:s");
        DrawString(f7, (int)(panelX + 10.0f), (int)(playerY + 80.0f), timeBuf, 0xFF909090, 0);
    }
}

void MenuManager::RenderControllersTab()
{
    FFNFont *f7 = LoadFont("Univers7b.ffn");
    FFNFont *f8 = LoadFont("Univers8b.ffn");
    if (!f8) f8 = f7;

    struct CtrlSubTab {
        float x, y, w, h;
        float stemX, stemY, stemW, stemH;
        int stringID;
        const char *fallback;
    };
    static const CtrlSubTab s_cTabs[5] = {
        { 326.0f,  47.0f, 162.0f, 18.0f, 326.0f,  65.0f, 1.0f, 35.0f, 11505, "game controls" },
        { 370.0f,  68.0f, 162.0f, 18.0f, 370.0f,  86.0f, 1.0f, 19.0f, 11507, "advanced controls" },
        { 413.0f,  89.0f, 162.0f, 18.0f, 413.0f, 107.0f, 1.0f, 11.0f, 11500, "force feedback" },
        { 456.0f, 110.0f, 152.0f, 18.0f, 456.0f, 128.0f, 1.0f, 15.0f, 11504, "predefined keys" },
        { 499.0f, 131.0f, 138.0f, 18.0f, 499.0f, 149.0f, 1.0f, 39.0f, 11501, "deadzone" },
    };

    for (int s = 0; s < 5; ++s) {
        const auto &st = s_cTabs[s];
        bool isSel = (m_optionsSubTab == s);
        bool isHov = (m_hoverOptionsSubTab == s);

        if (isSel) {
            DrawGouraudQuad(st.x, st.y, st.w, st.h, 0xFFCC2222, 0xFFCC2222, 0xFF880000, 0xFF880000);
            DrawSolidRect(st.x, st.y, st.w, 1.0f, 0xFFFF4444);
        } else if (isHov) {
            DrawGouraudQuad(st.x, st.y, st.w, st.h, 0xFFFFDD33, 0xFFFFDD33, 0xFFFF9900, 0xFFFF9900);
            DrawSolidRect(st.x, st.y, st.w, 1.0f, 0xFFFFFF88);
        } else {
            DrawGouraudQuad(st.x, st.y, st.w, st.h, 0xFF947D7B, 0xFF947D7B, 0xFF5A3431, 0xFF5A3431);
        }
        DrawOutlineRect(st.x, st.y, st.w, st.h, 0xFF000000);
        DrawSolidRect(st.stemX, st.stemY, st.stemW, st.stemH, 0xFF000000);

        uint32_t textCol = (isHov && !isSel) ? 0xFF000000 : 0xFFFFFFFF;
        if (f7) {
            DrawString(f7, (int)(st.x + st.w / 2.0f), (int)(st.y + 4), GetLocalizedString(st.stringID, st.fallback), textCol, 1);
        }
    }

    if (m_optionsSubTab == 0) {
        DrawGouraudQuad(154.0f, 150.0f, 180.0f, 18.0f, 0xFF880000, 0xFF880000, 0xFF440000, 0xFF440000);
        DrawOutlineRect(154.0f, 150.0f, 180.0f, 18.0f, 0xFF300000);
        if (f7) DrawString(f7, 244, 154, "default controller", 0xFFFFFFFF, 1);
        DrawDownArrow(322.0f, 155.0f, 0xFF909090);

        DrawGouraudQuad(344.0f, 150.0f, 140.0f, 18.0f, 0xFF880000, 0xFF880000, 0xFF440000, 0xFF440000);
        DrawOutlineRect(344.0f, 150.0f, 140.0f, 18.0f, 0xFF300000);
        if (f7) DrawString(f7, 414, 154, "reset defaults", 0xFFFFFFFF, 1);

        static const char *s_actions[10] = {
            "accelerate", "brake", "hand brake", "steer left", "steer right",
            "shift up", "shift down", "reset car", "in-car cameras", "look behind"
        };

        for (int r = 0; r < 10; ++r) {
            float ry = 180.0f + r * 19.0f;
            bool isRowHov = (m_hoverControllerRow == r);
            bool isRebinding = (m_rebindingRow == r);

            if (f8) DrawString(f8, 300, (int)(ry + 2), s_actions[r], 0xFFFFFFFF, 2);

            uint32_t btnBg1 = isRebinding ? 0xFFDD3322 : (isRowHov ? 0xFFFFBB00 : 0xFF880000);
            uint32_t btnBg2 = isRebinding ? 0xFF991100 : (isRowHov ? 0xFFCC8800 : 0xFF440000);
            uint32_t keyTextCol = (isRowHov && !isRebinding) ? 0xFF000000 : 0xFFFFFFFF;

            DrawGouraudQuad(310.0f, ry, 150.0f, 16.0f, btnBg1, btnBg1, btnBg2, btnBg2);
            DrawOutlineRect(310.0f, ry, 150.0f, 16.0f, 0xFF300000);
            const char *keyStr = isRebinding ? "press key..." : GetKeyDisplayName(m_keyBindings[r]);
            if (f7) DrawString(f7, 385, (int)(ry + 3), keyStr, keyTextCol, 1);
        }

        if (f8) {
            DrawString(f8, 320, 394, "Keyboard", 0xFFFFFFFF, 1);
        }
    } else {
        static const char *s_subTabTitles[5] = {
            "game controls", "advanced controls", "force feedback", "predefined keys", "deadzone"
        };
        if (f8) {
            char titleBuf[64];
            snprintf(titleBuf, sizeof(titleBuf), "%s", s_subTabTitles[m_optionsSubTab]);
            DrawString(f8, 320, 220, titleBuf, 0xFFFFFFFF, 1);
        }
    }
}

void MenuManager::RenderCamerasTab()
{
    FFNFont *f7 = LoadFont("Univers7b.ffn");
    FFNFont *f8 = LoadFont("Univers8b.ffn");
    if (!f8) f8 = f7;

    struct CamBtn {
        float x, y, w, h;
        int num;
    };
    static const CamBtn s_camBtns[4] = {
        { 281.0f, 144.0f, 36.0f, 15.0f, 1 },
        { 281.0f, 164.0f, 36.0f, 15.0f, 2 },
        { 324.0f, 144.0f, 36.0f, 15.0f, 3 },
        { 324.0f, 164.0f, 36.0f, 15.0f, 4 },
    };

    for (int i = 0; i < 4; ++i) {
        const auto &cb = s_camBtns[i];
        bool isSel = (m_selectedCamera == i);
        bool isHov = (m_hoverCamera == i);

        if (isSel) {
            DrawGouraudQuad(cb.x, cb.y, cb.w, cb.h, 0xFFFFCC00, 0xFFFFCC00, 0xFFCC8800, 0xFFCC8800);
        } else if (isHov) {
            DrawGouraudQuad(cb.x, cb.y, cb.w, cb.h, 0xFFFFEE66, 0xFFFFEE66, 0xFFFFBB00, 0xFFFFBB00);
        } else {
            DrawGouraudQuad(cb.x, cb.y, cb.w, cb.h, 0xFF880000, 0xFF880000, 0xFF440000, 0xFF440000);
        }
        DrawOutlineRect(cb.x, cb.y, cb.w, cb.h, 0xFF000000);

        char buf[8];
        snprintf(buf, sizeof(buf), "%d", cb.num);
        uint32_t textCol = (isSel || isHov) ? 0xFF000000 : 0xFFFFFFFF;
        if (f7) DrawString(f7, (int)(cb.x + cb.w / 2.0f), (int)(cb.y + 3), buf, textCol, 1);
    }

    struct CamPrev {
        float x, y;
        int shape;
        int num;
    };
    static const CamPrev s_camPreviews[4] = {
        { 192.0f, 188.0f, 0, 1 },
        { 324.0f, 188.0f, 1, 2 },
        { 192.0f, 289.0f, 2, 3 },
        { 324.0f, 289.0f, 3, 4 },
    };

    for (int i = 0; i < 4; ++i) {
        const auto &cp = s_camPreviews[i];
        bool isSel = (m_selectedCamera == i);

        int pw = 0, ph = 0;
        void *pTex = LoadTextureFSH("optart.fsh", cp.shape, &pw, &ph);
        if (pTex && pw > 0 && ph > 0) {
            DrawTexturedQuad(cp.x, cp.y, (float)pw, (float)ph, (THRASHTEXTURE*)pTex, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
        } else {
            DrawGouraudQuad(cp.x, cp.y, 127.0f, 96.0f, 0xFF404040, 0xFF404040, 0xFF202020, 0xFF202020);
        }

        uint32_t borderCol = isSel ? 0xFFFFCC00 : 0xFF000000;
        DrawOutlineRect(cp.x, cp.y, 127.0f, 96.0f, borderCol);
        if (isSel) {
            DrawOutlineRect(cp.x + 1.0f, cp.y + 1.0f, 125.0f, 94.0f, 0xFFFFCC00);
        }

        DrawSolidRect(cp.x + 4.0f, cp.y + 4.0f, 16.0f, 14.0f, isSel ? 0xFFFFCC00 : 0xFF880000);
        char buf[8];
        snprintf(buf, sizeof(buf), "%d", cp.num);
        if (f7) DrawString(f7, (int)(cp.x + 12.0f), (int)(cp.y + 5), buf, isSel ? 0xFF000000 : 0xFFFFFFFF, 1);
    }
}

void MenuManager::RenderGraphicsTab()
{
    FFNFont *f7 = LoadFont("Univers7b.ffn");
    FFNFont *f8 = LoadFont("Univers8b.ffn");
    if (!f8) f8 = f7;

    struct GrSubTab {
        float x, y, w, h;
        float stemX, stemY, stemW, stemH;
        int stringID;
        const char *fallback;
    };
    static const GrSubTab s_gTabs[2] = {
        { 152.0f, 47.0f, 162.0f, 18.0f, 314.0f, 65.0f, 1.0f, 35.0f, 13001, "settings" },
        { 110.0f, 68.0f, 162.0f, 18.0f, 272.0f, 86.0f, 1.0f, 17.0f, 13000, "advanced settings" },
    };

    for (int s = 0; s < 2; ++s) {
        const auto &st = s_gTabs[s];
        bool isSel = (m_optionsSubTab == s);
        bool isHov = (m_hoverOptionsSubTab == s);

        if (isSel) {
            DrawGouraudQuad(st.x, st.y, st.w, st.h, 0xFFCC2222, 0xFFCC2222, 0xFF880000, 0xFF880000);
            DrawSolidRect(st.x, st.y, st.w, 1.0f, 0xFFFF4444);
        } else if (isHov) {
            DrawGouraudQuad(st.x, st.y, st.w, st.h, 0xFFFFDD33, 0xFFFFDD33, 0xFFFF9900, 0xFFFF9900);
            DrawSolidRect(st.x, st.y, st.w, 1.0f, 0xFFFFFF88);
        } else {
            DrawGouraudQuad(st.x, st.y, st.w, st.h, 0xFF947D7B, 0xFF947D7B, 0xFF5A3431, 0xFF5A3431);
        }
        DrawOutlineRect(st.x, st.y, st.w, st.h, 0xFF000000);
        DrawSolidRect(st.stemX, st.stemY, st.stemW, st.stemH, 0xFF000000);

        uint32_t textCol = (isHov && !isSel) ? 0xFF000000 : 0xFFFFFFFF;
        if (f7) {
            DrawString(f7, (int)(st.x + st.w / 2.0f), (int)(st.y + 4), GetLocalizedString(st.stringID, st.fallback), textCol, 1);
        }
    }

    if (m_optionsSubTab == 0) {
        struct SettingRow {
            const char *label;
            const char *valueStr;
        };
        static const char *s_resNames[] = {
            "640x480x16", "800x600x16", "1024x768x16", "1280x1024x16", "640x480x32", "800x600x32", "1024x768x32"
        };
        static const char *s_quality3[] = { "low", "medium", "high" };
        static const char *s_onOff[] = { "off", "on" };

        SettingRow rows[6] = {
            { "screen size",             s_resNames[m_optScreenSize % 7] },
            { "wide screen",              s_onOff[m_optWideScreen % 2] },
            { "car detail",               s_quality3[m_optCarDetail % 3] },
            { "car lighting",             s_quality3[m_optCarLighting % 3] },
            { "world rendering quality",  s_quality3[m_optWorldQuality % 3] },
            { "view distance",            s_quality3[m_optViewDistance % 3] },
        };

        for (int r = 0; r < 6; ++r) {
            float ry = 160.0f + r * 28.0f;
            bool isRowHov = (m_hoverGraphicsRow == r);

            if (f8) DrawString(f8, 280, (int)(ry + 4), rows[r].label, 0xFFFFFFFF, 2);

            uint32_t bg1 = isRowHov ? 0xFFFFBB00 : 0xFF880000;
            uint32_t bg2 = isRowHov ? 0xFFCC8800 : 0xFF440000;
            DrawGouraudQuad(290.0f, ry, 170.0f, 20.0f, bg1, bg1, bg2, bg2);
            DrawOutlineRect(290.0f, ry, 170.0f, 20.0f, 0xFF300000);

            uint32_t textCol = isRowHov ? 0xFF000000 : 0xFFFFFFFF;
            if (f7) DrawString(f7, 365, (int)(ry + 5), rows[r].valueStr, textCol, 1);
            DrawDownArrow(445.0f, ry + 6.0f, isRowHov ? 0xFF000000 : 0xFF909090);
        }
    } else {
        static const char *s_hlStr[] = { "vertex", "projected" };
        static const char *s_onOff[] = { "off", "on" };
        static const char *s_skyStr[] = { "low", "normal", "high" };

        struct AdvRow {
            const char *label;
            const char *val;
        };
        AdvRow advRows[3] = {
            { "headlights",    s_hlStr[m_optHeadlights % 2] },
            { "lens flare",    s_onOff[m_optLensFlare % 2] },
            { "sky rendering", s_skyStr[m_optSkyRendering % 3] },
        };

        for (int r = 0; r < 3; ++r) {
            float ry = 160.0f + r * 30.0f;
            bool isRowHov = (m_hoverGraphicsRow == r);

            if (f8) DrawString(f8, 280, (int)(ry + 4), advRows[r].label, 0xFFFFFFFF, 2);

            uint32_t bg1 = isRowHov ? 0xFFFFBB00 : 0xFF880000;
            uint32_t bg2 = isRowHov ? 0xFFCC8800 : 0xFF440000;
            DrawGouraudQuad(290.0f, ry, 170.0f, 20.0f, bg1, bg1, bg2, bg2);
            DrawOutlineRect(290.0f, ry, 170.0f, 20.0f, 0xFF300000);

            uint32_t textCol = isRowHov ? 0xFF000000 : 0xFFFFFFFF;
            if (f7) DrawString(f7, 365, (int)(ry + 5), advRows[r].val, textCol, 1);
            DrawDownArrow(445.0f, ry + 6.0f, isRowHov ? 0xFF000000 : 0xFF909090);
        }

        float gammaY = 260.0f;
        if (f8) DrawString(f8, 280, (int)(gammaY + 4), "gamma correction", 0xFFFFFFFF, 2);

        char gBuf[16];
        snprintf(gBuf, sizeof(gBuf), "%d %%", m_optGamma);
        DrawGouraudQuad(290.0f, gammaY, 44.0f, 18.0f, 0xFF880000, 0xFF880000, 0xFF440000, 0xFF440000);
        DrawOutlineRect(290.0f, gammaY, 44.0f, 18.0f, 0xFF300000);
        if (f7) DrawString(f7, 312, (int)(gammaY + 4), gBuf, 0xFFFFFFFF, 1);

        DrawGouraudQuad(340.0f, gammaY + 4.0f, 120.0f, 10.0f, 0xFF602020, 0xFF602020, 0xFF401010, 0xFF401010);
        DrawOutlineRect(340.0f, gammaY + 4.0f, 120.0f, 10.0f, 0xFF300000);
        float fillW = (float)m_optGamma / 100.0f * 118.0f;
        if (fillW > 0.0f) {
            DrawGouraudQuad(341.0f, gammaY + 5.0f, fillW, 8.0f, 0xFFFFCC00, 0xFFFFCC00, 0xFFCC8800, 0xFFCC8800);
        }
    }
}

void MenuManager::RenderDisplayTab()
{
    FFNFont *f7 = LoadFont("Univers7b.ffn");
    FFNFont *f8 = LoadFont("Univers8b.ffn");
    if (!f8) f8 = f7;

    static const char *s_cfgStr[] = { "config 1", "config 2", "config 3" };
    static const char *s_meterStr[] = { "analog", "digital", "off" };
    static const char *s_unitsStr[] = { "km/h", "mph" };
    static const char *s_dmgStr[] = { "bar graph", "car icon", "off" };
    static const char *s_mapStr[] = { "rotating", "fixed", "off" };
    static const char *s_scaleStr[] = { "default", "close", "far" };
    static const char *s_onOff[] = { "off", "on" };
    static const char *s_oppStr[] = { "time", "distance", "off" };
    static const char *s_splitStr[] = { "record lap", "session best", "off" };
    static const char *s_transStr[] = { "off", "low", "high" };
    static const char *s_colStr[] = { "red", "blue", "green", "yellow", "white" };

    struct DispRowDef {
        const char *label;
        const char *val;
    };
    DispRowDef rows[14] = {
        { "screen layout",     s_cfgStr[m_optScreenLayout % 3] },
        { "speedometer",       s_meterStr[m_optSpeedometer % 3] },
        { "speed units",       s_unitsStr[m_optSpeedUnits % 2] },
        { "tachometer",        s_meterStr[m_optTachometer % 3] },
        { "damage display",    s_dmgStr[m_optDamageDisplay % 3] },
        { "map / radar",       s_mapStr[m_optMapRadar % 3] },
        { "map / radar scale", s_scaleStr[m_optMapScale % 3] },
        { "rear view mirror",  s_onOff[m_optRearViewMirror % 2] },
        { "opponent list",     s_oppStr[m_optOpponentList % 3] },
        { "split time",        s_splitStr[m_optSplitTime % 3] },
        { "translucency",      s_transStr[m_optTranslucency % 3] },
        { "hud color",         s_colStr[m_optHudColor % 5] },
        { "record time",       s_onOff[m_optRecordTime % 2] },
        { "gear",              s_onOff[m_optGear % 2] },
    };

    for (int r = 0; r < 14; ++r) {
        float ry = 158.0f + r * 18.0f;
        bool isRowHov = (m_hoverDisplayRow == r);

        if (f8) DrawString(f8, 190, (int)(ry + 2), rows[r].label, 0xFFFFFFFF, 2);

        uint32_t bg1 = isRowHov ? 0xFFFFBB00 : 0xFF880000;
        uint32_t bg2 = isRowHov ? 0xFFCC8800 : 0xFF440000;
        DrawGouraudQuad(195.0f, ry, 125.0f, 16.0f, bg1, bg1, bg2, bg2);
        DrawOutlineRect(195.0f, ry, 125.0f, 16.0f, 0xFF300000);

        uint32_t textCol = isRowHov ? 0xFF000000 : 0xFFFFFFFF;
        if (f7) DrawString(f7, 250, (int)(ry + 3), rows[r].val, textCol, 1);
        DrawDownArrow(308.0f, ry + 4.0f, isRowHov ? 0xFF000000 : 0xFF909090);
    }

    int hw = 0, hh = 0;
    void *hTex = LoadTextureFSH("hud.fsh", 0, &hw, &hh);
    const float hudX = 350.0f, hudY = 184.0f;
    if (hTex && hw > 0 && hh > 0) {
        DrawTexturedQuad(hudX, hudY, (float)hw, (float)hh, (THRASHTEXTURE*)hTex, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
    } else {
        DrawSolidRect(hudX, hudY, 240.0f, 180.0f, 0xFF202020);
    }
    DrawOutlineRect(hudX - 1.0f, hudY - 1.0f, 242.0f, 182.0f, 0xFF808080);
    DrawOutlineRect(hudX - 2.0f, hudY - 2.0f, 244.0f, 184.0f, 0xFF404040);
}

void MenuManager::RenderBottomBar()
{
    // 1. Black bottom bar rectangle (section 7: 0, 456, 640, 24)
    DrawSolidRect(0.0f, 456.0f, 640.0f, 24.0f, 0xFF000000);

    uint32_t ticks = Timer_GetTicksMs() * 60 / 1000;

    // 2. Back button (section 4: posx=5, posy=452, picoffy=6, BackButton.fsh)
    bool hoverBack = (m_mouseX >= 5 && m_mouseX <= 80 && m_mouseY >= 450 && m_mouseY <= 480);
    int backFrame = 0;
    if (hoverBack) {
        if (m_mouseDown) {
            backFrame = 10; // yellow mousedown arrow
        } else {
            backFrame = (int)((ticks * 10) / 64) % 10; // animated loop frames 0..9
        }
    }
    int bw = 0, bh = 0;
    void *backTex = LoadTextureFSH("BackButton.fsh", backFrame, &bw, &bh);
    if (backTex && bw > 0 && bh > 0) {
        DrawTexturedQuad(5.0f, 458.0f, (float)bw, (float)bh, (THRASHTEXTURE*)backTex, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
    }
    uint32_t colBack = hoverBack ? 0xFFFFBB00 : 0xFFFFFFFF;
    DrawString(LoadFont("Univers7b.ffn"), 29, 464, GetLocalizedString(10501, "back"), colBack, 0);

    // 3. Central "RACE" button (section 5: posx=330, posy=456, racebutton.fsh)
    bool hoverRace = (m_mouseX >= 320 && m_mouseX <= 385 && m_mouseY >= 450 && m_mouseY <= 480);
    int raceFrame = 0;
    if (m_state == SCREEN_QUICK_RACE) {
        if (hoverRace) {
            raceFrame = 30 + (int)((ticks * 30) / 64) % 30; // animated hover frames 30..59
        } else {
            raceFrame = (int)((ticks * 30) / 128) % 30; // animated idle frames 0..29
        }
    }
    int rw = 0, rh = 0;
    void *raceTex = (m_state == SCREEN_QUICK_RACE) ? LoadTextureFSH("racebutton.fsh", raceFrame, &rw, &rh) : nullptr;
    if (raceTex && rw > 0 && rh > 0) {
        DrawTexturedQuad(330.0f, 456.0f, (float)rw, (float)rh, (THRASHTEXTURE*)raceTex, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
    } else {
        uint32_t colRace;
        if (m_state == SCREEN_QUICK_RACE) {
            colRace = hoverRace ? 0xFFFFFFFF : 0xFFFFBB00;
        } else {
            colRace = hoverRace ? 0xFFFFBB00 : 0xFF846110;
        }
        DrawString(LoadFont("Univers8b.ffn"), 336, 464, "RACE", colRace, 0);
    }

    // 4. Options button (section 3: posx=440, posy=452, picoffy=6, BackButton.fsh)
    bool hoverOpt = (m_mouseX >= 435 && m_mouseX <= 535 && m_mouseY >= 450 && m_mouseY <= 480);
    int optFrame = 11;
    if (hoverOpt) {
        if (m_mouseDown) {
            optFrame = 31; // yellow mousedown sliders
        } else {
            optFrame = 11 + (int)((ticks * 20) / 128) % 20; // animated hover frames 11..30
        }
    }
    int ow = 0, oh = 0;
    void *optTex = LoadTextureFSH("BackButton.fsh", optFrame, &ow, &oh);
    if (optTex && ow > 0 && oh > 0) {
        DrawTexturedQuad(440.0f, 458.0f, (float)ow, (float)oh, (THRASHTEXTURE*)optTex, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
    }
    uint32_t colOpt = hoverOpt ? 0xFFFFBB00 : 0xFFFFFFFF;
    DrawString(LoadFont("Univers7b.ffn"), 469, 464, GetLocalizedString(10503, "options..."), colOpt, 0);

    // 5. Exit button (section 6: posx=635, posy=452, picoffy=6, align=1, BackButton.fsh)
    bool hoverExit = (m_mouseX >= 580 && m_mouseX <= 638 && m_mouseY >= 450 && m_mouseY <= 480);
    int exitFrame = 32;
    if (hoverExit) {
        if (m_mouseDown) {
            exitFrame = 52; // yellow mousedown 'X'
        } else {
            exitFrame = 32 + (int)((ticks * 20) / 128) % 20; // animated hover frames 32..51
        }
    }
    int ew = 0, eh = 0;
    void *exitTex = LoadTextureFSH("BackButton.fsh", exitFrame, &ew, &eh);
    if (exitTex && ew > 0 && eh > 0) {
        DrawTexturedQuad(585.0f, 458.0f, (float)ew, (float)eh, (THRASHTEXTURE*)exitTex, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
    }
    uint32_t colExit = hoverExit ? 0xFFFFBB00 : 0xFFFFFFFF;
    DrawString(LoadFont("Univers7b.ffn"), 612, 464, GetLocalizedString(10500, "exit"), colExit, 0);
}

void MenuManager::RenderCursor()
{
    int shapeIndex = 0;
    int hotX = 0, hotY = 0;

    if (m_state == SCREEN_QUICK_RACE) {
        if (m_colorDropdownOpen && m_mouseX >= 101 && m_mouseX <= 247 && m_mouseY >= 89 && m_mouseY <= 255) {
            shapeIndex = 9; // Eyedropper / pick tool from Pointer.fsh
            hotX = 1;
            hotY = 16;
        } else if (m_isDraggingCar) {
            shapeIndex = 28; // Grab glove from Pointer.fsh
            hotX = 14;
            hotY = 4;
        } else {
            int part = FEGarage3D_PickPart(m_mouseX, m_mouseY);
            if (part == 3) {
                shapeIndex = 8; // magP (magnifying glass with +) from Pointer.fsh
                hotX = 9;
                hotY = 9;
            } else if (part >= 1 && part <= 5) {
                shapeIndex = 22; // Blue racing glove pointer from Pointer.fsh
                hotX = 14;
                hotY = 4;
            }
        }
    }

    int pw = 0, ph = 0;
    void *ptrTex = LoadTextureFSH("Pointer.fsh", shapeIndex, &pw, &ph);
    if (ptrTex && pw > 0 && ph > 0) {
        DrawTexturedQuad((float)(m_mouseX - hotX), (float)(m_mouseY - hotY),
                         (float)pw, (float)ph, (THRASHTEXTURE*)ptrTex, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
    } else {
        DrawSolidRect((float)m_mouseX, (float)m_mouseY, 8.0f, 8.0f, 0xFFFFFFFF);
    }
}

static void DrawRotatedNeedle(float cx, float cy, float angleDeg, THRASHTEXTURE *tex, int nw, int nh)
{
    if (!tex) return;
    THRASH_settexture(tex);
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_DEFAULT);
    THRASH_setstate(THRASH_STATE_CULL, THRASH_CULL_NONE);
    THRASH_setstate(THRASH_STATE_DEPTHBUFFER, 0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(cx, cy, 0.0f);
    glRotatef(angleDeg, 0.0f, 0.0f, 1.0f);

    float pivotX = (float)nw * 0.5f;
    float pivotY = (float)nh - 12.0f;
    float x0 = -pivotX;
    float y0 = -pivotY;
    float x1 = x0 + (float)nw;
    float y1 = y0 + (float)nh;

    THRASHVERTEX v[4];
    v[0].x = x0; v[0].y = y0; v[0].z = 0.5f; v[0].w = 1.0f; v[0].color = 0xFFFFFFFF; v[0].specular = 0; v[0].u = 0.0f; v[0].v = 0.0f;
    v[1].x = x1; v[1].y = y0; v[1].z = 0.5f; v[1].w = 1.0f; v[1].color = 0xFFFFFFFF; v[1].specular = 0; v[1].u = 1.0f; v[1].v = 0.0f;
    v[2].x = x1; v[2].y = y1; v[2].z = 0.5f; v[2].w = 1.0f; v[2].color = 0xFFFFFFFF; v[2].specular = 0; v[1].u = 1.0f; v[2].v = 1.0f;
    v[3].x = x0; v[3].y = y1; v[3].z = 0.5f; v[3].w = 1.0f; v[3].color = 0xFFFFFFFF; v[3].specular = 0; v[0].u = 0.0f; v[3].v = 1.0f;
    THRASH_drawquad(&v[0], &v[1], &v[2], &v[3]);

    glPopMatrix();
}

void MenuManager::DrawTooltip(int x, int y, const char *text)
{
    if (!text || text[0] == '\0') return;
    FFNFont *f7 = LoadFont("Univers7b.ffn");
    int tw = GetStringWidth(f7, text);
    float bx, by, bw, bh;
    if (x < 0) {
        bx = 320.0f - (tw / 2.0f) - 12.0f;
    } else {
        bx = (float)x - (tw / 2.0f) - 12.0f;
        if (bx < 10.0f) bx = 10.0f;
        if (bx + tw + 24.0f > 630.0f) bx = 630.0f - tw - 24.0f;
    }
    by = (float)y;
    bw = (float)tw + 24.0f;
    bh = 18.0f;
    DrawGouraudQuad(bx, by, bw, bh, 0xE0201010, 0xE0201010, 0xE0100808, 0xE0100808);
    DrawOutlineRect(bx, by, bw, bh, 0xFF887755);
    if (f7) DrawString(f7, (int)(bx + bw * 0.5f), (int)(by + 4), text, 0xFFFFFFFF, 1);
}

void MenuManager::ApplyCollisionDamage(float impact)
{
    if (impact <= 0.0f) return;
    m_damageBody = std::min(1.0f, m_damageBody + impact * 0.22f);
    m_damageSteering = std::min(1.0f, m_damageSteering + impact * 0.35f);
    m_damageHandling = std::min(1.0f, m_damageHandling + impact * 0.25f);
    m_damageDrivetrain = std::min(1.0f, m_damageDrivetrain + impact * 0.08f);
    m_collisionImpact = 1.0f;
}

void MenuManager::RenderRaceLoadingScreen()
{
    uint32_t now = Timer_GetTicksMs();
    uint32_t elapsed = now - m_raceLoadingStartTick;
    m_raceLoadingProgress = (float)elapsed / 2200.0f;
    if (m_raceLoadingProgress > 1.0f) m_raceLoadingProgress = 1.0f;

    if (elapsed >= 2400) {
        SetState(SCREEN_IN_RACE);
        return;
    }

    // 1. Concentric dial rings background (FullOval.fsh / Loading.fsh shapes 30..44)
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 5; ++col) {
            int shapeIdx = 30 + row * 5 + col;
            int tw = 0, th = 0;
            void *ovalTex = LoadTextureFSH("FullOval.fsh", shapeIdx, &tw, &th);
            if (!ovalTex) ovalTex = LoadTextureFSH("Loading.fsh", shapeIdx, &tw, &th);
            if (ovalTex && tw > 0 && th > 0) {
                DrawTexturedQuad((float)(col * 128), (float)(96 + row * 128),
                                 (float)tw, (float)th, (THRASHTEXTURE*)ovalTex,
                                 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
            }
        }
    }

    // 2. Normandie Track Route Map from FEDATA/TrackArt/farmland.fsh (shape 0: farm, 291x176)
    int mw = 0, mh = 0;
    void *mapTex = LoadTextureFSH("FEDATA/TrackArt/farmland.fsh", 0, &mw, &mh);
    if (mapTex && mw > 0 && mh > 0) {
        DrawTexturedQuad(54.0f, 140.0f, 532.0f, 215.0f, (THRASHTEXTURE*)mapTex,
                         0.0f, 0.0f, 1.0f, 1.0f, 0xFFFF8800);
    }

    // 3. Finish checkered flag from FEDATA/TrackArt/farmland.fsh (shape 2: Fini, 16x16)
    int fw = 0, fh = 0;
    void *flagTex = LoadTextureFSH("FEDATA/TrackArt/farmland.fsh", 2, &fw, &fh);
    if (flagTex && fw > 0 && fh > 0) {
        DrawTexturedQuad(314.0f, 186.0f, 16.0f, 16.0f, (THRASHTEXTURE*)flagTex,
                         0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
    }

    // 4. Track Title Bar
    DrawGouraudQuad(256.0f, 76.0f, 128.0f, 24.0f, 0xDD181008, 0xDD181008, 0xDD080402, 0xDD080402);
    DrawOutlineRect(256.0f, 76.0f, 128.0f, 24.0f, 0xFF887755);

    int nw = 0, nh = 0;
    void *normTex = (m_quickRaceLocationIndex % 7 == 0) ? LoadTextureFSH("FEDATA/TrackArt/farmland.fsh", 1, &nw, &nh) : nullptr;
    if (normTex && nw > 0 && nh > 0) {
        DrawTexturedQuad((float)(320 - nw / 2), 82.0f, (float)nw, (float)nh,
                         (THRASHTEXTURE*)normTex, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
    } else {
        static const char *s_trackTitles[7] = {
            "NORMANDIE", "CORSICA", "PYRENEES", "AUTOBAHN", "COTE D'AZUR", "SCHWARZWALD", "ALPS"
        };
        const char *tTitle = s_trackTitles[m_quickRaceLocationIndex % 7];
        FFNFont *f10 = LoadFont("Univers10b.ffn");
        DrawString(f10, 320, 80, tTitle, 0xFFFFFFFF, 1);
    }

    // 5. Bottom "L O A D I N G" and animated progress bar
    FFNFont *f8 = LoadFont("Univers8b.ffn");
    DrawString(f8, 320, 450, "L  O  A  D  I  N  G", 0xFFCCCCCC, 1);

    DrawOutlineRect(228.0f, 466.0f, 184.0f, 8.0f, 0xFF665544);
    DrawSolidRect(229.0f, 467.0f, 182.0f, 6.0f, 0xFF140E0A);

    float fillW = 182.0f * m_raceLoadingProgress;
    if (fillW > 0.0f) {
        DrawGouraudQuad(229.0f, 467.0f, fillW, 3.0f,
                        0xFFFFEE66, 0xFFFFEE66, 0xFFFFCC33, 0xFFFFCC33);
        DrawGouraudQuad(229.0f, 470.0f, fillW, 3.0f,
                        0xFFEE9900, 0xFFEE9900, 0xFFCC6600, 0xFFCC6600);
    }
}

static void SetupLookAt(float eyeX, float eyeY, float eyeZ,
                        float targetX, float targetY, float targetZ,
                        float upX, float upY, float upZ)
{
    float fx = targetX - eyeX, fy = targetY - eyeY, fz = targetZ - eyeZ;
    float flen = sqrtf(fx * fx + fy * fy + fz * fz);
    if (flen < 1e-6f) return;
    fx /= flen; fy /= flen; fz /= flen;

    // s = f x up
    float sx = fy * upZ - fz * upY;
    float sy = fz * upX - fx * upZ;
    float sz = fx * upY - fy * upX;
    float slen = sqrtf(sx * sx + sy * sy + sz * sz);
    if (slen > 1e-6f) { sx /= slen; sy /= slen; sz /= slen; }

    // u = s x f
    float ux = sy * fz - sz * fy;
    float uy = sz * fx - sx * fz;
    float uz = sx * fy - sy * fx;

    float m[16] = {
        sx,   ux,  -fx,  0.0f,
        sy,   uy,  -fy,  0.0f,
        sz,   uz,  -fz,  0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };
    glMultMatrixf(m);
    glTranslatef(-eyeX, -eyeY, -eyeZ);
}

static void DrawHUDCountdownRing(float cx, float cy, float radius, float progress, uint32_t ringColor, uint32_t fillColor)
{
    const int segs = 48;
    // 1. Translucent pie/arc fill
    THRASH_settexture(nullptr);
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_DEFAULT);

    int fillSegs = (int)(segs * std::max(0.0f, std::min(1.0f, progress)));
    for (int i = 0; i < fillSegs; ++i) {
        float a0 = -0.5f * (float)M_PI + (float)i * 2.0f * (float)M_PI / (float)segs;
        float a1 = -0.5f * (float)M_PI + (float)(i + 1) * 2.0f * (float)M_PI / (float)segs;
        float x0 = cx + cosf(a0) * (radius - 2.5f);
        float y0 = cy + sinf(a0) * (radius - 2.5f);
        float x1 = cx + cosf(a1) * (radius - 2.5f);
        float y1 = cy + sinf(a1) * (radius - 2.5f);

        THRASHVERTEX tri[3];
        tri[0].x = cx; tri[0].y = cy; tri[0].z = 0.5f; tri[0].w = 1.0f; tri[0].color = fillColor; tri[0].specular = 0; tri[0].u = 0; tri[0].v = 0;
        tri[1].x = x0; tri[1].y = y0; tri[1].z = 0.5f; tri[1].w = 1.0f; tri[1].color = fillColor; tri[1].specular = 0; tri[1].u = 1; tri[1].v = 0;
        tri[2].x = x1; tri[2].y = y1; tri[2].z = 0.5f; tri[2].w = 1.0f; tri[2].color = fillColor; tri[2].specular = 0; tri[2].u = 1; tri[2].v = 1;
        THRASH_drawtri(&tri[0], &tri[1], &tri[2]);
    }

    // 2. Outer ring border (2.5px thickness)
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_NONE);
    for (int i = 0; i < segs; ++i) {
        float a0 = (float)i * 2.0f * (float)M_PI / (float)segs;
        float a1 = (float)(i + 1) * 2.0f * (float)M_PI / (float)segs;
        float rOut = radius;
        float rIn = radius - 2.5f;

        float x0_out = cx + cosf(a0) * rOut, y0_out = cy + sinf(a0) * rOut;
        float x1_out = cx + cosf(a1) * rOut, y1_out = cy + sinf(a1) * rOut;
        float x0_in  = cx + cosf(a0) * rIn,  y0_in  = cy + sinf(a0) * rIn;
        float x1_in  = cx + cosf(a1) * rIn,  y1_in  = cy + sinf(a1) * rIn;

        THRASHVERTEX q[4];
        q[0].x = x0_in;  q[0].y = y0_in;  q[0].z = 0.5f; q[0].w = 1.0f; q[0].color = ringColor; q[0].specular = 0; q[0].u = 0; q[0].v = 0;
        q[1].x = x0_out; q[1].y = y0_out; q[1].z = 0.5f; q[1].w = 1.0f; q[1].color = ringColor; q[1].specular = 0; q[1].u = 1; q[1].v = 0;
        q[2].x = x1_out; q[2].y = y1_out; q[2].z = 0.5f; q[2].w = 1.0f; q[2].color = ringColor; q[2].specular = 0; q[2].u = 1; q[2].v = 1;
        q[3].x = x1_in;  q[3].y = y1_in;  q[3].z = 0.5f; q[3].w = 1.0f; q[3].color = ringColor; q[3].specular = 0; q[3].u = 0; q[3].v = 1;
        THRASH_drawquad(&q[0], &q[1], &q[2], &q[3]);
    }
}

void MenuManager::RenderInRaceHUD()
{
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0.0, 640.0, 480.0, 0.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    FFNFont *f7 = LoadFont("Univers7b.ffn");
    FFNFont *f8 = LoadFont("Univers8b.ffn");
    if (!f8) f8 = f7;

    static const uint32_t s_hudAccent[5] = {
        0xFFE02020, 0xFF4090FF, 0xFF30D040, 0xFFFFD020, 0xFFFFFFFF
    };
    uint32_t hudAccent = s_hudAccent[m_optHudColor % 5];

    // Shadowed HUD string helper keeps digits crisp against sunset sky & orange autumn foliage
    auto DrawHUDString = [this](FFNFont *fnt, int sx, int sy, const char *txt, uint32_t col, int aln) {
        if (!txt || !txt[0]) return;
        uint32_t alphaMask = col & 0xFF000000u;
        DrawString(fnt, sx + 1, sy + 1, txt, alphaMask | 0x00080808u, aln);
        DrawString(fnt, sx, sy, txt, col, aln);
    };

    // 1. Damage Display (Top-Left, honoring m_optDamageDisplay: 0=bar graph, 1=car icon, 2=off)
    if (m_optDamageDisplay == 0) {
        DrawSolidRect(3.0f, 2.0f, 122.0f, 96.0f, 0x48080A10);
        static const char *s_damageLabels[4] = { "drivetrain", "steering", "body", "handling" };
        float damageVals[4] = { m_damageDrivetrain, m_damageSteering, m_damageBody, m_damageHandling };

        for (int d = 0; d < 4; ++d) {
            int ty = 4 + d * 20; // 4, 24, 44, 64
            DrawHUDString(f7, 7, ty, s_damageLabels[d], 0xFFFFFFFF, 0);

            float bx = 7.0f;
            float by = (float)(ty + 14); // 18, 38, 58, 78
            float bw = 114.0f;
            float bh = 2.0f;

            DrawSolidRect(bx, by, bw, bh, 0xFF201010);
            DrawSolidRect(bx, by, bw, bh, 0xFF8D7F0C);

            float dmg = std::max(0.0f, std::min(1.0f, damageVals[d]));
            if (dmg > 0.005f) {
                DrawSolidRect(bx, by, bw * dmg, bh, 0xFFD6050F);
            }
        }
        DrawHUDString(f7, 7, 84, "damage", 0xFFFFFFFF, 0);
    } else if (m_optDamageDisplay == 1) {
        int dw = 0, dh = 0;
        void *carBodyTex = LoadTextureFSH("GameData/DashHud/car.fsh", 6, &dw, &dh);
        DrawSolidRect(8.0f, 6.0f, 64.0f, 84.0f, 0x70101010);
        DrawOutlineRect(8.0f, 6.0f, 64.0f, 84.0f, 0x80AAAAAA);
        float avgDmg = (m_damageBody + m_damageDrivetrain + m_damageSteering + m_damageHandling) * 0.25f;
        uint32_t iconTint = (avgDmg < 0.2f) ? 0xFF44DD44 : ((avgDmg < 0.55f) ? 0xFFFFCC22 : 0xFFEE2222);
        if (carBodyTex && dw > 0 && dh > 0) {
            DrawTexturedQuad(16.0f, 10.0f, 48.0f, 70.0f, (THRASHTEXTURE*)carBodyTex, 0.0f, 0.0f, 1.0f, 1.0f, iconTint);
        } else {
            DrawSolidRect(26.0f, 16.0f, 28.0f, 56.0f, iconTint);
        }
        DrawHUDString(f7, 14, 78, "damage", 0xFFFFFFFF, 0);
    }

    // 2. Timers, Record, Lap Counter & Leaderboard (Top-Right)
    int oppCount = std::min(m_quickRaceOpponentsCount, 7);
    int totalCars = oppCount + 1;
    int topRightBgH = std::max((m_optRecordTime == 1 ? 88 : 64), (m_optOpponentList != 2 ? (4 + totalCars * 13 + 22) : 90));
    DrawSolidRect(435.0f, 2.0f, 202.0f, (float)topRightBgH, 0x58080A10);

    int timeTopY = 4;
    if (m_optRecordTime == 1) {
        char recBuf[32];
        if (m_bestLapTime > 0.0f) {
            FormatRaceTimeStr(m_bestLapTime, recBuf, sizeof(recBuf));
            DrawHUDString(f8, 440, timeTopY, recBuf, hudAccent, 0);
            DrawHUDString(f7, 440, timeTopY + 12, "best lap", 0xFFFFFFFF, 0);
        } else {
            DrawHUDString(f8, 440, timeTopY, "03:09.00", hudAccent, 0);
            DrawHUDString(f7, 440, timeTopY + 12, "record", 0xFFFFFFFF, 0);
        }
        timeTopY += 24;
    }

    char timeBuf[32];
    FormatRaceTimeStr(m_inRaceTime, timeBuf, sizeof(timeBuf));
    DrawHUDString(f8, 440, timeTopY, timeBuf, hudAccent, 0);
    DrawHUDString(f7, 440, timeTopY + 12, "time", 0xFFFFFFFF, 0);

    // Current Lap / Total Laps indicator
    char lapBuf[32];
    snprintf(lapBuf, sizeof(lapBuf), "%d|%d", std::min(m_playerLap, m_raceTotalLaps), m_raceTotalLaps);
    DrawHUDString(f8, 440, timeTopY + 24, lapBuf, hudAccent, 0);
    DrawHUDString(f7, 440, timeTopY + 36, "lap", 0xFFFFFFFF, 0);

    if (m_splitDisplayTimer > 0.0f && m_lastLapTime > 0.0f) {
        char splitBanner[64], lapT[32];
        FormatRaceTimeStr(m_lastLapTime, lapT, sizeof(lapT));
        snprintf(splitBanner, sizeof(splitBanner), "LAP TIME  %s", lapT);
        DrawSolidRect(220.0f, 52.0f, 200.0f, 18.0f, 0xB0101010);
        DrawOutlineRect(220.0f, 52.0f, 200.0f, 18.0f, hudAccent);
        DrawHUDString(f7, 320, 56, splitBanner, 0xFFFFEE44, 1);
    }

    if (m_carResetCooldown > 0.0f) {
        DrawSolidRect(260.0f, 76.0f, 120.0f, 16.0f, 0xB0201000);
        DrawHUDString(f7, 320, 79, "RESET TO TRACK", 0xFFFFCC33, 1);
    }

    // Optional Rear-View Mirror in non-Chase views
    if (m_optRearViewMirror == 1 && m_cameraMode != 0) {
        DrawSolidRect(256.0f, 8.0f, 128.0f, 22.0f, 0x90182230);
        DrawOutlineRect(256.0f, 8.0f, 128.0f, 22.0f, 0xFFC0C0C0);
        for (int i = 0; i < oppCount; ++i) {
            float behind = m_playerCarZ - m_opponents[i].trackDist;
            if (behind > 0.0f && behind < 120.0f) {
                float mx = 320.0f + m_opponents[i].lateralOffset * 44.0f;
                float my = 18.0f - (behind / 120.0f) * 8.0f;
                DrawSolidRect(mx - 3.0f, my - 2.0f, 6.0f, 4.0f, m_opponents[i].color);
            }
        }
    }

    // Leaderboard (x=508): dynamic 8 rows sorted by current rank
    if (m_optOpponentList != 2) {
        struct DisplayRow {
            const char *name;
            uint32_t color;
            bool isPlayer;
            float splitDiff;
            float trackDist;
        };
        std::vector<DisplayRow> rows(totalCars);

        const char *playerName = (m_selectedProfile >= 0 && m_selectedProfile < (int)m_profiles.size())
                                 ? m_profiles[m_selectedProfile].name.c_str() : "gg";
        uint32_t playerColor = GetCurrentCarColor();

        for (int r = 0; r < totalCars; ++r) {
            int rank = r + 1;
            if (m_playerRank == rank) {
                rows[r] = { playerName, playerColor, true, 0.0f, m_playerCarZ };
            } else {
                for (int i = 0; i < oppCount; ++i) {
                    if (m_opponents[i].currentRank == rank) {
                        rows[r] = { m_opponents[i].name, m_opponents[i].color, false, m_opponents[i].splitDiff, m_opponents[i].trackDist };
                        break;
                    }
                }
            }
        }

        for (int i = 0; i < totalCars; ++i) {
            int ly = 4 + i * 13;
            DrawSolidRect(508.0f, (float)(ly + 2), 7.0f, 6.0f, rows[i].color);
            DrawOutlineRect(508.0f, (float)(ly + 2), 7.0f, 6.0f, 0xFF000000);

            DrawHUDString(f7, 519, ly, rows[i].name, 0xFFFFFFFF, 0);

            char splitBuf[32];
            if (rows[i].isPlayer) {
                snprintf(splitBuf, sizeof(splitBuf), "-----");
            } else if (m_optOpponentList == 1) {
                int distM = (int)(rows[i].trackDist - m_playerCarZ);
                snprintf(splitBuf, sizeof(splitBuf), "%+dm", distM);
            } else if (rows[i].splitDiff >= 0.0f) {
                FormatRaceTimeStr(rows[i].splitDiff, splitBuf, sizeof(splitBuf), false);
            } else {
                FormatRaceTimeStr(-rows[i].splitDiff, splitBuf, sizeof(splitBuf), true);
            }
            DrawHUDString(f7, 575, ly, splitBuf, hudAccent, 0);
        }
    }

    // Position indicator below leaderboard rows
    int posY = (m_optOpponentList != 2) ? (4 + totalCars * 13 + 3) : 68;
    DrawHUDString(f7, 508, posY, "position", 0xFFFFFFFF, 0);
    char rankBuf[16], totalBuf[16];
    snprintf(rankBuf, sizeof(rankBuf), "%d", m_playerRank);
    snprintf(totalBuf, sizeof(totalBuf), "|%d", totalCars);
    DrawHUDString(f8, 580, posY, rankBuf, hudAccent, 0);
    DrawHUDString(f8, 580 + GetStringWidth(f8, rankBuf), posY, totalBuf, 0xFFFFFFFF, 0);

    // 3. Radar Mini-Map (Bottom-Left, honoring m_optMapRadar: 0=rotating, 1=fixed, 2=off & m_optMapScale)
    if (m_optMapRadar != 2) {
        float rx = 0.0f, ry = 355.0f, rw = 125.0f, rh = 125.0f;
        DrawSolidRect(rx, ry, rw, rh, 0x80081018);

        for (float gx = 20.0f; gx <= 120.0f; gx += 20.0f) {
            DrawSolidRect(rx + gx, ry, 1.0f, rh, 0x35A0C0E0);
        }
        for (float gy = 360.0f; gy <= 460.0f; gy += 20.0f) {
            DrawSolidRect(rx, gy, rw, 1.0f, 0x35A0C0E0);
        }

        float trackLen = NormandieTrack3D_GetTotalLength();
        if (trackLen < 100.0f) trackLen = 12000.0f;
        float pDist = fmodf(std::max(0.0f, m_playerCarZ), trackLen);

        float pPos[3] = {0}, pTan[3] = {0, 0, 1}, pUp[3] = {0, 1, 0}, pRgt[3] = {1, 0, 0};
        NormandieTrack3D_GetPointEx(pDist, pPos, pTan, pUp, pRgt, nullptr, nullptr, nullptr, nullptr);
        float pxWorld = pPos[0] + pRgt[0] * m_playerCarX;
        float pzWorld = pPos[2] + pRgt[2] * m_playerCarX;
        float tanLenXZ = sqrtf(pTan[0] * pTan[0] + pTan[2] * pTan[2]);
        float fx = (tanLenXZ > 1e-4f) ? (pTan[0] / tanLenXZ) : 0.0f;
        float fz = (tanLenXZ > 1e-4f) ? (pTan[2] / tanLenXZ) : 1.0f;
        float rxVec = -fz, rzVec = fx; // perpendicular in XZ aligned with screen right

        // Collect real 70-waypoint Normandie route geometry
        int wpCount = NormandieTrack3D_GetWaypointCount();
        std::vector<float> wpX, wpZ;
        wpX.reserve(wpCount);
        wpZ.reserve(wpCount);
        float minX = 1e9f, maxX = -1e9f, minZ = 1e9f, maxZ = -1e9f;
        for (int w = 0; w < wpCount; ++w) {
            float wx = 0, wy = 0, wz = 0;
            if (NormandieTrack3D_GetWaypointPos(w, &wx, &wy, &wz, nullptr)) {
                wpX.push_back(wx);
                wpZ.push_back(wz);
                minX = std::min(minX, wx); maxX = std::max(maxX, wx);
                minZ = std::min(minZ, wz); maxZ = std::max(maxZ, wz);
            }
        }

        float rotScale = (m_optMapScale == 1) ? 0.22f : ((m_optMapScale == 2) ? 0.075f : 0.135f);
        float span = std::max(10.0f, std::max(maxX - minX, maxZ - minZ));
        float fixedScale = 102.0f / span;
        float midX = 0.5f * (minX + maxX);
        float midZ = 0.5f * (minZ + maxZ);

        auto worldToRadar = [&](float wx, float wz, float &sx, float &sy) {
            if (m_optMapRadar == 0) {
                float dx = wx - pxWorld;
                float dz = wz - pzWorld;
                float rProj = dx * rxVec + dz * rzVec;
                float fProj = dx * fx + dz * fz;
                sx = rx + rw * 0.5f + rProj * rotScale;
                sy = ry + rh * 0.5f - fProj * rotScale;
            } else {
                sx = rx + rw * 0.5f + (wx - midX) * fixedScale;
                sy = ry + rh * 0.5f + (wz - midZ) * fixedScale;
            }
        };

        auto drawClippedSeg = [&](float x1, float y1, float x2, float y2, uint32_t col) {
            if (std::max(x1, x2) < rx || std::min(x1, x2) > rx + rw ||
                std::max(y1, y2) < ry || std::min(y1, y2) > ry + rh) {
                return;
            }
            float dx = x2 - x1;
            float dy = y2 - y1;
            float dist = sqrtf(dx * dx + dy * dy);
            int steps = std::min(160, std::max(1, (int)(dist / 1.5f)));
            for (int k = 0; k <= steps; ++k) {
                float t = (float)k / (float)steps;
                float sx = x1 + dx * t;
                float sy = y1 + dy * t;
                if (sx >= rx + 1.0f && sx <= rx + rw - 3.0f &&
                    sy >= ry + 1.0f && sy <= ry + rh - 3.0f) {
                    DrawSolidRect(sx, sy, 2.0f, 2.0f, col);
                }
            }
        };

        for (size_t s = 0; s + 1 < wpX.size(); ++s) {
            float x0, y0, x1, y1;
            worldToRadar(wpX[s], wpZ[s], x0, y0);
            worldToRadar(wpX[s + 1], wpZ[s + 1], x1, y1);
            drawClippedSeg(x0, y0, x1, y1, 0xFFE0E0E0);
        }

        // Start & Finish endpoint pins when inside radar viewport
        if (!wpX.empty()) {
            float sx, sy, fxPt, fyPt;
            worldToRadar(wpX.front(), wpZ.front(), sx, sy);
            if (sx >= rx + 2.0f && sx <= rx + rw - 4.0f && sy >= ry + 2.0f && sy <= ry + rh - 4.0f) {
                DrawSolidRect(sx - 2.0f, sy - 2.0f, 5.0f, 5.0f, 0xFF22DD44);
            }
            worldToRadar(wpX.back(), wpZ.back(), fxPt, fyPt);
            if (fxPt >= rx + 2.0f && fxPt <= rx + rw - 4.0f && fyPt >= ry + 2.0f && fyPt <= ry + rh - 4.0f) {
                DrawSolidRect(fxPt - 2.0f, fyPt - 2.0f, 5.0f, 5.0f, 0xFFFFCC22);
            }
        }

        auto drawRadarCar = [&](float cx, float cy, float angle, uint32_t bodyCol) {
            if (cx < rx + 2.0f || cx > rx + rw - 2.0f || cy < ry + 2.0f || cy > ry + rh - 2.0f) {
                return;
            }
            float cosA = cosf(angle);
            float sinA = sinf(angle);
            auto rotPt = [&](float lx, float ly, float &gx, float &gy) {
                gx = cx + (lx * cosA - ly * sinA);
                gy = cy + (lx * sinA + ly * cosA);
            };
            float wx, wy;
            rotPt(-3.5f, -3.0f, wx, wy); DrawSolidRect(wx - 1.0f, wy - 1.0f, 2.0f, 2.0f, 0xFF111111);
            rotPt( 3.5f, -3.0f, wx, wy); DrawSolidRect(wx - 1.0f, wy - 1.0f, 2.0f, 2.0f, 0xFF111111);
            rotPt(-3.5f,  3.0f, wx, wy); DrawSolidRect(wx - 1.0f, wy - 1.0f, 2.0f, 2.0f, 0xFF111111);
            rotPt( 3.5f,  3.0f, wx, wy); DrawSolidRect(wx - 1.0f, wy - 1.0f, 2.0f, 2.0f, 0xFF111111);

            for (float by = -1.5f; by <= 1.5f; by += 1.0f) {
                for (float bx = -4.0f; bx <= 4.0f; bx += 1.0f) {
                    float px, py;
                    rotPt(bx, by, px, py);
                    DrawSolidRect(px, py, 1.5f, 1.5f, bodyCol);
                }
            }
            for (float by = -1.0f; by <= 1.0f; by += 1.0f) {
                for (float bx = -2.0f; bx <= 1.5f; bx += 1.0f) {
                    float px, py;
                    rotPt(bx, by, px, py);
                    DrawSolidRect(px, py, 1.2f, 1.2f, 0xFF181818);
                }
            }
        };

        for (int i = 0; i < oppCount; ++i) {
            float oDist = fmodf(std::max(0.0f, m_opponents[i].trackDist), trackLen);
            float oPos[3], oTan[3], oUp[3], oRgt[3];
            if (NormandieTrack3D_GetPointEx(oDist, oPos, oTan, oUp, oRgt, nullptr, nullptr, nullptr, nullptr)) {
                float oxW = oPos[0] + oRgt[0] * (m_opponents[i].lateralOffset * 4.6f);
                float ozW = oPos[2] + oRgt[2] * (m_opponents[i].lateralOffset * 4.6f);
                float osx, osy, osx2, osy2;
                worldToRadar(oxW, ozW, osx, osy);
                worldToRadar(oxW + oTan[0] * 10.0f, ozW + oTan[2] * 10.0f, osx2, osy2);
                drawRadarCar(osx, osy, atan2f(osy2 - osy, osx2 - osx), m_opponents[i].color);
            }
        }

        uint32_t playerColor = GetCurrentCarColor();
        float psx, psy, pAngle;
        if (m_optMapRadar == 0) {
            psx = rx + rw * 0.5f;
            psy = ry + rh * 0.5f;
            pAngle = -0.5f * (float)M_PI + m_playerCarSteer * 0.35f;
        } else {
            float psx2, psy2;
            worldToRadar(pxWorld, pzWorld, psx, psy);
            worldToRadar(pxWorld + fx * 10.0f, pzWorld + fz * 10.0f, psx2, psy2);
            pAngle = atan2f(psy2 - psy, psx2 - psx) + m_playerCarSteer * 0.35f;
        }
        drawRadarCar(psx, psy, pAngle, playerColor);
    }

    // 4. Speedometer / Tachometer / Gear (Bottom-Right, honoring Display options)
    bool useMph = (m_optSpeedUnits == 1);
    float speedDisp = fabsf(m_playerCarSpeed) * (useMph ? 0.621371f : 1.0f);
    float speedDialMax = useMph ? 200.0f : 300.0f;

    int nw = 0, nh = 0;
    void *needleTex = LoadTextureFSH("GameData/DashHud/needle.fsh", 2, &nw, &nh);
    int cw = 0, ch = 0;
    void *centTex = LoadTextureFSH("GameData/DashHud/needle.fsh", 5, &cw, &ch);

    if (m_optSpeedometer == 0) {
        int sw = 0, sh = 0;
        const char *spdPath = useMph ? "GameData/DashHud/speedM.fsh" : "GameData/DashHud/speedK.fsh";
        void *speedTex = LoadTextureFSH(spdPath, 4, &sw, &sh);
        if (speedTex && sw > 0 && sh > 0) {
            DrawTexturedQuad(394.0f, 352.0f, 128.0f, 128.0f, (THRASHTEXTURE*)speedTex,
                             0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
        }
        float speedAngle = -135.0f + (speedDisp / speedDialMax) * 270.0f;
        if (needleTex) {
            DrawRotatedNeedle(458.0f, 416.0f, speedAngle, (THRASHTEXTURE*)needleTex, nw, nh);
        }
        if (centTex) {
            DrawTexturedQuad(448.0f, 406.0f, 20.0f, 20.0f, (THRASHTEXTURE*)centTex,
                             0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
        }
    } else if (m_optSpeedometer == 1) {
        char spdBuf[32];
        snprintf(spdBuf, sizeof(spdBuf), "%.0f %s", speedDisp, useMph ? "MPH" : "KM/H");
        DrawSolidRect(410.0f, 418.0f, 98.0f, 26.0f, 0x90101010);
        DrawOutlineRect(410.0f, 418.0f, 98.0f, 26.0f, hudAccent);
        DrawString(f8, 459, 424, spdBuf, 0xFFFFFFFF, 1);
    }

    if (m_optTachometer == 0) {
        int tw = 0, th = 0;
        void *tachTex = LoadTextureFSH("GameData/DashHud/tach.fsh", 7, &tw, &th);
        if (tachTex && tw > 0 && th > 0) {
            DrawTexturedQuad(514.0f, 302.0f, 128.0f, 128.0f, (THRASHTEXTURE*)tachTex,
                             0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
        }
        float rpmAngle = -135.0f + (m_playerCarRPM / 8000.0f) * 270.0f;
        if (needleTex) {
            DrawRotatedNeedle(578.0f, 366.0f, rpmAngle, (THRASHTEXTURE*)needleTex, nw, nh);
        }
        if (centTex) {
            DrawTexturedQuad(568.0f, 356.0f, 20.0f, 20.0f, (THRASHTEXTURE*)centTex,
                             0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
        }
    } else if (m_optTachometer == 1) {
        char rpmBuf[32];
        snprintf(rpmBuf, sizeof(rpmBuf), "%.0f RPM", m_playerCarRPM);
        DrawSolidRect(528.0f, 368.0f, 96.0f, 24.0f, 0x90101010);
        DrawOutlineRect(528.0f, 368.0f, 96.0f, 24.0f, hudAccent);
        DrawString(f7, 576, 374, rpmBuf, 0xFFFFCC33, 1);
    }

    if (m_optGear == 1) {
        char gearBuf[8];
        if (m_playerCarGear == 0) {
            snprintf(gearBuf, sizeof(gearBuf), "R");
        } else {
            snprintf(gearBuf, sizeof(gearBuf), "%d", m_playerCarGear);
        }
        DrawString(f8, 595, 420, gearBuf, hudAccent, 0);
        DrawString(f7, 575, 442, m_raceManualTrans ? "gear (M)" : "gear", 0xFFFFFFFF, 0);
    }

    // 5. Authentic Corner-Bracketed Wrong Way Warning (Center 320, 246)
    if (m_wrongWayActive && !m_raceFinished) {
        if (fmodf(m_inRaceTime * 3.5f, 1.0f) < 0.65f) {
            DrawCornerBrackets(320.0f, 246.0f, 86.0f, 20.0f, 5.0f, 0xFFFFB800);
            DrawString(f8, 320, 240, "WRONG WAY", 0xFFFFB800, 1);
        }
    }

    // 5b. Checkered Flag Finish Banner before Summary transition
    if (m_raceFinished) {
        int fw = 0, fh = 0;
        void *finTex = LoadTextureFSH("GameData/DashHud/congrats1.fsh", 0, &fw, &fh);
        if (finTex && fw > 0 && fh > 0) {
            DrawTexturedQuad(210.0f, 128.0f, 220.0f, 70.0f, (THRASHTEXTURE*)finTex,
                             0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF);
        }
        DrawSolidRect(190.0f, 204.0f, 260.0f, 52.0f, 0xC8100C08);
        DrawOutlineRect(190.0f, 204.0f, 260.0f, 52.0f, 0xFFFFCC33);
        char finHeadline[64], finSub[64];
        snprintf(finHeadline, sizeof(finHeadline), "FINISH %d%s", m_playerRank, GetRankSuffix(m_playerRank));
        FormatRaceTimeStr(m_inRaceTime, finSub, sizeof(finSub));
        DrawString(f8, 320, 214, finHeadline, 0xFFFFEE55, 1);
        DrawString(f7, 320, 234, finSub, 0xFFFFFFFF, 1);
    }

    // 6. Starting Countdown Overlay (0x00418102 HUD_DrawCountdown authentic circular ring)
    if (m_raceCountdownActive) {
        FFNFont *fBig = LoadFont("Univers24b.ffn");
        if (!fBig) fBig = LoadFont("Univers20b.ffn");
        if (!fBig) fBig = f8;

        if (m_raceCountdownDigit > 0) {
            float timerInDigit = fmodf(std::max(0.0f, m_raceCountdownTimer), 1.0f);
            float progress = 1.0f - timerInDigit;
            DrawHUDCountdownRing(320.0f, 220.0f, 56.0f, progress, 0xFFFFCC00, 0x45FFCC00);

            char cdBuf[8];
            snprintf(cdBuf, sizeof(cdBuf), "%d", m_raceCountdownDigit);
            DrawString(fBig, 320, 206, cdBuf, 0xFFFFEE33, 1);
        } else if (m_raceCountdownDigit == 0) {
            float progress = std::max(0.0f, std::min(1.0f, m_raceCountdownTimer));
            DrawHUDCountdownRing(320.0f, 220.0f, 56.0f, progress, 0xFF33FF33, 0x5033FF33);

            DrawString(fBig, 320, 206, "GO!", 0xFF44FF44, 1);
        }
    }

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void MenuManager::RenderInRaceScreen(float dt)
{
    if (dt < 0.0f) dt = 0.016f;
    if (dt > 0.1f) dt = 0.1f;

    UpdateRaceGameplay(dt);
    if (m_state != SCREEN_IN_RACE) {
        return;
    }

    // 3D Perspective Projection & OpenGL Setup
    glClear(GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);

    float trackLen = NormandieTrack3D_GetTotalLength();
    if (trackLen < 100.0f) trackLen = 12000.0f;
    float pTrackDist = fmodf(std::max(0.0f, m_playerCarZ), trackLen);

    float pPos[3] = {0}, pTan[3] = {0}, pUp[3] = {0, 1, 0}, pRight[3] = {1, 0, 0};
    float pYaw = 0.0f, pPitch = 0.0f, pRoll = 0.0f, pWidth = 18.0f;
    NormandieTrack3D_GetPointEx(pTrackDist, pPos, pTan, pUp, pRight, &pYaw, &pPitch, &pRoll, &pWidth);

    // Lateral position on track (-3.2m to +3.2m)
    float carX = pPos[0] + pRight[0] * m_playerCarX;
    float carY = pPos[1] + pRight[1] * m_playerCarX + pUp[1] * 0.05f;
    float carZ = pPos[2] + pRight[2] * m_playerCarX;

    // Camera positioning based on mode & look-back toggle
    float targetCamX = 0.0f, targetCamY = 0.0f, targetCamZ = 0.0f;
    float targetLookX = 0.0f, targetLookY = 0.0f, targetLookZ = 0.0f;

    if (m_raceCinematicActive) {
        float t = std::min(1.0f, m_raceCinematicTime / 4.5f);
        float angle = (1.0f - t) * 2.5f;
        float radius = 4.8f + (1.0f - t) * 0.8f;
        float camH = 1.0f + t * 0.95f;
        targetCamX = carX - pTan[0] * (cosf(angle) * radius) - pRight[0] * (sinf(angle) * radius) + pUp[0] * camH;
        targetCamY = carY - pTan[1] * (cosf(angle) * radius) - pRight[1] * (sinf(angle) * radius) + pUp[1] * camH;
        targetCamZ = carZ - pTan[2] * (cosf(angle) * radius) - pRight[2] * (sinf(angle) * radius) + pUp[2] * camH;
        targetLookX = carX + pUp[0] * (0.6f + t * 0.25f);
        targetLookY = carY + pUp[1] * (0.6f + t * 0.25f);
        targetLookZ = carZ + pUp[2] * (0.6f + t * 0.25f);
    } else if (m_keyLookBack) {
        targetCamX = carX + pTan[0] * 1.4f + pUp[0] * 1.35f;
        targetCamY = carY + pTan[1] * 1.4f + pUp[1] * 1.35f;
        targetCamZ = carZ + pTan[2] * 1.4f + pUp[2] * 1.35f;
        targetLookX = carX - pTan[0] * 12.0f + pUp[0] * 0.7f;
        targetLookY = carY - pTan[1] * 12.0f + pUp[1] * 0.7f;
        targetLookZ = carZ - pTan[2] * 12.0f + pUp[2] * 0.7f;
    } else {
        if (m_cameraMode == 0) {
            float chaseDist = 5.6f;
            float chaseHeight = 1.95f;
            targetCamX = carX - pTan[0] * chaseDist + pUp[0] * chaseHeight;
            targetCamY = carY - pTan[1] * chaseDist + pUp[1] * chaseHeight;
            targetCamZ = carZ - pTan[2] * chaseDist + pUp[2] * chaseHeight;
            targetLookX = carX + pTan[0] * 2.5f + pUp[0] * 0.85f;
            targetLookY = carY + pTan[1] * 2.5f + pUp[1] * 0.85f;
            targetLookZ = carZ + pTan[2] * 2.5f + pUp[2] * 0.85f;
        } else if (m_cameraMode == 1) {
            targetCamX = carX + pTan[0] * 0.4f + pUp[0] * 1.05f;
            targetCamY = carY + pTan[1] * 0.4f + pUp[1] * 1.05f;
            targetCamZ = carZ + pTan[2] * 0.4f + pUp[2] * 1.05f;
            targetLookX = targetCamX + pTan[0] * 10.0f;
            targetLookY = targetCamY + pTan[1] * 10.0f;
            targetLookZ = targetCamZ + pTan[2] * 10.0f;
        } else if (m_cameraMode == 2) {
            targetCamX = carX - pTan[0] * 0.15f + pRight[0] * 0.35f + pUp[0] * 0.95f;
            targetCamY = carY - pTan[1] * 0.15f + pRight[1] * 0.35f + pUp[1] * 0.95f;
            targetCamZ = carZ - pTan[2] * 0.15f + pRight[2] * 0.35f + pUp[2] * 0.95f;
            targetLookX = targetCamX + pTan[0] * 10.0f;
            targetLookY = targetCamY + pTan[1] * 10.0f;
            targetLookZ = targetCamZ + pTan[2] * 10.0f;
        } else {
            targetCamX = carX + pTan[0] * 1.8f + pUp[0] * 0.45f;
            targetCamY = carY + pTan[1] * 1.8f + pUp[1] * 0.45f;
            targetCamZ = carZ + pTan[2] * 1.8f + pUp[2] * 0.45f;
            targetLookX = targetCamX + pTan[0] * 10.0f;
            targetLookY = targetCamY + pTan[1] * 10.0f;
            targetLookZ = targetCamZ + pTan[2] * 10.0f;
        }
    }

    if (!m_camInitialized) {
        m_camX = targetCamX;
        m_camY = targetCamY;
        m_camZ = targetCamZ;
        m_camLookX = targetLookX;
        m_camLookY = targetLookY;
        m_camLookZ = targetLookZ;
        m_camInitialized = true;
    } else if (!m_racePaused) {
        float blend = (m_raceCinematicActive || m_keyLookBack) ? 1.0f : std::min(1.0f, 15.0f * dt);
        m_camX += (targetCamX - m_camX) * blend;
        m_camY += (targetCamY - m_camY) * blend;
        m_camZ += (targetCamZ - m_camZ) * blend;
        m_camLookX += (targetLookX - m_camLookX) * blend;
        m_camLookY += (targetLookY - m_camLookY) * blend;
        m_camLookZ += (targetLookZ - m_camLookZ) * blend;
    }

    // Set up 3D Perspective Projection
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();

    float fovY = 62.0f;
    float aspect = 640.0f / 480.0f;
    float zNear = 0.25f, zFar = 900.0f;
    float top = zNear * tanf(fovY * 0.5f * (float)M_PI / 180.0f);
    float bottom = -top;
    float right = top * aspect;
    float left = -right;
    glFrustum(left, right, bottom, top, zNear, zFar);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    SetupLookAt(m_camX, m_camY, m_camZ,
                m_camLookX, m_camLookY, m_camLookZ,
                pUp[0], pUp[1], pUp[2]);

    // 1. Render 3D Normandie Track, lake, cemetery stone cross, fences, autumn trees, and sky dome
    NormandieTrack3D_Render(m_camX, m_camY, m_camZ, pTrackDist);
    Audio_UpdateWorldAmbient(!m_racePaused, m_camX, m_camY, m_camZ);

    // 2. Render 3D Opponent Cars along the circuit with varied 993 silhouettes
    int oppCount = std::min(m_quickRaceOpponentsCount, 7);
    for (int o = 0; o < oppCount; ++o) {
        float oDist = fmodf(std::max(0.0f, m_opponents[o].trackDist), trackLen);
        float wrapDz = fabsf(oDist - pTrackDist);
        if (wrapDz > trackLen * 0.5f) wrapDz = trackLen - wrapDz;
        if (wrapDz > 450.0f) continue;

        float oPos[3], oTan[3], oUp[3], oRgt[3];
        float oYaw, oPitch, oRoll, oW;
        if (NormandieTrack3D_GetPointEx(oDist, oPos, oTan, oUp, oRgt, &oYaw, &oPitch, &oRoll, &oW)) {
            float oLat = (oW * 0.5f - 2.8f) * m_opponents[o].lateralOffset;
            float ox = oPos[0] + oRgt[0] * oLat;
            float oy = oPos[1] + oRgt[1] * oLat + oUp[1] * 0.05f;
            float oz = oPos[2] + oRgt[2] * oLat;

            FEGarage3D_SetCarVariant((o * 2) % 7, 0);
            float oWheelRot = (m_opponents[o].trackDist / (2.0f * (float)M_PI * 0.32f)) * 360.0f;
            FEGarage3D_RenderCar3D(ox, oy, oz,
                                   oYaw, oPitch, oRoll,
                                   0.0f, oWheelRot,
                                   m_opponents[o].color, 0,
                                   m_opponents[o].name, 0.75f);
        }
    }
    FEGarage3D_SetCarVariant(m_quickRaceCarIndex % 7, m_raceRoofOpen ? 1 : 0);

    // 3. Render 3D Player Car (in Chase Mode, Look-Back, or Cinematic Pan)
    int brakeLights = (m_raceCountdownActive && m_raceCountdownDigit > 0) || m_keyBrake;
    const char *plateName = (m_selectedProfile >= 0 && m_selectedProfile < (int)m_profiles.size())
                            ? m_profiles[m_selectedProfile].name.c_str() : "ALEX";

    if (m_cameraMode == 0 || m_raceCinematicActive || m_keyLookBack) {
        FEGarage3D_RenderCar3D(carX, carY, carZ,
                               pYaw, pPitch, pRoll,
                               m_playerCarSteer * 0.45f, m_playerWheelRot,
                               GetCurrentCarColor(), brakeLights,
                               plateName, 0.85f);
    }

    // Restore matrix modes
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    // 4. Mode 2: Cockpit Camera Interior overlay
    if (m_cameraMode == 2 && !m_raceCinematicActive && !m_keyLookBack) {
        glClear(GL_DEPTH_BUFFER_BIT);
        FEGarage3D_SetCarColor(GetCurrentCarColor());
        FEGarage3D_RenderCockpit(m_playerCarSteer, m_playerCarSpeed, m_playerCarRPM, m_headBobX, m_headBobY);
    }
}

void MenuManager::HandleMouseMove(int x, int y)
{
    m_mouseX = x;
    m_mouseY = y;

    m_hoverMenuButton = -1;
    if (m_state == SCREEN_MAIN_MENU) {
        for (int i = 0; i < 8; ++i) {
            const auto &btn = s_mainMenuButtons[i];
            if (x >= btn.x && x <= btn.x + btn.w && y >= btn.y && y <= btn.y + btn.h) {
                m_hoverMenuButton = i;
                break;
            }
        }
    }

    m_hoverRemoveConfirmButton = -1;
    if (m_state == SCREEN_SELECT_NAME && m_showRemoveConfirm) {
        if (x >= 280 && x <= 280 + 80 && y >= 242 && y <= 242 + 18) {
            m_hoverRemoveConfirmButton = 0;
        } else if (x >= 280 && x <= 280 + 80 && y >= 266 && y <= 266 + 18) {
            m_hoverRemoveConfirmButton = 1;
        }
    }

    m_hoverSingleplayerButton = -1;
    m_hoverDifficultyOption = -1;
    if (m_state == SCREEN_SINGLEPLAYER) {
        if (m_difficultyDropdownOpen) {
            for (int i = 0; i < 3; ++i) {
                int optY = 224 + i * 18;
                if (x >= 243 && x <= 243 + 152 && y >= optY && y < optY + 18) {
                    m_hoverDifficultyOption = i;
                    break;
                }
            }
        }
        // 0: difficulty (243, 206, 152, 18)
        if (x >= 243 && x <= 243 + 152 && y >= 206 && y <= 206 + 18) {
            m_hoverSingleplayerButton = 0;
        }
        // 1: quick race (243, 254, 152, 18)
        else if (x >= 243 && x <= 243 + 152 && y >= 254 && y <= 254 + 18) {
            m_hoverSingleplayerButton = 1;
        }
        // 2: cancel (243, 351, 152, 18)
        else if (x >= 243 && x <= 243 + 152 && y >= 351 && y <= 351 + 18) {
            m_hoverSingleplayerButton = 2;
        }
    }

    m_hoverQuickRaceControl = -1;
    m_hoverColorOption = -1;
    m_hoverCarOption = -1;
    m_hoverOppOption = -1;
    if (m_state == SCREEN_QUICK_RACE) {
        if (m_carDropdownOpen && x >= 152 && x <= 314 && y >= 65 && y < 191) {
            m_hoverCarOption = (y - 65) / 18;
        }
        if (m_oppDropdownOpen && x >= 569 && x <= 631 && y >= 137 && y < 265) {
            m_hoverOppOption = (y - 137) / 16;
        }
        if (m_colorDropdownOpen) {
            if (x >= 101 && x <= 247 && y >= 89 && y <= 255) {
                m_hoverColorOption = (int)((float)(y - 89) / 16.5f);
                if (m_hoverColorOption < 0) m_hoverColorOption = 0;
                if (m_hoverColorOption > 9) m_hoverColorOption = 9;
            }
        }
        // 0: car value box (212..314, 47..65)
        if (x >= 212 && x <= 314 && y >= 47 && y <= 65) m_hoverQuickRaceControl = 0;
        // 1: color swatch box (161..263, 71..89)
        else if (x >= 161 && x <= 263 && y >= 71 && y <= 89) m_hoverQuickRaceControl = 1;
        // 2: settings button (50..212, 95..113)
        else if (x >= 50 && x <= 212 && y >= 95 && y <= 113) m_hoverQuickRaceControl = 2;
        // 3: location value box (386..488, 47..65)
        else if (x >= 386 && x <= 488 && y >= 47 && y <= 65) m_hoverQuickRaceControl = 3;
        // 4: opponents count value box (569..631, 119..137)
        else if (x >= 569 && x <= 631 && y >= 119 && y <= 137) m_hoverQuickRaceControl = 4;
        // 5: location setup button (377..539, 71..89)
        else if (x >= 377 && x <= 539 && y >= 71 && y <= 89) m_hoverQuickRaceControl = 5;

        if (m_isDraggingCar) {
            int dx = x - m_dragLastX;
            int dy = y - m_dragLastY;
            m_dragDist += std::abs(dx) + std::abs(dy);
            FEGarage3D_AddTurntableAngle(dx * 0.008f);
            m_dragLastX = x;
            m_dragLastY = y;
        }
    }

    m_hoverChronicleBtn = -1;
    if (m_state == SCREEN_CREDITS) {
        if (x >= 265 && x <= 375 && y >= 392 && y <= 410) m_hoverChronicleBtn = 0;
    } else if (m_state == SCREEN_CHRONICLE) {
        for (int e = 0; e < 5; ++e) {
            float ex = 140.0f + (float)e * 73.0f;
            if (x >= (int)ex && x <= (int)(ex + 68.0f) && y >= 166 && y <= 184) {
                m_hoverChronicleBtn = 10 + e;
                break;
            }
        }
        if (x >= 275 && x <= 365 && y >= 384 && y <= 402) m_hoverChronicleBtn = 0;
        else if (x >= 150 && x <= 240 && y >= 384 && y <= 402) m_hoverChronicleBtn = 1;
        else if (x >= 400 && x <= 490 && y >= 384 && y <= 402) m_hoverChronicleBtn = 2;
    }

    // Exit confirm dialog hover
    m_hoverExitConfirmButton = -1;
    if (m_state == SCREEN_EXIT_CONFIRM) {
        const float bx = 185.0f, by = 197.0f;
        const float okX = bx + 40.0f, okW = 80.0f, okY = by + 42.0f, okH = 18.0f;
        const float cancelX = bx + 150.0f, cancelW = 80.0f, cancelY = by + 42.0f, cancelH = 18.0f;
        if (x >= (int)okX && x <= (int)(okX + okW) && y >= (int)okY && y <= (int)(okY + okH)) {
            m_hoverExitConfirmButton = 0;
        } else if (x >= (int)cancelX && x <= (int)(cancelX + cancelW) &&
                   y >= (int)cancelY && y <= (int)(cancelY + cancelH)) {
            m_hoverExitConfirmButton = 1;
        }
    }

    // Quick Race Settings hover
    m_hoverSettingsRow = -1;
    if (m_state == SCREEN_QUICK_RACE_SETTINGS) {
        for (int r = 0; r < 6; ++r) {
            int ry = 213 + r * 30;
            if (x >= 239 && x <= 401 && y >= ry && y <= ry + 18) {
                m_hoverSettingsRow = r;
                break;
            }
        }
        if (x >= 280 && x <= 360 && y >= 407 && y <= 425) {
            m_hoverSettingsRow = 6;
        }
    }

    // In-Race Pause Menu & Race Results hover
    m_hoverPauseItem = -1;
    m_hoverPauseConfirmItem = -1;
    if (m_state == SCREEN_IN_RACE && m_racePaused) {
        if (!m_racePauseConfirmQuit) {
            for (int i = 0; i < 4; ++i) {
                int py = 168 + i * 36;
                if (x >= 230 && x <= 410 && y >= py && y <= py + 24) {
                    m_hoverPauseItem = i;
                    break;
                }
            }
        } else {
            if (x >= 230 && x <= 312 && y >= 246 && y <= 270) m_hoverPauseConfirmItem = 0;
            else if (x >= 328 && x <= 410 && y >= 246 && y <= 270) m_hoverPauseConfirmItem = 1;
        }
    }

    m_hoverResultsButton = -1;
    if (m_state == SCREEN_RACE_RESULTS) {
        if (x >= 190 && x <= 300 && y >= 396 && y <= 418) m_hoverResultsButton = 0;
        else if (x >= 340 && x <= 450 && y >= 396 && y <= 418) m_hoverResultsButton = 1;
    }

    // Options tab hover + slider drag + sub-tab hover
    m_hoverOptionsTab = -1;
    m_hoverOptionsSubTab = -1;
    m_hoverCamera = -1;
    m_hoverGraphicsRow = -1;
    m_hoverDisplayRow = -1;
    m_hoverControllerRow = -1;

    if (m_state == SCREEN_OPTIONS) {
        // 1. Top tabs hover (y <= 45)
        if (y <= 45) {
            if (x >= 59 && x < 170) m_hoverOptionsTab = 0;
            else if (x >= 170 && x < 270) m_hoverOptionsTab = 1;
            else if (x >= 270 && x < 372) m_hoverOptionsTab = 2;
            else if (x >= 372 && x < 473) m_hoverOptionsTab = 3;
            else if (x >= 473 && x <= 585) m_hoverOptionsTab = 4;
        }

        // 2. Audio tab slider dragging
        if (m_optionsTab == 0) {
            if (m_draggingSlider >= 0 && m_draggingSlider <= 4) {
                int dx = x - m_sliderDragStartX;
                int *volPtrs[5] = { &m_optVolMusic, &m_optVolSfx, &m_optVolEngine, &m_optVolSpeech, &m_optVolAmbient };
                int newVal = *volPtrs[m_draggingSlider] + dx * 100 / 180;
                if (newVal < 0) newVal = 0;
                if (newVal > 100) newVal = 100;
                *volPtrs[m_draggingSlider] = newVal;
                m_sliderDragStartX = x;
                ApplyAudioSettings();
            }
        }
        // 3. Controllers tab sub-tabs hover & row hover
        else if (m_optionsTab == 1) {
            static const float s_cTabBounds[5][4] = {
                { 326.0f,  47.0f, 162.0f, 18.0f },
                { 370.0f,  68.0f, 162.0f, 18.0f },
                { 413.0f,  89.0f, 162.0f, 18.0f },
                { 456.0f, 110.0f, 152.0f, 18.0f },
                { 499.0f, 131.0f, 138.0f, 18.0f },
            };
            for (int s = 0; s < 5; ++s) {
                if (x >= (int)s_cTabBounds[s][0] && x <= (int)(s_cTabBounds[s][0] + s_cTabBounds[s][2]) &&
                    y >= (int)s_cTabBounds[s][1] && y <= (int)(s_cTabBounds[s][1] + s_cTabBounds[s][3])) {
                    m_hoverOptionsSubTab = s;
                    break;
                }
            }
            if (m_optionsSubTab == 0 && x >= 310 && x <= 460) {
                for (int r = 0; r < 10; ++r) {
                    float ry = 180.0f + r * 19.0f;
                    if (y >= (int)ry && y <= (int)(ry + 16.0f)) {
                        m_hoverControllerRow = r;
                        break;
                    }
                }
            }
        }
        // 4. Cameras tab hover
        else if (m_optionsTab == 2) {
            if (x >= 281 && x <= 317 && y >= 144 && y <= 159) m_hoverCamera = 0;
            else if (x >= 281 && x <= 317 && y >= 164 && y <= 179) m_hoverCamera = 1;
            else if (x >= 324 && x <= 360 && y >= 144 && y <= 159) m_hoverCamera = 2;
            else if (x >= 324 && x <= 360 && y >= 164 && y <= 179) m_hoverCamera = 3;
            else if (x >= 192 && x <= 319 && y >= 188 && y <= 284) m_hoverCamera = 0;
            else if (x >= 324 && x <= 451 && y >= 188 && y <= 284) m_hoverCamera = 1;
            else if (x >= 192 && x <= 319 && y >= 289 && y <= 385) m_hoverCamera = 2;
            else if (x >= 324 && x <= 451 && y >= 289 && y <= 385) m_hoverCamera = 3;
        }
        // 5. Graphics tab hover & gamma drag
        else if (m_optionsTab == 3) {
            if (x >= 152 && x <= 314 && y >= 47 && y <= 65) m_hoverOptionsSubTab = 0;
            else if (x >= 110 && x <= 272 && y >= 68 && y <= 86) m_hoverOptionsSubTab = 1;

            if (m_optionsSubTab == 0) {
                if (x >= 290 && x <= 460) {
                    for (int r = 0; r < 6; ++r) {
                        float ry = 160.0f + r * 28.0f;
                        if (y >= (int)ry && y <= (int)(ry + 20.0f)) {
                            m_hoverGraphicsRow = r;
                            break;
                        }
                    }
                }
            } else {
                if (x >= 290 && x <= 460) {
                    for (int r = 0; r < 3; ++r) {
                        float ry = 160.0f + r * 30.0f;
                        if (y >= (int)ry && y <= (int)(ry + 20.0f)) {
                            m_hoverGraphicsRow = r;
                            break;
                        }
                    }
                }
                if (m_draggingSlider == 5) {
                    int dx = x - m_sliderDragStartX;
                    int newVal = m_optGamma + dx * 100 / 120;
                    if (newVal < 0) newVal = 0;
                    if (newVal > 100) newVal = 100;
                    m_optGamma = newVal;
                    m_sliderDragStartX = x;
                }
            }
        }
        // 6. Display tab hover
        else if (m_optionsTab == 4) {
            if (x >= 195 && x <= 320) {
                for (int r = 0; r < 14; ++r) {
                    float ry = 158.0f + r * 18.0f;
                    if (y >= (int)ry && y <= (int)(ry + 16.0f)) {
                        m_hoverDisplayRow = r;
                        break;
                    }
                }
            }
        }
    }
    CheckHoverAudio();
}

void MenuManager::HandleMouseUp(int button, int x, int y)
{
    (void)button;
    m_mouseX = x;
    m_mouseY = y;
    bool wasDown = m_mouseDown;
    m_mouseDown = false;
    if (!wasDown) return;

    if (m_isDraggingCar) {
        m_isDraggingCar = false;
        if (m_dragDist < 8) {
            int part = FEGarage3D_PickPart(x, y);
            if (part == 1) {
                FEGarage3D_ToggleDriverDoor();
            } else if (part == 2) {
                FEGarage3D_TogglePassengerDoor();
            } else if (part == 3) {
                FEGarage3D_ToggleHood();
            } else if (part == 4) {
                FEGarage3D_ToggleTrunk();
            }
        }
        return;
    }

    // --- Exit Confirm Dialog click ---
    if (m_state == SCREEN_EXIT_CONFIRM) {
        const float bx = 185.0f, by = 197.0f, bw = 270.0f, bh = 90.0f;
        const float okX = bx + 40.0f, okW = 80.0f, okY = by + 42.0f, okH = 18.0f;
        const float cancelX = bx + 150.0f, cancelW = 80.0f, cancelY = by + 42.0f, cancelH = 18.0f;
        if (x >= okX && x <= okX + okW && y >= okY && y <= okY + okH) {
            // OK → quit
            m_running = false;
            m_returnCode = 1;
        } else if (x >= cancelX && x <= cancelX + cancelW && y >= cancelY && y <= cancelY + cancelH) {
            // Cancel → return to previous screen
            SetState(m_exitConfirmPrevState);
        }
        return;
    }

    // --- Slider release ---
    if (m_draggingSlider >= 0) {
        m_draggingSlider = -1;
        return;
    }

    // Bottom Bar release actions
    if (y >= 450 && y <= 480) {
        // Back button: x in 5..80
        if (x >= 5 && x <= 80) {
            Audio_PlayUISound(AUDIO_UI_BACK);
            if (m_state == SCREEN_OPTIONS) {
                SetState(m_optionsPrevState);
            } else if (m_state == SCREEN_CREATE_PLAYER) {
                SetState(SCREEN_SELECT_NAME);
            } else if (m_state == SCREEN_MAIN_MENU || m_state == SCREEN_CREDITS || m_state == SCREEN_CHRONICLE) {
                SetState(m_state == SCREEN_MAIN_MENU ? SCREEN_SELECT_NAME : SCREEN_MAIN_MENU);
            } else if (m_state == SCREEN_SINGLEPLAYER) {
                SetState(SCREEN_MAIN_MENU); // Return to main menu!
            } else if (m_state == SCREEN_QUICK_RACE) {
                SetState(SCREEN_SINGLEPLAYER); // Return to singleplayer!
            } else if (m_state == SCREEN_QUICK_RACE_SETTINGS || m_state == SCREEN_RACE_RESULTS) {
                SetState(SCREEN_QUICK_RACE);
            } else {
                m_running = false;
                m_returnCode = 1;
            }
            return;
        }

        // RACE button: x in 320..385
        if (x >= 320 && x <= 385) {
            AI_SetDifficulty(m_difficulty);
            AI_SetOpponentCount(m_quickRaceOpponentsCount);
            FETrackSelect_SelectTrack(m_quickRaceLocationIndex + 1);
            FETrackSelect_SetLaps(m_raceTotalLaps);
            TrackSelect_SetSelectedTrack(m_quickRaceLocationIndex + 1);
            if (m_state == SCREEN_QUICK_RACE || m_state == SCREEN_QUICK_RACE_SETTINGS) {
                Audio_PlayUISound(AUDIO_UI_RACE_START);
                SetState(SCREEN_RACE_LOADING);
            } else {
                Audio_PlayUISound(AUDIO_UI_CONFIRM);
                SetState(SCREEN_QUICK_RACE);
            }
            return;
        }

        // Options button: x in 435..535
        if (x >= 435 && x <= 535) {
            Audio_PlayUISound(AUDIO_UI_CLICK);
            m_optionsPrevState = m_state;
            m_optionsTab = 0;
            SetState(SCREEN_OPTIONS);
            return;
        }

        // Exit button: x in 580..640 → show confirmation dialog
        if (x >= 580 && x <= 640) {
            Audio_PlayUISound(AUDIO_UI_BACK);
            m_exitConfirmPrevState = m_state;
            SetState(SCREEN_EXIT_CONFIRM);
            return;
        }
    }
}

void MenuManager::HandleMouseDown(int button, int x, int y)
{
    (void)button;
    m_mouseX = x;
    m_mouseY = y;
    m_mouseDown = true;

    if (m_state == SCREEN_SELECT_NAME) {
        if (m_showRemoveConfirm) {
            // OK button: (280, 242, 80, 18)
            if (x >= 280 && x <= 280 + 80 && y >= 242 && y <= 242 + 18) {
                RemoveCurrentProfile();
                m_showRemoveConfirm = false;
                return;
            }
            // Cancel button: (280, 266, 80, 18)
            if (x >= 280 && x <= 280 + 80 && y >= 266 && y <= 266 + 18) {
                m_showRemoveConfirm = false;
                return;
            }
            return;
        }

        // "CREATE PLAYER" button (245, 344, 152, 18)
        if (x >= 245 && x <= 245 + 152 && y >= 344 && y <= 344 + 18) {
            m_newPlayerName.clear();
            m_newPlayerAvatar = 0;
            SetState(SCREEN_CREATE_PLAYER);
            return;
        }

        // "REMOVE" button (245, 368, 152, 18)
        if (x >= 245 && x <= 245 + 152 && y >= 368 && y <= 368 + 18) {
            if (m_profiles.size() > 1) {
                m_showRemoveConfirm = true;
                m_hoverRemoveConfirmButton = -1;
            }
            return;
        }

        // "CONTINUE" button (245, 392, 152, 18) -> Transitions to Main Menu!
        if (x >= 245 && x <= 245 + 152 && y >= 392 && y <= 392 + 18) {
            SetState(SCREEN_MAIN_MENU);
            return;
        }

        // Click on user list items (283, 220, 152, 16 * count)
        int listX = 283, listY = 220, listW = 152, itemH = 16;
        if (x >= listX && x <= listX + listW) {
            for (size_t i = 0; i < m_profiles.size() && i < 5; ++i) {
                int iy = listY + (int)i * itemH;
                if (y >= iy && y < iy + itemH) {
                    SelectProfile((int)i);
                    return;
                }
            }
        }
    } else if (m_state == SCREEN_MAIN_MENU) {
        if (m_mainNoticeActive) {
            if (x >= 280 && x <= 360 && y >= 270 && y <= 290) {
                Audio_PlayUISound(AUDIO_UI_CLICK);
                m_mainNoticeActive = false;
            }
            return;
        }
        for (int i = 0; i < 8; ++i) {
            const auto &btn = s_mainMenuButtons[i];
            if (x >= btn.x && x <= btn.x + btn.w && y >= btn.y && y <= btn.y + btn.h) {
                if (i == 0) {
                    Audio_PlayUISound(AUDIO_UI_CONFIRM);
                    SetState(SCREEN_SINGLEPLAYER);
                } else if (i == 4) {
                    Audio_PlayUISound(AUDIO_UI_CONFIRM);
                    SetState(SCREEN_CHRONICLE);
                } else if (i == 5) {
                    Audio_PlayUISound(AUDIO_UI_CONFIRM);
                    SetState(SCREEN_SELECT_NAME);
                } else if (i == 7) {
                    Audio_PlayUISound(AUDIO_UI_CONFIRM);
                    SetState(SCREEN_CREDITS);
                } else {
                    Audio_PlayUISound(AUDIO_UI_CLICK);
                    m_mainNoticeTitle = GetLocalizedString(btn.stringID, btn.defaultText);
                    if (i == 1) m_mainNoticeBody = "Network multiplayer requires an active EA peer lobby.";
                    else if (i == 2) m_mainNoticeBody = "Factory Driver career missions are unlocked per career save.";
                    else if (i == 3) m_mainNoticeBody = "Evolution mode requires a full era tournament save.";
                    else m_mainNoticeBody = "No saved replay files found in SaveData/*.rpy.";
                    m_mainNoticeActive = true;
                }
                return;
            }
        }
    } else if (m_state == SCREEN_CREDITS) {
        if (x >= 265 && x <= 375 && y >= 392 && y <= 410) {
            Audio_PlayUISound(AUDIO_UI_BACK);
            SetState(SCREEN_MAIN_MENU);
            return;
        }
    } else if (m_state == SCREEN_CHRONICLE) {
        for (int e = 0; e < 5; ++e) {
            float ex = 140.0f + (float)e * 73.0f;
            if (x >= (int)ex && x <= (int)(ex + 68.0f) && y >= 166 && y <= 184) {
                Audio_PlayUISound(AUDIO_UI_TAB);
                m_chronicleEra = e;
                FEChronicle_SelectEntry(e * 10);
                return;
            }
        }
        if (x >= 275 && x <= 365 && y >= 384 && y <= 402) {
            Audio_PlayUISound(AUDIO_UI_BACK);
            SetState(SCREEN_MAIN_MENU);
            return;
        }
        if (x >= 150 && x <= 240 && y >= 384 && y <= 402) {
            Audio_PlayUISound(AUDIO_UI_CLICK);
            m_chronicleEra = (m_chronicleEra + 4) % 5;
            FEChronicle_SelectEntry(m_chronicleEra * 10);
            return;
        }
        if (x >= 400 && x <= 490 && y >= 384 && y <= 402) {
            Audio_PlayUISound(AUDIO_UI_CLICK);
            m_chronicleEra = (m_chronicleEra + 1) % 5;
            FEChronicle_SelectEntry(m_chronicleEra * 10);
            return;
        }
    } else if (m_state == SCREEN_SINGLEPLAYER) {
        if (m_difficultyDropdownOpen) {
            for (int i = 0; i < 3; ++i) {
                int optY = 224 + i * 18;
                if (x >= 243 && x <= 243 + 152 && y >= optY && y < optY + 18) {
                    m_difficulty = i;
                    AI_SetDifficulty(m_difficulty);
                    m_difficultyDropdownOpen = false;
                    return;
                }
            }
            m_difficultyDropdownOpen = false;
            if (x >= 243 && x <= 243 + 152 && y >= 206 && y <= 206 + 18) {
                m_difficulty = (m_difficulty + 1) % 3;
                AI_SetDifficulty(m_difficulty);
                return;
            }
        }

        // "difficulty" control (243, 206, 152, 18)
        if (x >= 243 && x <= 243 + 152 && y >= 206 && y <= 206 + 18) {
            m_difficulty = (m_difficulty + 1) % 3;
            AI_SetDifficulty(m_difficulty);
            m_difficultyDropdownOpen = true;
            return;
        }

        // "quick race..." button (243, 254, 152, 18) -> Opens Quick Race Garage!
        if (x >= 243 && x <= 243 + 152 && y >= 254 && y <= 254 + 18) {
            SetState(SCREEN_QUICK_RACE);
            return;
        }

        // "cancel" button (243, 351, 152, 18)
        if (x >= 243 && x <= 243 + 152 && y >= 351 && y <= 351 + 18) {
            SetState(SCREEN_MAIN_MENU);
            return;
        }
    } else if (m_state == SCREEN_QUICK_RACE) {
        if (m_carDropdownOpen) {
            if (x >= 152 && x <= 314 && y >= 65 && y < 191) {
                int sel = (y - 65) / 18;
                if (sel >= 0 && sel < 7) {
                    Audio_PlayUISound(AUDIO_UI_CLICK);
                    m_quickRaceCarIndex = sel;
                    FEGarage3D_SetCarVariant(m_quickRaceCarIndex, m_raceRoofOpen ? 1 : 0);
                }
            }
            m_carDropdownOpen = false;
            return;
        }
        if (m_oppDropdownOpen) {
            if (x >= 569 && x <= 631 && y >= 137 && y < 265) {
                int cnt = (y - 137) / 16;
                if (cnt >= 0 && cnt <= 7) {
                    Audio_PlayUISound(AUDIO_UI_CLICK);
                    SetQuickRaceOpponentsCount(cnt);
                    AI_SetOpponentCount(cnt);
                }
            }
            m_oppDropdownOpen = false;
            return;
        }
        if (m_colorDropdownOpen) {
            if (x >= 101 && x <= 247 && y >= 89 && y <= 255) {
                int sel = (int)((float)(y - 89) / 16.5f);
                if (sel >= 0 && sel < 10) {
                    Audio_PlayUISound(AUDIO_UI_CLICK);
                    SetQuickRaceColorIndex(sel);
                }
                m_colorDropdownOpen = false;
                return;
            }
            m_colorDropdownOpen = false;
            if (x >= 101 && x <= 263 && y >= 71 && y <= 89) {
                Audio_PlayUISound(AUDIO_UI_CLICK);
                SetQuickRaceColorIndex(m_quickRaceColorIndex + 1);
                return;
            }
        }

        // Car box (152..314, 47..65): left side cycles car, right arrow (296..314) opens list
        if (x >= 152 && x <= 314 && y >= 47 && y <= 65) {
            Audio_PlayUISound(AUDIO_UI_CLICK);
            if (x >= 296) {
                m_carDropdownOpen = true;
            } else {
                m_quickRaceCarIndex = (m_quickRaceCarIndex + 1) % 7;
                FEGarage3D_SetCarVariant(m_quickRaceCarIndex, m_raceRoofOpen ? 1 : 0);
            }
            return;
        }
        // Color box (101..263, 71..89)
        if (x >= 101 && x <= 263 && y >= 71 && y <= 89) {
            Audio_PlayUISound(AUDIO_UI_CLICK);
            m_colorDropdownOpen = true;
            return;
        }
        // Settings button (50..212, 95..113)
        if (x >= 50 && x <= 212 && y >= 95 && y <= 113) {
            Audio_PlayUISound(AUDIO_UI_CONFIRM);
            SetState(SCREEN_QUICK_RACE_SETTINGS);
            return;
        }
        // Location box (326..488, 47..65)
        if (x >= 326 && x <= 488 && y >= 47 && y <= 65) {
            Audio_PlayUISound(AUDIO_UI_CLICK);
            m_quickRaceLocationIndex = (m_quickRaceLocationIndex + 1) % 7;
            return;
        }
        // Location setup button (377..539, 71..89): Forward <-> Reverse
        if (x >= 377 && x <= 539 && y >= 71 && y <= 89) {
            Audio_PlayUISound(AUDIO_UI_CLICK);
            m_raceReverse = !m_raceReverse;
            NormandieTrack3D_SetReverse(m_raceReverse ? 1 : 0);
            return;
        }
        // Opponents count box (479..631, 119..137): left side cycles 1..7, right arrow (613..631) opens 0..7 list
        if (x >= 479 && x <= 631 && y >= 119 && y <= 137) {
            Audio_PlayUISound(AUDIO_UI_CLICK);
            if (x >= 613) {
                m_oppDropdownOpen = true;
            } else {
                int nextOpp = (m_quickRaceOpponentsCount >= 7) ? 1 : (m_quickRaceOpponentsCount + 1);
                SetQuickRaceOpponentsCount(nextOpp);
                AI_SetOpponentCount(nextOpp);
            }
            return;
        }

        // Inside garage showroom (above bottom bar, y < 450): start dragging car
        if (y < 450) {
            m_isDraggingCar = true;
            m_dragStartX = m_dragLastX = x;
            m_dragStartY = m_dragLastY = y;
            m_dragDist = 0;
            return;
        }
    } else if (m_state == SCREEN_QUICK_RACE_SETTINGS) {
        if (x >= 239 && x <= 401) {
            if (y >= 213 && y <= 231) { Audio_PlayUISound(AUDIO_UI_CLICK); m_raceManualTrans = !m_raceManualTrans; return; }
            if (y >= 243 && y <= 261) { Audio_PlayUISound(AUDIO_UI_CLICK); m_raceABS = !m_raceABS; return; }
            if (y >= 273 && y <= 291) { Audio_PlayUISound(AUDIO_UI_CLICK); m_raceTractionCtrl = !m_raceTractionCtrl; return; }
            if (y >= 303 && y <= 321) {
                Audio_PlayUISound(AUDIO_UI_CLICK);
                m_raceRoofOpen = !m_raceRoofOpen;
                FEGarage3D_SetCarVariant(m_quickRaceCarIndex % 7, m_raceRoofOpen ? 1 : 0);
                return;
            }
            if (y >= 333 && y <= 351) { Audio_PlayUISound(AUDIO_UI_CLICK); m_raceDamageMode = (m_raceDamageMode + 1) % 3; return; }
            if (y >= 363 && y <= 381) {
                Audio_PlayUISound(AUDIO_UI_CLICK);
                if (m_raceTotalLaps == 1) m_raceTotalLaps = 2;
                else if (m_raceTotalLaps == 2) m_raceTotalLaps = 3;
                else if (m_raceTotalLaps == 3) m_raceTotalLaps = 5;
                else m_raceTotalLaps = 1;
                FETrackSelect_SetLaps(m_raceTotalLaps);
                return;
            }
        }
        if (x >= 280 && x <= 360 && y >= 407 && y <= 425) {
            Audio_PlayUISound(AUDIO_UI_CONFIRM);
            SetState(SCREEN_QUICK_RACE);
            return;
        }
    } else if (m_state == SCREEN_IN_RACE && m_racePaused) {
        if (!m_racePauseConfirmQuit) {
            for (int i = 0; i < 4; ++i) {
                int py = 168 + i * 36;
                if (x >= 230 && x <= 410 && y >= py && y <= py + 24) {
                    if (i == 0) {
                        m_racePaused = false;
                        Race_TogglePause();
                    } else if (i == 1) {
                        Race_Restart();
                        m_racePaused = false;
                        m_optionsReturnState = SCREEN_MAIN_MENU;
                        SetState(SCREEN_IN_RACE);
                    } else if (i == 2) {
                        m_optionsPrevState = SCREEN_IN_RACE;
                        m_optionsReturnState = SCREEN_IN_RACE;
                        m_optionsTab = 0;
                        SetState(SCREEN_OPTIONS);
                    } else if (i == 3) {
                        m_racePauseConfirmQuit = true;
                    }
                    return;
                }
            }
        } else {
            if (x >= 230 && x <= 312 && y >= 246 && y <= 270) {
                Race_Abort();
                m_racePaused = false;
                m_racePauseConfirmQuit = false;
                m_optionsReturnState = SCREEN_MAIN_MENU;
                SetState(SCREEN_QUICK_RACE);
                return;
            }
            if (x >= 328 && x <= 410 && y >= 246 && y <= 270) {
                m_racePauseConfirmQuit = false;
                return;
            }
        }
    } else if (m_state == SCREEN_RACE_RESULTS) {
        if (x >= 190 && x <= 300 && y >= 396 && y <= 418) {
            m_optionsReturnState = SCREEN_MAIN_MENU;
            SetState(SCREEN_IN_RACE);
            return;
        }
        if (x >= 340 && x <= 450 && y >= 396 && y <= 418) {
            SetState(SCREEN_QUICK_RACE);
            return;
        }
    } else if (m_state == SCREEN_CREATE_PLAYER) {
        // "CANCEL" button (245, 368, 152, 18)
        if (x >= 245 && x <= 245 + 152 && y >= 368 && y <= 368 + 18) {
            SetState(SCREEN_SELECT_NAME);
            return;
        }

        // "DONE" button (245, 392, 152, 18)
        if (x >= 245 && x <= 245 + 152 && y >= 392 && y <= 392 + 18) {
            AddProfile(m_newPlayerName, m_newPlayerAvatar);
            if (m_selectedProfile >= 0 && m_selectedProfile < (int)m_profiles.size()) {
                FEGarage3D_SetLicensePlateText(m_profiles[m_selectedProfile].name.c_str());
            }
            SetState(SCREEN_MAIN_MENU);
            return;
        }

        // Click on 8 avatar driver pictures (4x2 grid)
        int avatarXs[4] = {199, 262, 325, 388};
        int avatarYs[2] = {208, 280};
        for (int row = 0; row < 2; ++row) {
            for (int col = 0; col < 4; ++col) {
                int ax = avatarXs[col];
                int ay = avatarYs[row];
                if (x >= ax && x <= ax + 56 && y >= ay && y <= ay + 66) {
                    m_newPlayerAvatar = row * 4 + col;
                    return;
                }
            }
        }
    } else if (m_state == SCREEN_OPTIONS) {
        // 1. Top tabs click (y <= 45)
        if (y <= 45) {
            int newTab = -1;
            if (x >= 59 && x < 170) newTab = 0;
            else if (x >= 170 && x < 270) newTab = 1;
            else if (x >= 270 && x < 372) newTab = 2;
            else if (x >= 372 && x < 473) newTab = 3;
            else if (x >= 473 && x <= 585) newTab = 4;
            if (newTab >= 0) {
                Audio_PlayUISound(AUDIO_UI_TAB);
                m_optionsTab = newTab;
                m_optionsSubTab = 0;
                m_rebindingRow = -1;
                return;
            }
        }

        // 2. Audio tab interactions
        if (m_optionsTab == 0) {
            const float panelX = 100.0f, panelY = 46.0f;
            for (int s = 0; s < 5; ++s) {
                float rowY = panelY + 14.0f + s * 24.0f;
                if (x >= (int)(panelX + 188.0f) && x <= (int)(panelX + 368.0f) &&
                    y >= (int)(rowY + 1) && y <= (int)(rowY + 13)) {
                    m_draggingSlider = s;
                    m_sliderDragStartX = x;
                    int *volPtrs[5] = { &m_optVolMusic, &m_optVolSfx, &m_optVolEngine, &m_optVolSpeech, &m_optVolAmbient };
                    int clickVal = (int)((float)(x - (panelX + 188.0f)) / 180.0f * 100.0f);
                    if (clickVal < 0) clickVal = 0;
                    if (clickVal > 100) clickVal = 100;
                    *volPtrs[s] = clickVal;
                    ApplyAudioSettings();
                    Audio_PlayUISound(AUDIO_UI_CLICK);
                    return;
                }
            }
            float rowY3D = panelY + 14.0f + 5 * 24.0f + 2.0f;
            if (x >= (int)(panelX + 138.0f) && x <= (int)(panelX + 195.0f) &&
                y >= (int)rowY3D && y <= (int)(rowY3D + 16.0f)) {
                m_opt3DAudio = !m_opt3DAudio;
                ApplyAudioSettings();
                Audio_PlayUISound(AUDIO_UI_CLICK);
                return;
            }
            float rowYAQ = rowY3D + 20.0f;
            if (x >= (int)(panelX + 138.0f) && x <= (int)(panelX + 195.0f) &&
                y >= (int)rowYAQ && y <= (int)(rowYAQ + 16.0f)) {
                m_optAudioQuality = (m_optAudioQuality + 1) % 3;
                ApplyAudioSettings();
                Audio_PlayUISound(AUDIO_UI_CLICK);
                return;
            }
            float playerY = panelY + 380.0f - 105.0f;
            float ctlY = playerY + 42.0f;
            for (int c = 0; c < 4; ++c) {
                float cx2 = panelX + 82.0f + c * 36.0f;
                if (x >= (int)cx2 && x <= (int)(cx2 + 28.0f) && y >= (int)ctlY && y <= (int)(ctlY + 14.0f)) {
                    Audio_PlayUISound(AUDIO_UI_CLICK);
                    int tr = Audio_GetMusicTrack();
                    if (c == 0) {
                        m_cdPlayerState = 1;
                        Audio_SetMusicControl(1, (tr + 3) % 4);
                    } else if (c == 1) {
                        m_cdPlayerState = Audio_IsMusicPlaying() ? 2 : 1;
                        Audio_SetMusicControl(m_cdPlayerState == 1, tr);
                    } else if (c == 2) {
                        m_cdPlayerState = 1;
                        Audio_SetMusicControl(1, (tr + 1) % 4);
                    } else if (c == 3) {
                        m_cdPlayerState = 0;
                        Audio_SetMusicControl(0, tr);
                    }
                    return;
                }
            }
        }
        // 3. Controllers tab interactions
        else if (m_optionsTab == 1) {
            static const float s_cTabBounds[5][4] = {
                { 326.0f,  47.0f, 162.0f, 18.0f },
                { 370.0f,  68.0f, 162.0f, 18.0f },
                { 413.0f,  89.0f, 162.0f, 18.0f },
                { 456.0f, 110.0f, 152.0f, 18.0f },
                { 499.0f, 131.0f, 138.0f, 18.0f },
            };
            for (int s = 0; s < 5; ++s) {
                if (x >= (int)s_cTabBounds[s][0] && x <= (int)(s_cTabBounds[s][0] + s_cTabBounds[s][2]) &&
                    y >= (int)s_cTabBounds[s][1] && y <= (int)(s_cTabBounds[s][1] + s_cTabBounds[s][3])) {
                    Audio_PlayUISound(AUDIO_UI_TAB);
                    m_optionsSubTab = s;
                    m_rebindingRow = -1;
                    return;
                }
            }
            if (m_optionsSubTab == 0) {
                if (x >= 344 && x <= 484 && y >= 150 && y <= 168) {
                    Audio_PlayUISound(AUDIO_UI_CONFIRM);
                    ResetKeyBindings();
                    return;
                }
                if (x >= 310 && x <= 460) {
                    for (int r = 0; r < 10; ++r) {
                        float ry = 180.0f + r * 19.0f;
                        if (y >= (int)ry && y <= (int)(ry + 16.0f)) {
                            Audio_PlayUISound(AUDIO_UI_CLICK);
                            m_rebindingRow = (m_rebindingRow == r) ? -1 : r;
                            return;
                        }
                    }
                }
            }
        }
        // 4. Cameras tab interactions
        else if (m_optionsTab == 2) {
            if (x >= 281 && x <= 317 && y >= 144 && y <= 159) { m_selectedCamera = 0; return; }
            if (x >= 281 && x <= 317 && y >= 164 && y <= 179) { m_selectedCamera = 1; return; }
            if (x >= 324 && x <= 360 && y >= 144 && y <= 159) { m_selectedCamera = 2; return; }
            if (x >= 324 && x <= 360 && y >= 164 && y <= 179) { m_selectedCamera = 3; return; }

            if (x >= 192 && x <= 319 && y >= 188 && y <= 284) { m_selectedCamera = 0; return; }
            if (x >= 324 && x <= 451 && y >= 188 && y <= 284) { m_selectedCamera = 1; return; }
            if (x >= 192 && x <= 319 && y >= 289 && y <= 385) { m_selectedCamera = 2; return; }
            if (x >= 324 && x <= 451 && y >= 289 && y <= 385) { m_selectedCamera = 3; return; }
        }
        // 5. Graphics tab interactions
        else if (m_optionsTab == 3) {
            if (x >= 152 && x <= 314 && y >= 47 && y <= 65) { m_optionsSubTab = 0; return; }
            if (x >= 110 && x <= 272 && y >= 68 && y <= 86) { m_optionsSubTab = 1; return; }

            if (m_optionsSubTab == 0) {
                if (x >= 290 && x <= 460) {
                    for (int r = 0; r < 6; ++r) {
                        float ry = 160.0f + r * 28.0f;
                        if (y >= (int)ry && y <= (int)(ry + 20.0f)) {
                            switch (r) {
                            case 0: m_optScreenSize = (m_optScreenSize + 1) % 7; break;
                            case 1: m_optWideScreen = (m_optWideScreen + 1) % 2; break;
                            case 2: m_optCarDetail = (m_optCarDetail + 1) % 3; break;
                            case 3: m_optCarLighting = (m_optCarLighting + 1) % 3; break;
                            case 4: m_optWorldQuality = (m_optWorldQuality + 1) % 3; break;
                            case 5: m_optViewDistance = (m_optViewDistance + 1) % 3; break;
                            }
                            return;
                        }
                    }
                }
            } else {
                if (x >= 290 && x <= 460) {
                    for (int r = 0; r < 3; ++r) {
                        float ry = 160.0f + r * 30.0f;
                        if (y >= (int)ry && y <= (int)(ry + 20.0f)) {
                            switch (r) {
                            case 0: m_optHeadlights = (m_optHeadlights + 1) % 2; break;
                            case 1: m_optLensFlare = (m_optLensFlare + 1) % 2; break;
                            case 2: m_optSkyRendering = (m_optSkyRendering + 1) % 3; break;
                            }
                            return;
                        }
                    }
                }
                if (x >= 340 && x <= 460 && y >= 262 && y <= 276) {
                    m_draggingSlider = 5;
                    m_sliderDragStartX = x;
                    int clickVal = (int)((float)(x - 340) / 120.0f * 100.0f);
                    if (clickVal < 0) clickVal = 0;
                    if (clickVal > 100) clickVal = 100;
                    m_optGamma = clickVal;
                    return;
                }
            }
        }
        // 6. Display tab interactions
        else if (m_optionsTab == 4) {
            if (x >= 195 && x <= 320) {
                for (int r = 0; r < 14; ++r) {
                    float ry = 158.0f + r * 18.0f;
                    if (y >= (int)ry && y <= (int)(ry + 16.0f)) {
                        switch (r) {
                        case 0: m_optScreenLayout = (m_optScreenLayout + 1) % 3; break;
                        case 1: m_optSpeedometer = (m_optSpeedometer + 1) % 3; break;
                        case 2: m_optSpeedUnits = (m_optSpeedUnits + 1) % 2; break;
                        case 3: m_optTachometer = (m_optTachometer + 1) % 3; break;
                        case 4: m_optDamageDisplay = (m_optDamageDisplay + 1) % 3; break;
                        case 5: m_optMapRadar = (m_optMapRadar + 1) % 3; break;
                        case 6: m_optMapScale = (m_optMapScale + 1) % 3; break;
                        case 7: m_optRearViewMirror = (m_optRearViewMirror + 1) % 2; break;
                        case 8: m_optOpponentList = (m_optOpponentList + 1) % 3; break;
                        case 9: m_optSplitTime = (m_optSplitTime + 1) % 3; break;
                        case 10: m_optTranslucency = (m_optTranslucency + 1) % 3; break;
                        case 11: m_optHudColor = (m_optHudColor + 1) % 5; break;
                        case 12: m_optRecordTime = (m_optRecordTime + 1) % 2; break;
                        case 13: m_optGear = (m_optGear + 1) % 2; break;
                        }
                        return;
                    }
                }
            }
        }
    }
}

void MenuManager::HandleCharInput(char ch)
{
    if (m_state == SCREEN_CREATE_PLAYER) {
        if (ch >= 32 && ch <= 126 && m_newPlayerName.length() < 14) {
            m_newPlayerName.push_back(ch);
        }
    }
}

void MenuManager::HandleKeyDown(int key)
{
    if (m_state == SCREEN_CREATE_PLAYER) {
        if (key == 8 || key == 127) { // Backspace
            if (!m_newPlayerName.empty()) {
                m_newPlayerName.pop_back();
            }
        } else if (key == 13 || key == 10) { // Enter / Return
            AddProfile(m_newPlayerName, m_newPlayerAvatar);
            if (m_selectedProfile >= 0 && m_selectedProfile < (int)m_profiles.size()) {
                FEGarage3D_SetLicensePlateText(m_profiles[m_selectedProfile].name.c_str());
            }
            SetState(SCREEN_MAIN_MENU);
        } else if (key == 27) { // Escape
            SetState(SCREEN_SELECT_NAME);
        }
    } else if (m_state == SCREEN_SELECT_NAME) {
        if (key == 13 || key == 10) { // Enter / Return
            m_running = false;
            m_returnCode = 0;
        } else if (key == 27) { // Escape
            m_running = false;
            m_returnCode = 1;
        }
    } else if (m_state == SCREEN_MAIN_MENU) {
        if (key == 13 || key == 10) { // Enter / Return -> Single Player
            SetState(SCREEN_SINGLEPLAYER);
        } else if (key == 27) { // Escape -> Select Name
            SetState(SCREEN_SELECT_NAME);
        }
    } else if (m_state == SCREEN_SINGLEPLAYER) {
        if (key == 13 || key == 10) { // Enter / Return -> Quick Race
            SetState(SCREEN_QUICK_RACE);
        } else if (key == 27) { // Escape -> Main Menu
            SetState(SCREEN_MAIN_MENU);
        }
    } else if (m_state == SCREEN_QUICK_RACE) {
        if (key == 'd' || key == 'D') {
            FEGarage3D_ToggleDriverDoor();
        } else if (key == 'p' || key == 'P') {
            FEGarage3D_TogglePassengerDoor();
        } else if (key == 'h' || key == 'H') {
            FEGarage3D_ToggleHood();
        } else if (key == 't' || key == 'T') {
            FEGarage3D_ToggleTrunk();
        } else if (key == 'o' || key == 'O') {
            FEGarage3D_ToggleAllDoors();
        } else if (key == ' ') {
            FEGarage3D_SetAutoRotate(!FEGarage3D_GetAutoRotate());
        } else if (key == 27) { // Escape
            SetState(SCREEN_SINGLEPLAYER);
        } else if (key == 13 || key == 10) { // Enter -> Launch Quick Race!
            AI_SetDifficulty(m_difficulty);
            AI_SetOpponentCount(m_quickRaceOpponentsCount);
            FETrackSelect_SelectTrack(m_quickRaceLocationIndex + 1);
            FETrackSelect_SetLaps(m_raceTotalLaps);
            TrackSelect_SetSelectedTrack(m_quickRaceLocationIndex + 1);
            SetState(SCREEN_RACE_LOADING);
        }
    } else if (m_state == SCREEN_QUICK_RACE_SETTINGS) {
        if (key == 27 || key == 13 || key == 10) {
            SetState(SCREEN_QUICK_RACE);
        }
    } else if (m_state == SCREEN_CREDITS) {
        if (key == 27 || key == 13 || key == 10) {
            Audio_PlayUISound(AUDIO_UI_BACK);
            SetState(SCREEN_MAIN_MENU);
        } else if (key == 1073741905 || key == 274) {
            m_creditsScrollY += 24.0f;
        } else if (key == 1073741906 || key == 273) {
            m_creditsScrollY = std::max(0.0f, m_creditsScrollY - 24.0f);
        }
    } else if (m_state == SCREEN_CHRONICLE) {
        if (key == 27) {
            Audio_PlayUISound(AUDIO_UI_BACK);
            SetState(SCREEN_MAIN_MENU);
        } else if (key == 1073741904 || key == 276) {
            Audio_PlayUISound(AUDIO_UI_CLICK);
            m_chronicleEra = (m_chronicleEra + 4) % 5;
            FEChronicle_SelectEntry(m_chronicleEra * 10);
        } else if (key == 1073741903 || key == 275) {
            Audio_PlayUISound(AUDIO_UI_CLICK);
            m_chronicleEra = (m_chronicleEra + 1) % 5;
            FEChronicle_SelectEntry(m_chronicleEra * 10);
        }
    } else if (m_state == SCREEN_OPTIONS) {
        if (m_optionsTab == 1 && m_rebindingRow >= 0 && m_rebindingRow < 10) {
            if (key == 27) {
                m_rebindingRow = -1;
            } else {
                m_keyBindings[m_rebindingRow] = key;
                m_rebindingRow = -1;
                Audio_PlayUISound(AUDIO_UI_CONFIRM);
            }
            return;
        }
        if (key == 27) {
            Audio_PlayUISound(AUDIO_UI_BACK);
            SetState(m_optionsPrevState);
        }
    } else if (m_state == SCREEN_RACE_RESULTS) {
        if (key == 27 || key == 13 || key == 10) {
            SetState(SCREEN_QUICK_RACE);
        } else if (key == 'r' || key == 'R') {
            m_optionsReturnState = SCREEN_MAIN_MENU;
            SetState(SCREEN_IN_RACE);
        }
    } else if (m_state == SCREEN_RACE_LOADING) {
        if (key == 13 || key == 10 || key == ' ' || key == 27) {
            SetState(SCREEN_IN_RACE);
        }
    } else if (m_state == SCREEN_IN_RACE) {
        if (key == 27) { // Escape -> Pause Menu (FUN_004152c0)
            if (!m_racePaused) {
                m_racePaused = true;
                m_racePauseConfirmQuit = false;
                Race_TogglePause();
            } else if (m_racePauseConfirmQuit) {
                m_racePauseConfirmQuit = false;
            } else {
                m_racePaused = false;
                Race_TogglePause();
            }
            return;
        }
        if (m_racePaused) {
            if (m_racePauseConfirmQuit) {
                if (key == 'y' || key == 'Y' || key == 13 || key == 10) {
                    Race_Abort();
                    m_racePaused = false;
                    m_racePauseConfirmQuit = false;
                    m_optionsReturnState = SCREEN_MAIN_MENU;
                    SetState(SCREEN_QUICK_RACE);
                } else if (key == 'n' || key == 'N') {
                    m_racePauseConfirmQuit = false;
                }
            }
            return;
        }
        if (key == m_keyBindings[0] || key == 1073741906 || key == 'w' || key == 'W' || key == 273) {
            m_keyAccelerate = true;
        } else if (key == m_keyBindings[1] || key == m_keyBindings[2] || key == 1073741905 || key == 's' || key == 'S' || key == 274) {
            m_keyBrake = true;
        } else if (key == m_keyBindings[3] || key == 1073741904 || key == 'a' || key == 'A' || key == 276) {
            m_keySteerLeft = true;
        } else if (key == m_keyBindings[4] || key == 1073741903 || key == 'd' || key == 'D' || key == 275) {
            m_keySteerRight = true;
        } else if (key == m_keyBindings[5] || key == 'e' || key == 'E' || key == 1073742049 || key == 1073742053) {
            HandleGearShift(1);
        } else if (key == m_keyBindings[6] || key == 'q' || key == 'Q' || key == 1073742048 || key == 1073742052) {
            HandleGearShift(-1);
        } else if (key == m_keyBindings[7] || key == 'r' || key == 'R') {
            ResetPlayerCarToTrack();
        } else if (key == m_keyBindings[9] || key == 'b' || key == 'B') {
            m_keyLookBack = true;
        } else if (key == m_keyBindings[8] || key == 'c' || key == 'C') {
            m_cameraMode = (m_cameraMode + 1) % 3;
        } else if (key == 'v' || key == 'V') {
            m_cameraMode = (m_cameraMode + 1) % 4;
        } else if (key >= '1' && key <= '4') {
            m_cameraMode = key - '1';
        }
    }
}

void MenuManager::HandleKeyUp(int key)
{
    if (m_state == SCREEN_IN_RACE) {
        if (key == m_keyBindings[0] || key == 1073741906 || key == 'w' || key == 'W' || key == 273) {
            m_keyAccelerate = false;
        } else if (key == m_keyBindings[1] || key == m_keyBindings[2] || key == 1073741905 || key == 's' || key == 'S' || key == 274) {
            m_keyBrake = false;
        } else if (key == m_keyBindings[3] || key == 1073741904 || key == 'a' || key == 'A' || key == 276) {
            m_keySteerLeft = false;
        } else if (key == m_keyBindings[4] || key == 1073741903 || key == 'd' || key == 'D' || key == 275) {
            m_keySteerRight = false;
        } else if (key == m_keyBindings[9] || key == 'b' || key == 'B') {
            m_keyLookBack = false;
        }
    }
}

int MenuManager::RunLoop()
{
    m_running = true;
    m_returnCode = 0;

    // Set 640x480 viewport
    THRASH_clip(0, 0, 640, 480);

    uint32_t lastTick = Timer_GetTicksMs();

    while (m_running) {
        uint32_t curTick = Timer_GetTicksMs();
        uint32_t dt = curTick - lastTick;
        lastTick = curTick;
        m_cursorBlinkTimer += dt;

        // Process OS input messages
#if defined(_WIN32)
        MSG msg;
        while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                m_running = false;
                m_returnCode = 1;
                break;
            }
            if (msg.message == WM_MOUSEMOVE) {
                int mx = (int)(short)LOWORD(msg.lParam);
                int my = (int)(short)HIWORD(msg.lParam);
                HandleMouseMove(mx, my);
            } else if (msg.message == WM_LBUTTONDOWN) {
                int mx = (int)(short)LOWORD(msg.lParam);
                int my = (int)(short)HIWORD(msg.lParam);
                HandleMouseDown(0, mx, my);
            } else if (msg.message == WM_LBUTTONUP) {
                int mx = (int)(short)LOWORD(msg.lParam);
                int my = (int)(short)HIWORD(msg.lParam);
                HandleMouseUp(0, mx, my);
            } else if (msg.message == WM_CHAR) {
                char ch = (char)msg.wParam;
                HandleCharInput(ch);
            } else if (msg.message == WM_KEYDOWN) {
                HandleKeyDown((int)msg.wParam);
            } else if (msg.message == WM_KEYUP) {
                HandleKeyUp((int)msg.wParam);
            }
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
#else
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                m_running = false;
                m_returnCode = 1;
                break;
            } else if (ev.type == SDL_MOUSEMOTION) {
                HandleMouseMove(ev.motion.x, ev.motion.y);
            } else if (ev.type == SDL_MOUSEBUTTONDOWN) {
                HandleMouseDown(ev.button.button, ev.button.x, ev.button.y);
            } else if (ev.type == SDL_MOUSEBUTTONUP) {
                HandleMouseUp(ev.button.button, ev.button.x, ev.button.y);
            } else if (ev.type == SDL_TEXTINPUT) {
                for (const char *p = ev.text.text; *p; ++p) {
                    HandleCharInput(*p);
                }
            } else if (ev.type == SDL_KEYDOWN) {
                int key = ev.key.keysym.sym;
                if (key == SDLK_BACKSPACE) HandleKeyDown(8);
                else if (key == SDLK_RETURN || key == SDLK_KP_ENTER) HandleKeyDown(13);
                else if (key == SDLK_ESCAPE) HandleKeyDown(27);
                else HandleKeyDown(key);
            } else if (ev.type == SDL_KEYUP) {
                int key = ev.key.keysym.sym;
                if (key == SDLK_BACKSPACE) HandleKeyUp(8);
                else if (key == SDLK_RETURN || key == SDLK_KP_ENTER) HandleKeyUp(13);
                else if (key == SDLK_ESCAPE) HandleKeyUp(27);
                else HandleKeyUp(key);
            }
        }
#endif

        if (!m_running) break;

        const char *tMx = getenv("NFS5_TEST_MOUSE_X");
        const char *tMy = getenv("NFS5_TEST_MOUSE_Y");
        const char *tMd = getenv("NFS5_TEST_MOUSE_DOWN");
        if (tMx || tMy) {
            int mx = tMx ? atoi(tMx) : m_mouseX;
            int my = tMy ? atoi(tMy) : m_mouseY;
            HandleMouseMove(mx, my);
        }
        if (tMd) m_mouseDown = (atoi(tMd) != 0);

        // Render frame
        THRASH_clearwindow();

        if (m_state == SCREEN_RACE_LOADING) {
            RenderRaceLoadingScreen();
            RenderCursor();
        } else if (m_state == SCREEN_IN_RACE) {
            RenderInRaceScreen(m_racePaused ? 0.0f : (float)dt / 1000.0f);
            if (m_state == SCREEN_IN_RACE) {
                RenderInRaceHUD();
                if (m_racePaused) {
                    RenderInRacePauseOverlay();
                    RenderCursor();
                }
            } else if (m_state == SCREEN_RACE_RESULTS) {
                RenderMainMenuBackground();
                RenderPopupCircle();
                RenderRaceResultsUI();
                RenderBottomBar();
                RenderCursor();
            }
        } else {
            // 1. Authentic Garage Backdrop
            if (m_state != SCREEN_QUICK_RACE) {
                RenderMainMenuBackground();
            } else {
                FEGarage3D_Render(0.016f);
            }

            // 2. Central Circle / Overlay
            if (m_state == SCREEN_MAIN_MENU) {
                RenderMovieCircle();
            } else if (m_state == SCREEN_OPTIONS) {
                // Options replaces popup circle with its own full panel
                RenderOptionsUI();
            } else if (m_state == SCREEN_EXIT_CONFIRM) {
                // Exit confirm: popup circle + dialog overlay
                RenderPopupCircle();
                RenderExitConfirmUI();
            } else if (m_state != SCREEN_QUICK_RACE) {
                // Central PopUp circle disc (PopUp.fsh)
                RenderPopupCircle();
            }

            // 4. Modal Dialog UI
            if (m_state == SCREEN_SELECT_NAME) {
                RenderSelectNameUI();
            } else if (m_state == SCREEN_CREATE_PLAYER) {
                RenderCreatePlayerUI();
            } else if (m_state == SCREEN_SINGLEPLAYER) {
                RenderSinglePlayerUI();
            } else if (m_state == SCREEN_QUICK_RACE) {
                RenderQuickRaceUI();
            } else if (m_state == SCREEN_QUICK_RACE_SETTINGS) {
                RenderQuickRaceSettingsUI();
            } else if (m_state == SCREEN_RACE_RESULTS) {
                RenderRaceResultsUI();
            } else if (m_state == SCREEN_CREDITS) {
                RenderCreditsUI();
            } else if (m_state == SCREEN_CHRONICLE) {
                RenderChronicleUI();
            }

            // Main Menu notice modal for modes requiring full career / network lobby
            if (m_state == SCREEN_MAIN_MENU && m_mainNoticeActive) {
                DrawGouraudQuad(160.0f, 185.0f, 320.0f, 120.0f, 0xF0E8D89C, 0xF0E8D89C, 0xF0C8AC5E, 0xF0C8AC5E);
                DrawOutlineRect(160.0f, 185.0f, 320.0f, 120.0f, 0xFF000000);
                FFNFont *f8 = LoadFont("Univers8b.ffn");
                FFNFont *f7 = LoadFont("Univers7b.ffn");
                if (f8) DrawString(f8, 320, 198, m_mainNoticeTitle.c_str(), 0xFF700000, 1);
                if (f7) DrawString(f7, 320, 228, m_mainNoticeBody.c_str(), 0xFF100804, 1);
                bool hovOk = (m_mouseX >= 280 && m_mouseX <= 360 && m_mouseY >= 270 && m_mouseY <= 290);
                RenderWinePlate(280.0f, 270.0f, 80.0f, 20.0f, hovOk);
                if (f7) DrawString(f7, 320, 275, "ok", hovOk ? 0xFF000000 : 0xFFFFFFFF, 1);
            }

            // 5. Bottom bar ("back", "RACE", "options...", "exit")
            RenderBottomBar();

            // 6. Tooltips for Select User and Main Menu
            if (m_state == SCREEN_SELECT_NAME) {
                if (m_mouseX >= 245 && m_mouseX <= 245 + 152 && m_mouseY >= 392 && m_mouseY <= 392 + 18) {
                    DrawTooltip(320, 414, GetLocalizedString(10118, "Select player profile and continue playing"));
                }
            } else if (m_state == SCREEN_MAIN_MENU && !m_mainNoticeActive) {
                if (m_hoverMenuButton >= 0 && m_hoverMenuButton < 8) {
                    static const char *s_mainTips[8] = {
                        "Play singleplayer races and quick race",
                        "Race opponents over LAN / Internet",
                        "Test Porsche prototypes as a factory driver",
                        "Buy, tune and race through Porsche eras",
                        "Explore Porsche history from 1948 to 2000",
                        "Load or create a driver profile",
                        "Watch saved race replays",
                        "View the Porsche Unleashed development team"
                    };
                    DrawTooltip(320, 418, s_mainTips[m_hoverMenuButton]);
                }
            }

            // 7. Software mouse cursor (menus only)
            if (m_state != SCREEN_IN_RACE) {
                RenderCursor();
            }
        }

        const char *dumpPath = getenv("NFS5_DUMP_FRAME");
        if (dumpPath) {
            static int s_dumpFrameCount = 0;
            s_dumpFrameCount++;
            if (s_dumpFrameCount >= 15) {
                std::vector<uint8_t> pixels(640 * 480 * 3);
                glReadBuffer(GL_BACK);
                glReadPixels(0, 0, 640, 480, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());
                GLenum err = glGetError();
                size_t nonZero = 0;
                for (uint8_t b : pixels) if (b > 0) nonZero++;
                printf("NFS5: Dump frame %d: err=%d, nonZero=%zu\n", s_dumpFrameCount, (int)err, nonZero);
                FILE *fp = fopen(dumpPath, "wb");
                if (fp) {
                    fprintf(fp, "P6\n640 480\n255\n");
                    for (int y = 479; y >= 0; --y) {
                        fwrite(&pixels[y * 640 * 3], 1, 640 * 3, fp);
                    }
                    fclose(fp);
                    printf("NFS5: Dumped frame to %s\n", dumpPath);
                }
                exit(0);
            }
        }

        // Page flip
        THRASH_pageflip();

        // Regulate frame rate to 60 FPS
        Timer_LimitFPS(60);
    }

    return m_returnCode;
}

} // namespace FERT

extern "C" {

void FELayout_Init(void)
{
    FERT::MenuManager::Instance().Init();
}

void FELayout_Shutdown(void)
{
    FERT::MenuManager::Instance().Shutdown();
}

int FELayout_RunMenu(void)
{
    FERT::MenuManager::Instance().Init();
    return FERT::MenuManager::Instance().RunLoop();
}

}
