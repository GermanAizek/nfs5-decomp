/* D:\Nfs\Nfs5\game\Common\Car\physics_parts.c */
#include "physics_parts.h"
#include "vfs.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static float g_partsHealth[16] = {1.0f};
static float g_enginePower = 300.0f;
static PhysPartsSimData g_simData;

static float ReadFloatLE(const uint8_t *buf, size_t off)
{
    float v = 0.0f;
    memcpy(&v, buf + off, sizeof(float));
    return v;
}

static int32_t ReadIntLE(const uint8_t *buf, size_t off)
{
    int32_t v = 0;
    memcpy(&v, buf + off, sizeof(int32_t));
    return v;
}

static void PhysParts_InitDefaultSim(const char *name)
{
    static const float s_defaultGears[8] = { 0.0f, 3.818f, 2.150f, 1.560f, 1.242f, 1.024f, 0.820f, 0.0f };
    static const float s_defaultTorque[15] = {
        122.0f, 138.0f, 150.0f, 165.0f, 201.0f, 209.0f, 209.0f, 209.0f,
        224.0f, 240.0f, 243.0f, 240.0f, 232.0f, 207.0f, 161.0f
    };
    memset(&g_simData, 0, sizeof(g_simData));
    snprintf(g_simData.carName, sizeof(g_simData.carName), "%s", name ? name : "Carrera 3.6L");
    g_simData.massKg = 1370.0f;
    g_simData.wheelbaseMm = 2272.0f;
    g_simData.numGears = 6;
    g_simData.reverseRatio = -2.857f;
    memcpy(g_simData.gearRatios, s_defaultGears, sizeof(s_defaultGears));
    g_simData.finalDrive = 3.444f;
    g_simData.maxSpeedKmh = 245.0f;
    g_simData.redlineRpm = 6700.0f;
    memcpy(g_simData.torqueCurve, s_defaultTorque, sizeof(s_defaultTorque));
    g_simData.loaded = 1;
}

void PhysParts_Init(void)
{
    for (int i = 0; i < 16; i++) {
        g_partsHealth[i] = 1.0f;
    }
    g_enginePower = 300.0f;
    PhysParts_InitDefaultSim("993coupe36");
}

int PhysParts_LoadSimFile(const char *carName)
{
    if (!carName || !carName[0]) {
        PhysParts_InitDefaultSim("default");
        return 1;
    }

    int isTurbo = (strstr(carName, "turbo") != NULL || strstr(carName, "Turbo") != NULL);
    char path[256];
    if (strstr(carName, ".sim") != NULL || strchr(carName, '/') != NULL) {
        snprintf(path, sizeof(path), "%s", carName);
    } else {
        snprintf(path, sizeof(path), "GameData/Simulation/CarData/%s.sim", carName);
    }

    size_t sz = 0;
    uint8_t *raw = (uint8_t*)VFS_ReadFile(path, &sz);
    if (!raw && isTurbo) {
        /* Demo CarData lacks 993turbo.sim; derive twin-turbo curves from 993coupe4S36.sim */
        raw = (uint8_t*)VFS_ReadFile("GameData/Simulation/CarData/993coupe4S36.sim", &sz);
    }
    if (!raw) {
        raw = (uint8_t*)VFS_ReadFile("GameData/Simulation/CarData/default.sim", &sz);
    }

    if (raw && sz >= 0xD8) {
        memset(&g_simData, 0, sizeof(g_simData));
        memcpy(g_simData.carName, raw + 0x08, 63);
        g_simData.carName[63] = '\0';
        g_simData.massKg = ReadFloatLE(raw, 0x40);
        g_simData.wheelbaseMm = ReadFloatLE(raw, 0x44);
        g_simData.numGears = ReadIntLE(raw, 0x50);
        if (g_simData.numGears < 4 || g_simData.numGears > 7) g_simData.numGears = 6;
        g_simData.reverseRatio = ReadFloatLE(raw, 0x60);
        for (int g = 0; g < 7; ++g) {
            g_simData.gearRatios[g] = ReadFloatLE(raw, 0x64 + (size_t)g * 4);
        }
        g_simData.finalDrive = ReadFloatLE(raw, 0x80);
        g_simData.maxSpeedKmh = ReadFloatLE(raw, 0x84);
        g_simData.redlineRpm = ReadFloatLE(raw, 0x94);
        if (g_simData.redlineRpm < 5000.0f || g_simData.redlineRpm > 10000.0f) {
            g_simData.redlineRpm = 6700.0f;
        }
        if (g_simData.maxSpeedKmh < 120.0f || g_simData.maxSpeedKmh > 400.0f) {
            g_simData.maxSpeedKmh = 245.0f;
        }
        float peakTorque = 0.0f;
        for (int t = 0; t < 15; ++t) {
            g_simData.torqueCurve[t] = ReadFloatLE(raw, 0x9C + (size_t)t * 4);
            if (isTurbo) {
                g_simData.torqueCurve[t] *= 1.48f;
            }
            if (g_simData.torqueCurve[t] > peakTorque) {
                peakTorque = g_simData.torqueCurve[t];
            }
        }
        if (isTurbo) {
            snprintf(g_simData.carName, sizeof(g_simData.carName), "911 Turbo 3.6L");
            g_simData.massKg = 1500.0f;
            g_simData.maxSpeedKmh = 290.0f;
            g_simData.redlineRpm = 6800.0f;
        }
        if (peakTorque > 50.0f) {
            g_enginePower = peakTorque * 1.15f;
        }
        g_simData.loaded = 1;
        VFS_FreeFile(raw);
        return 1;
    }

    if (raw) VFS_FreeFile(raw);
    PhysParts_InitDefaultSim(carName);
    if (isTurbo) {
        snprintf(g_simData.carName, sizeof(g_simData.carName), "911 Turbo 3.6L");
        g_simData.massKg = 1500.0f;
        g_simData.maxSpeedKmh = 290.0f;
        g_simData.redlineRpm = 6800.0f;
        for (int t = 0; t < 15; ++t) g_simData.torqueCurve[t] *= 1.48f;
        g_enginePower = 408.0f;
    }
    return 1;
}

const PhysPartsSimData* PhysParts_GetSimData(void)
{
    if (!g_simData.loaded) {
        PhysParts_InitDefaultSim("993coupe36");
    }
    return &g_simData;
}

float PhysParts_GetTorqueAtRPM(float rpm)
{
    const PhysPartsSimData *sim = PhysParts_GetSimData();
    float minRpm = 1000.0f;
    float maxRpm = sim->redlineRpm > 2000.0f ? sim->redlineRpm : 6700.0f;
    if (rpm <= minRpm) return sim->torqueCurve[0] * PhysParts_GetPartHealth(0);
    if (rpm >= maxRpm) return sim->torqueCurve[14] * PhysParts_GetPartHealth(0);

    float norm = (rpm - minRpm) / (maxRpm - minRpm) * 14.0f;
    int idx = (int)norm;
    if (idx < 0) idx = 0;
    if (idx >= 14) idx = 13;
    float frac = norm - (float)idx;
    float base = sim->torqueCurve[idx] + (sim->torqueCurve[idx + 1] - sim->torqueCurve[idx]) * frac;
    return base * (0.45f + 0.55f * PhysParts_GetPartHealth(0));
}

int PhysParts_LoadAisFile(const char *carName)
{
    (void)carName;
    return 1;
}

float PhysParts_GetPartHealth(int partType)
{
    if (partType >= 0 && partType < 16) {
        return g_partsHealth[partType];
    }
    return 0.0f;
}

void PhysParts_ApplyDamage(int partType, float damage)
{
    if (partType >= 0 && partType < 16) {
        g_partsHealth[partType] -= damage;
        if (g_partsHealth[partType] < 0.0f) g_partsHealth[partType] = 0.0f;
    }
}

void PhysParts_RepairPart(int partType)
{
    if (partType >= 0 && partType < 16) {
        g_partsHealth[partType] = 1.0f;
    }
}

float PhysParts_GetEnginePower(void)
{
    return g_enginePower * PhysParts_GetPartHealth(0);
}

void PhysParts_UpdatePhysics(float dt)
{
    (void)dt;
}
