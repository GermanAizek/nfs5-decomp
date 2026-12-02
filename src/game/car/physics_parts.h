/* D:\Nfs\Nfs5\game\Common\Car\physics_parts.h */
#ifndef NFS5_PHYSICS_PARTS_H
#define NFS5_PHYSICS_PARTS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------
 * Vehicle Physical Parts & Simulation Subsystem
 *
 * VA map (Porsche.exe):
 *   0x00416990  PhysParts_Init              (160 bytes)
 *   0x00416A30  PhysParts_LoadSimFile       (288 bytes) - loads "%s%s.sim"
 *   0x00416B50  PhysParts_LoadAisFile       (288 bytes) - loads "%s%s.ais"
 *   0x00416C70  PhysParts_GetPartHealth     (48 bytes)
 *   0x00416CA0  PhysParts_ApplyDamage       (96 bytes)
 *   0x00416D00  PhysParts_RepairPart        (64 bytes)
 *   0x00416D40  PhysParts_GetEnginePower    (48 bytes)
 *   ... and remaining parts functions (86 total)
 * ------------------------------------------------------------------------- */

typedef struct PhysPartsSimData {
    char  carName[64];
    float massKg;
    float wheelbaseMm;
    int   numGears;
    float reverseRatio;
    float gearRatios[8];   /* 1-based [1..7], [0]=neutral */
    float finalDrive;
    float maxSpeedKmh;
    float redlineRpm;
    float torqueCurve[15]; /* sampled from 1000 RPM to redline */
    int   loaded;
} PhysPartsSimData;

void  PhysParts_Init(void);
int   PhysParts_LoadSimFile(const char *carName);
int   PhysParts_LoadAisFile(const char *carName);
float PhysParts_GetPartHealth(int partType);
void  PhysParts_ApplyDamage(int partType, float damage);
void  PhysParts_RepairPart(int partType);
float PhysParts_GetEnginePower(void);
void  PhysParts_UpdatePhysics(float dt);
const PhysPartsSimData* PhysParts_GetSimData(void);
float PhysParts_GetTorqueAtRPM(float rpm);

#ifdef __cplusplus
}
#endif

#endif /* NFS5_PHYSICS_PARTS_H */
