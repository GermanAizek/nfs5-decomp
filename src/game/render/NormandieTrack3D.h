// src/game/render/NormandieTrack3D.h
// Authentic 3D Normandie Track (Farmland) for NFS5
#ifndef GAME_RENDER_NORMANDIE_TRACK_3D_H
#define GAME_RENDER_NORMANDIE_TRACK_3D_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int   NormandieTrack3D_Init(void);
void  NormandieTrack3D_Shutdown(void);
int   NormandieTrack3D_IsLoaded(void);
float NormandieTrack3D_GetTotalLength(void);

// Query track spline point at given distance from start line (meters)
int   NormandieTrack3D_GetPoint(float dist,
                                float *outX, float *outY, float *outZ,
                                float *outYaw, float *outPitch, float *outRoll,
                                float *outWidth);

// Extended query returning position, tangent, up, right vectors and Euler angles
int   NormandieTrack3D_GetPointEx(float dist,
                                  float *outPos,      // float[3]
                                  float *outTangent,  // float[3]
                                  float *outUp,       // float[3]
                                  float *outRight,    // float[3]
                                  float *outYaw,
                                  float *outPitch,
                                  float *outRoll,
                                  float *outWidth);

// Query road surface elevation Y at arbitrary (x, z)
float NormandieTrack3D_GetElevation(float x, float z);

// Render the 3D track, scenery (farmland.crp, autumn trees, structures), and sky
void  NormandieTrack3D_Render(float camX, float camY, float camZ, float playerDist);

// Track spline waypoint & loaded CRP diagnostics for 2D minimap / tests
int   NormandieTrack3D_GetWaypointCount(void);
int   NormandieTrack3D_GetWaypointPos(int index, float *outX, float *outY, float *outZ, float *outDist);
int   NormandieTrack3D_GetLoadedMeshCount(void);
int   NormandieTrack3D_GetLoadedTextureCount(void);
void  NormandieTrack3D_SetReverse(int reverse);
int   NormandieTrack3D_GetReverse(void);
void  NormandieTrack3D_SetRenderOptions(int skyMode, float viewDistScale);

#ifdef __cplusplus
}
#endif

#endif // GAME_RENDER_NORMANDIE_TRACK_3D_H
