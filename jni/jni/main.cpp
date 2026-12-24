#include <stdint.h>
#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/config.h>
#include <cleo.h>

MYMODCFGNAME(net.custom.deadeye, Deadeye 64bit, 1.0, Custom, Deadeye)

BEGIN_DEPLIST()
    ADD_DEPENDENCY(net.rusjj.aml)
END_DEPLIST()

static cleo_ifs_t* cleo = nullptr;
static bool gOpcodeRegistered = false;

static float gSlowMoSpeed = 0.25f;
static int   gMaxTargets = 4;
static int   gDurationTicks = 125;
static float gScanRadius = 55.0f;
static int   gHudWidgetID = 37;

static void LoadDeadeyeConfig()
{
    gSlowMoSpeed = cfg->GetFloat("SlowMoSpeed", 0.25f, "Settings");
    if (gSlowMoSpeed < 0.10f) gSlowMoSpeed = 0.10f;
    if (gSlowMoSpeed > 0.80f) gSlowMoSpeed = 0.80f;
    cfg->SetFloat("SlowMoSpeed", gSlowMoSpeed, "Settings");

    gMaxTargets = cfg->GetInt("MaxTargets", 4, "Settings");
    if (gMaxTargets < 1) gMaxTargets = 1;
    if (gMaxTargets > 4) gMaxTargets = 4;
    cfg->SetInt("MaxTargets", gMaxTargets, "Settings");

    int durationSec = cfg->GetInt("DurationSeconds", 5, "Settings");
    if (durationSec < 1) durationSec = 1;
    if (durationSec > 15) durationSec = 15;
    cfg->SetInt("DurationSeconds", durationSec, "Settings");

    gScanRadius = cfg->GetFloat("ScanRadius", 55.0f, "Settings");
    if (gScanRadius < 15.0f) gScanRadius = 15.0f;
    if (gScanRadius > 120.0f) gScanRadius = 120.0f;
    cfg->SetFloat("ScanRadius", gScanRadius, "Settings");

    gHudWidgetID = cfg->GetInt("HudWidgetID", 37, "Settings");
    if (gHudWidgetID < 1) gHudWidgetID = 1;
    if (gHudWidgetID > 200) gHudWidgetID = 200;
    cfg->SetInt("HudWidgetID", gHudWidgetID, "Settings");

    cfg->Save();

    float realMsPerTick = 10.0f / gSlowMoSpeed;
    gDurationTicks = (int)((durationSec * 1000.0f) / realMsPerTick);
    if (gDurationTicks < 10) gDurationTicks = 10;
}

static void Opcode_GetDeadeyeConfig(void* handle, uint32_t* ip, uint16_t opcode, const char* name)
{
    if (!cleo) return;
    cleo->GetPointerToScriptVar(handle)->f = gSlowMoSpeed;
    cleo->GetPointerToScriptVar(handle)->i = gMaxTargets;
    cleo->GetPointerToScriptVar(handle)->i = gDurationTicks;
    cleo->GetPointerToScriptVar(handle)->f = gScanRadius;
    cleo->GetPointerToScriptVar(handle)->i = gHudWidgetID;
}

static void TryInitCleoBridge()
{
    if (gOpcodeRegistered) return;
    cleo = (cleo_ifs_t*)GetInterface("CLEO");
    if (cleo)
    {
        cleo->RegisterOpcode(0x0D01, Opcode_GetDeadeyeConfig);
        gOpcodeRegistered = true;
        logger->Info("Deadeye 64-bit CLEO bridge registered (0x0D01).");
    }
}

ON_MOD_PRELOAD()
{
    logger->SetTag("Deadeye64");
}

ON_MOD_LOAD()
{
    LoadDeadeyeConfig();
    TryInitCleoBridge();
}

ON_ALL_MODS_LOAD()
{
    TryInitCleoBridge();
}
