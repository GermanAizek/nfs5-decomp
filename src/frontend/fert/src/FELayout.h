// CD:\NFS\NFS5\frontend\fert\src\FELayout.h
#ifndef FRONTEND_FERT_FELAYOUT_H
#define FRONTEND_FERT_FELAYOUT_H

#include <string>
#include <vector>
#include <map>
#include <cstdint>

#ifdef __cplusplus
extern "C" {
#endif

/* Initialize the Frontend layout subsystem */
void FELayout_Init(void);

/* Shutdown and free all allocated textures and fonts */
void FELayout_Shutdown(void);

/* Main frontend menu loop: displays selectname.lay -> createplayer.lay.
 * Returns 0 to continue into race/world, 1 to quit game. */
int FELayout_RunMenu(void);

#ifdef __cplusplus
}
#endif

namespace FERT {

enum ScreenState {
    SCREEN_SELECT_NAME = 0,
    SCREEN_CREATE_PLAYER = 1,
    SCREEN_MAIN_MENU = 2,
    SCREEN_SINGLEPLAYER = 3,
    SCREEN_QUICK_RACE = 4,
    SCREEN_EXIT_CONFIRM = 5,   // "Are you sure you wish to exit to system?" dialog
    SCREEN_OPTIONS = 6,        // Options screen (audio/controllers/cameras/graphics/display tabs)
    SCREEN_RACE_LOADING = 7,   // Normandie loading screen with route map and progress bar
    SCREEN_IN_RACE = 8,        // Authentic 3D in-race gameplay and HUD
    SCREEN_QUICK_RACE_SETTINGS = 9, // Quick Race settings modal/screen (settings.lay)
    SCREEN_RACE_RESULTS = 10,       // Post-race results & standings summary screen
    SCREEN_CREDITS = 11,            // Development team credits screen (credits.lay)
    SCREEN_CHRONICLE = 12           // Porsche historical timeline screen (timeline)
};

struct PlayerProfile {
    std::string name;
    int avatarIndex;
};

struct FFNFont {
    struct Glyph {
        uint16_t ch;
        uint8_t w;
        uint8_t h;
        uint16_t u;
        uint16_t v;
        uint8_t adv;
        int8_t bx;
        int8_t by;
    };

    std::string path;
    int atlas_w;
    int atlas_h;
    void *thrash_tex;
    Glyph glyphs[256];
    bool loaded;

    FFNFont() : atlas_w(0), atlas_h(0), thrash_tex(nullptr), loaded(false) {
        for (int i = 0; i < 256; ++i) {
            glyphs[i].ch = (uint16_t)i;
            glyphs[i].w = 0;
            glyphs[i].h = 0;
            glyphs[i].u = 0;
            glyphs[i].v = 0;
            glyphs[i].adv = 0;
            glyphs[i].bx = 0;
            glyphs[i].by = 0;
        }
    }
};

struct ControlDef {
    std::string sectionName;
    std::string typeId;       // e.g. "NFS5.GOURAUDBOX", "REAL.LABEL", "NFS5.GOTOBUTTON", etc.
    std::string name;         // e.g. "ID_CREATEBUTTON"
    int x, y;
    int width, height;
    uint32_t color;
    uint32_t cUL, cUR, cBL, cBR;
    int horizontal;
    std::string fontPathName;
    int stringID;
    int align;                // 0: left, 1: center, 2: right
    std::string destination;
    std::string callback;
    std::string shapePathName;
    int shapeIndex;
    int flip;
    int ournumber;
    int stemleftheight;
    int stemrightheight;
    uint32_t mainColor;
    uint32_t hoverColor;
    uint32_t disabledColor;
};

struct LayoutDef {
    std::string filename;
    std::string screenType;
    std::vector<ControlDef> controls;
};

struct InRaceOpponent {
    char name[32];
    uint32_t color;        // Swatch & car color
    float trackDist;       // Meters along track from start line
    float lateralOffset;   // Road lateral position (-1.0 to 1.0)
    float speedKmh;        // Current speed
    float targetSpeedKmh;  // Target cruising speed
    float splitDiff;       // Time difference to player in seconds
    int currentRank;       // 1..8
    bool isPlayer;         // true for player
};

class MenuManager {
public:
    static MenuManager& Instance();

    void Init();
    void Shutdown();

    int RunLoop();

    void SetState(ScreenState newState);
    ScreenState GetState() const { return m_state; }

    const std::vector<PlayerProfile>& GetProfiles() const { return m_profiles; }
    int GetSelectedProfileIndex() const { return m_selectedProfile; }
    void SelectProfile(int index);
    void RemoveCurrentProfile();
    void AddProfile(const std::string &name, int avatarIndex);

    void HandleMouseMove(int x, int y);
    void HandleMouseDown(int button, int x, int y);
    void HandleMouseUp(int button, int x, int y);
    void HandleCharInput(char ch);
    void HandleKeyDown(int key);
    void HandleKeyUp(int key);

    int GetHoverMenuButton() const { return m_hoverMenuButton; }
    int GetHoverSingleplayerButton() const { return m_hoverSingleplayerButton; }
    int GetHoverQuickRaceControl() const { return m_hoverQuickRaceControl; }
    int GetDifficulty() const { return m_difficulty; }
    void SetDifficulty(int d) { m_difficulty = d; }
    int GetReturnCode() const { return m_returnCode; }
    bool IsRunning() const { return m_running; }
    void SetRunning(bool r) { m_running = r; }

    int GetQuickRaceCarIndex() const { return m_quickRaceCarIndex; }
    int GetQuickRaceColorIndex() const { return m_quickRaceColorIndex; }
    int GetQuickRaceLocationIndex() const { return m_quickRaceLocationIndex; }
    int GetQuickRaceOpponentsCount() const { return m_quickRaceOpponentsCount; }
    void SetQuickRaceCarIndex(int idx) { m_quickRaceCarIndex = idx; }
    void SetQuickRaceColorIndex(int idx);
    void SetQuickRaceLocationIndex(int idx) { m_quickRaceLocationIndex = idx; }
    void SetQuickRaceOpponentsCount(int cnt) { m_quickRaceOpponentsCount = cnt; }
    bool IsRemoveConfirmOpen() const { return m_showRemoveConfirm; }
    bool IsDifficultyDropdownOpen() const { return m_difficultyDropdownOpen; }
    int GetHoverDifficultyOption() const { return m_hoverDifficultyOption; }
    bool IsColorDropdownOpen() const { return m_colorDropdownOpen; }
    int GetHoverColorOption() const { return m_hoverColorOption; }
    int GetOptionsTab() const { return m_optionsTab; }
    void SetOptionsTab(int t) { m_optionsTab = t; }
    int GetHoverOptionsTab() const { return m_hoverOptionsTab; }
    int GetOptionsSubTab() const { return m_optionsSubTab; }
    void SetOptionsSubTab(int s) { m_optionsSubTab = s; }
    int GetSelectedCamera() const { return m_selectedCamera; }
    void SetSelectedCamera(int c) { m_selectedCamera = c; }
    int GetOptScreenSize() const { return m_optScreenSize; }
    int GetOptWideScreen() const { return m_optWideScreen; }
    int GetOptScreenLayout() const { return m_optScreenLayout; }
    int GetOptGamma() const { return m_optGamma; }

private:
    MenuManager();
    ~MenuManager();

    bool LoadLayout(const std::string &filename, LayoutDef &outLayout);
    FFNFont* LoadFont(const std::string &path);
    void* LoadTextureFSH(const std::string &path, int shapeIndex, int *outW = nullptr, int *outH = nullptr);
    const char* GetLocalizedString(int stringID, const char *fallback = "");

    void RenderLayout(const LayoutDef &layout);
    void RenderMainMenuBackground();
    void RenderPopupCircle();
    void RenderMovieCircle();
    void RenderButtonPlate(float x, float y, float w, float h, bool hover, bool active = true);
    void RenderSelectNameUI();
    void RenderCreatePlayerUI();
    void RenderSinglePlayerUI();
    void RenderQuickRaceUI();
    void RenderExitConfirmUI();
    void RenderOptionsUI();
    void RenderOptionsTopTabs();
    void RenderOptionsTooltip();
    void RenderAudioTab();
    void RenderControllersTab();
    void RenderCamerasTab();
    void RenderGraphicsTab();
    void RenderDisplayTab();
    void RenderBottomBar();
    void RenderCursor();
    void RenderRaceLoadingScreen();
    void DrawTooltip(int x, int y, const char *text);

    void DrawString(FFNFont *font, int x, int y, const char *text, uint32_t color, int align = 0);
    int GetStringWidth(FFNFont *font, const char *text);

    ScreenState m_state;
    bool m_running;
    int m_returnCode;

    // Layout definitions
    LayoutDef m_gameSetupLay;
    LayoutDef m_screenMovieOvalLay;
    LayoutDef m_screenOptionOvalLay;
    LayoutDef m_bottomBarLay;
    LayoutDef m_selectNameLay;
    LayoutDef m_createPlayerLay;
    LayoutDef m_singlePlayerLay;
    LayoutDef m_quickRaceLay;

    // Background texture
    void *m_garageBgTex;

    void LoadLocFile(const char *path);

    // Fonts cache
    std::map<std::string, FFNFont> m_fonts;

    // Profiles
    std::vector<PlayerProfile> m_profiles;
    int m_selectedProfile;

    // Create player temporary state
    std::string m_newPlayerName;
    int m_newPlayerAvatar;
    uint32_t m_cursorBlinkTimer;

    // Singleplayer menu state
    int m_difficulty; // 0=beginner, 1=advanced, 2=expert
    int m_hoverSingleplayerButton; // -1=none, 0=diff, 1=quick race, 2=cancel
    bool m_difficultyDropdownOpen;
    int m_hoverDifficultyOption; // -1 or 0, 1, 2

    // Quick race menu state
    int m_quickRaceCarIndex;
    int m_quickRaceColorIndex;
    int m_quickRaceLocationIndex;
    int m_quickRaceOpponentsCount;
    int m_hoverQuickRaceControl; // -1=none, 0=car, 1=color, 2=settings, 3=location, 4=opponents
    bool m_colorDropdownOpen;
    int m_hoverColorOption; // -1 or 0..9

    // Profile remove confirm dialog state
    bool m_showRemoveConfirm;
    int m_hoverRemoveConfirmButton; // -1=none, 0=ok, 1=cancel

    // Dynamic cursor shape
    int m_activeCursorShape;
    int m_cursorHotX;
    int m_cursorHotY;

    // Mouse state
    int m_mouseX;
    int m_mouseY;
    bool m_mouseDown;
    bool m_isDraggingCar;
    int m_dragStartX;
    int m_dragStartY;
    int m_dragLastX;
    int m_dragLastY;
    int m_dragDist;

    // Textures cache
    std::map<std::string, void*> m_textureCache;
    std::map<std::string, std::pair<int, int>> m_textureSizes;

    // Localized strings cache
    std::map<int, std::string> m_locStrings;

    int m_hoverMenuButton; // 0..7 or -1

    // Exit-confirm dialog state
    ScreenState m_exitConfirmPrevState;   // screen to return to on cancel
    int m_hoverExitConfirmButton;         // -1=none, 0=ok, 1=cancel

    // Options screen state
    int m_optionsTab;         // 0=audio, 1=controllers, 2=cameras, 3=graphics, 4=display
    int m_hoverOptionsTab;    // -1=none, 0..4=tab index
    int m_optionsSubTab;      // For controllers: 0=gamectrl, 1=fluff, 2=ff, 3=predef, 4=deadzone
                              // For graphics: 0=settings, 1=advsettings
    int m_hoverOptionsSubTab; // -1=none, 0..4
    ScreenState m_optionsPrevState;       // screen to return to on back

    // Audio settings values (0..100)
    int m_optVolMusic;
    int m_optVolSfx;
    int m_optVolEngine;
    int m_optVolSpeech;
    int m_optVolAmbient;
    bool m_opt3DAudio;
    int m_optAudioQuality; // 0=low, 1=medium, 2=high
    int m_cdPlayerState;   // 0=stopped, 1=playing, 2=paused

    // Cameras tab state
    int m_selectedCamera;  // 0..3 (camera 1, 2, 3, 4)
    int m_hoverCamera;     // -1 or 0..3

    // Graphics tab settings
    int m_optScreenSize;   // 0=640x480x16, 1=800x600x16, 2=1024x768x16, 3=1280x1024x16, 4=640x480x32, 5=800x600x32, 6=1024x768x32
    int m_optWideScreen;   // 0=off, 1=on
    int m_optCarDetail;    // 0=low, 1=medium, 2=high
    int m_optCarLighting;  // 0=low, 1=medium, 2=high
    int m_optWorldQuality; // 0=low, 1=medium, 2=high
    int m_optViewDistance; // 0=low, 1=medium, 2=high
    int m_optHeadlights;   // 0=vertex, 1=projected
    int m_optLensFlare;    // 0=off, 1=on
    int m_optSkyRendering; // 0=low, 1=normal, 2=high
    int m_optGamma;        // 0..100 (default 25)
    int m_hoverGraphicsRow;// -1 or row index

    // Display tab settings (14 options)
    int m_optScreenLayout;    // 0=config 1, 1=config 2, 2=config 3
    int m_optSpeedometer;     // 0=analog, 1=digital, 2=off
    int m_optSpeedUnits;      // 0=km/h, 1=mph
    int m_optTachometer;      // 0=analog, 1=digital, 2=off
    int m_optDamageDisplay;   // 0=bar graph, 1=car icon, 2=off
    int m_optMapRadar;        // 0=rotating, 1=fixed, 2=off
    int m_optMapScale;        // 0=default, 1=close, 2=far
    int m_optRearViewMirror;  // 0=off, 1=on
    int m_optOpponentList;    // 0=time, 1=distance, 2=off
    int m_optSplitTime;       // 0=record lap, 1=session best, 2=off
    int m_optTranslucency;    // 0=off, 1=low, 2=high
    int m_optHudColor;        // 0=red, 1=blue, 2=green, 3=yellow, 4=white
    int m_optRecordTime;      // 0=off, 1=on
    int m_optGear;            // 0=off, 1=on
    int m_hoverDisplayRow;    // -1 or 0..13

    // Controllers tab state
    int m_hoverControllerRow; // -1 or 0..11

    // Slider dragging state
    int m_draggingSlider;  // -1=none, 0..4=audio volume sliders, 5=gamma slider
    int m_sliderDragStartX;

    // Race loading & in-race simulation state
    float m_raceLoadingProgress;
    uint32_t m_raceLoadingStartTick;
    float m_inRaceTime;
    float m_playerCarSpeed;
    float m_playerCarRPM;
    int   m_playerCarGear;
    float m_playerCarX;
    float m_playerCarZ;
    float m_playerCarSteer;
    bool  m_keyAccelerate;
    bool  m_keyBrake;
    bool  m_keySteerLeft;
    bool  m_keySteerRight;
    int   m_cameraMode; // 0=Chase, 1=Hood, 2=Cockpit

    // Countdown & HUD simulation
    bool  m_raceCountdownActive;
    float m_raceCountdownTimer;
    int   m_raceCountdownDigit;
    float m_damageDrivetrain;
    float m_damageSteering;
    float m_damageBody;
    float m_damageHandling;
    bool  m_wrongWayActive;
    float m_wrongWayBlink;
    float m_headBobX;
    float m_headBobY;
    float m_collisionImpact;
    bool  m_raceCinematicActive;
    float m_raceCinematicTime;
    float m_playerWheelRot;
    float m_camX, m_camY, m_camZ;
    float m_camLookX, m_camLookY, m_camLookZ;
    bool  m_camInitialized;

    // In-Race dynamic 8-car opponents and leaderboard
    InRaceOpponent m_opponents[7];
    int   m_playerRank;

    // Quick Race Settings (FEDATA/Layouts/settings.lay)
    bool  m_raceManualTrans = false;
    bool  m_raceABS = true;
    bool  m_raceTractionCtrl = true;
    bool  m_raceRoofOpen = false;
    int   m_raceDamageMode = 2; // 0=Off, 1=Visual, 2=Full
    int   m_raceTotalLaps = 2;
    int   m_hoverSettingsRow = -1;

    // In-Race Pause Menu & Options roundtrip (FUN_004152c0)
    bool  m_racePaused = false;
    bool  m_racePauseConfirmQuit = false;
    int   m_hoverPauseItem = -1;
    int   m_hoverPauseConfirmItem = -1;
    ScreenState m_optionsReturnState = SCREEN_MAIN_MENU;

    // Lap timing, finish, results, and assists/audio state
    int   m_playerLap = 1;
    float m_currentLapTime = 0.0f;
    float m_bestLapTime = 0.0f;
    float m_lastLapTime = 0.0f;
    float m_splitDisplayTimer = 0.0f;
    bool  m_raceFinished = false;
    float m_raceFinishTimer = 0.0f;
    int   m_hoverResultsButton = -1;
    bool  m_keyLookBack = false;
    float m_carResetCooldown = 0.0f;
    float m_lastShiftTime = 0.0f;
    int   m_lastCountdownTone = -1;
    float m_engineAudioAccum = 0.0f;
    float m_surfaceFriction = 1.0f;

    // Main Menu interactive sub-screens & notice modal
    bool  m_mainNoticeActive = false;
    std::string m_mainNoticeTitle;
    std::string m_mainNoticeBody;
    float m_creditsScrollY = 0.0f;
    int   m_chronicleEra = 0;
    int   m_hoverChronicleBtn = -1;
    std::vector<std::string> m_creditsLines;

    // Quick Race dropdowns & track direction setup
    bool  m_carDropdownOpen = false;
    int   m_hoverCarOption = -1;
    bool  m_trackDropdownOpen = false;
    int   m_hoverTrackOption = -1;
    bool  m_oppDropdownOpen = false;
    int   m_hoverOppOption = -1;
    bool  m_raceReverse = false;

    // Key bindings (Controllers tab) & hover SFX dedup
    int   m_keyBindings[10] = {0};
    int   m_rebindingRow = -1;
    int   m_lastHoverSig = -1;

    void RenderQuickRaceSettingsUI();
    void RenderInRacePauseOverlay();
    void RenderRaceResultsUI();
    void RenderCreditsUI();
    void RenderChronicleUI();
    void ApplyAudioSettings();
    void ResetKeyBindings();
    void CheckHoverAudio();
    void UpdateRaceGameplay(float dt);
    void HandleGearShift(int delta);
    void ResetPlayerCarToTrack();
    void CompleteRaceNow();

public:
    bool  IsRaceReverse() const { return m_raceReverse; }
    void  SetRaceReverse(bool v) { m_raceReverse = v; }
    int   GetKeyBinding(int action) const { return (action >= 0 && action < 10) ? m_keyBindings[action] : 0; }
    void  SetKeyBinding(int action, int key) { if (action >= 0 && action < 10) m_keyBindings[action] = key; }
    int   GetChronicleEra() const { return m_chronicleEra; }
    void  SetChronicleEra(int era) { m_chronicleEra = (era < 0) ? 0 : (era > 4 ? 4 : era); }
    bool  IsRaceManualTrans() const { return m_raceManualTrans; }
    void  SetRaceManualTrans(bool v) { m_raceManualTrans = v; }
    bool  IsRaceABS() const { return m_raceABS; }
    void  SetRaceABS(bool v) { m_raceABS = v; }
    bool  IsRaceTractionCtrl() const { return m_raceTractionCtrl; }
    void  SetRaceTractionCtrl(bool v) { m_raceTractionCtrl = v; }
    bool  IsRaceRoofOpen() const { return m_raceRoofOpen; }
    void  SetRaceRoofOpen(bool v) { m_raceRoofOpen = v; }
    int   GetRaceDamageMode() const { return m_raceDamageMode; }
    void  SetRaceDamageMode(int mode) { m_raceDamageMode = mode % 3; }
    int   GetRaceTotalLaps() const { return m_raceTotalLaps; }
    void  SetRaceTotalLaps(int laps) { if (laps >= 1 && laps <= 8) m_raceTotalLaps = laps; }
    bool  IsRacePaused() const { return m_racePaused; }
    bool  IsRacePauseConfirmQuit() const { return m_racePauseConfirmQuit; }
    int   GetPlayerLap() const { return m_playerLap; }
    float GetInRaceTime() const { return m_inRaceTime; }
    float GetCurrentLapTime() const { return m_currentLapTime; }
    float GetBestLapTime() const { return m_bestLapTime; }
    bool  IsRaceFinished() const { return m_raceFinished; }
    int   GetPlayerCarGear() const { return m_playerCarGear; }
    float GetPlayerCarSpeed() const { return m_playerCarSpeed; }
    float GetPlayerCarRPM() const { return m_playerCarRPM; }
    float GetPlayerCarX() const { return m_playerCarX; }
    float GetPlayerCarZ() const { return m_playerCarZ; }
    float GetSurfaceFriction() const { return m_surfaceFriction; }
    void  SetSurfaceFriction(float f) { m_surfaceFriction = f; }
private:
    void  InitInRaceOpponents();
    void  UpdateInRaceOpponents(float dt);
    void  UpdateLeaderboardRanks();
    void  DrawCornerBrackets(float cx, float cy, float w, float h, float tickLen, uint32_t color);

public:
    uint32_t GetCurrentCarColor() const;
    int   GetPlayerRaceRank() const { return m_playerRank; }
    int   GetOpponentsCount() const { return m_quickRaceOpponentsCount; }
    const InRaceOpponent& GetOpponent(int idx) const { return m_opponents[idx]; }
    void  SetInRaceOpponentDist(int idx, float dist) { if (idx >= 0 && idx < 7) { m_opponents[idx].trackDist = dist; UpdateLeaderboardRanks(); } }
    void  SetPlayerCarZ(float z) { m_playerCarZ = z; UpdateLeaderboardRanks(); }
    float GetDamageDrivetrain() const { return m_damageDrivetrain; }
    float GetDamageSteering() const { return m_damageSteering; }
    float GetDamageBody() const { return m_damageBody; }
    float GetDamageHandling() const { return m_damageHandling; }
    bool  IsWrongWayActive() const { return m_wrongWayActive; }
    int   GetRaceCountdownDigit() const { return m_raceCountdownDigit; }
    int   GetCameraMode() const { return m_cameraMode; }
    void  SetCameraMode(int mode) { m_cameraMode = mode; }
    void  ApplyCollisionDamage(float impact);
    void  RenderInRaceScreen(float dt);
    void  RenderInRaceHUD();
};

} // namespace FERT

#endif // FRONTEND_FERT_FELAYOUT_H
