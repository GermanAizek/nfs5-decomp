// src/frontend/fert/src/FEGarage3D.cpp
// Authentic 3D Garage Room Renderer for NFS5 Main Menu

#include "FEGarage3D.h"
#include "thrash.h"
#include "loadshp.h"
#include "locatbig.h"
#include "vfs.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>

#if defined(_WIN32)
#include <windows.h>
#include <GL/gl.h>
#else
#include <GL/gl.h>
#endif

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace {

struct Vec3 {
    float x, y, z;
    Vec3() : x(0), y(0), z(0) {}
    Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    Vec3 operator+(const Vec3 &o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3 operator-(const Vec3 &o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator*(float s) const { return Vec3(x * s, y * s, z * s); }
};

struct Vec2 {
    float u, v;
    Vec2() : u(0), v(0) {}
    Vec2(float u_, float v_) : u(u_), v(v_) {}
};

struct Triangle {
    int v[3];
    int uv[3];
    int mat;
    Vec3 normal;
};

enum CarAnimPart {
    CAR_PART_NONE = 0,
    CAR_PART_DOOR_LEFT,
    CAR_PART_DOOR_RIGHT,
    CAR_PART_HOOD,
    CAR_PART_TRUNK
};

struct GarageMesh {
    std::string name;
    size_t sourcePos;
    std::vector<Vec3> verts;
    std::vector<Vec2> uvs;
    std::vector<Vec3> normals;
    std::vector<Triangle> tris;
    bool isTurntable;
    bool isFan;
    Vec3 fanCenter;
    Vec3 centerOffset;
    bool hasRT;
    bool isIdentRT;
    float rtMat[16];
    CarAnimPart animPart;
};

static bool s_initialized = false;
static std::vector<GarageMesh> s_meshes;
static THRASHTEXTURE *s_textures[7] = { nullptr }; // 0: ext, 1: floor, 2: platform, 3: platform, 4: spot, 5: spot, 6: light
static THRASHTEXTURE *s_atlasTex = nullptr;
static THRASHTEXTURE *s_floorTex = nullptr;
static THRASHTEXTURE *s_platTex = nullptr;
static THRASHTEXTURE *s_spotTex = nullptr;
static THRASHTEXTURE *s_lightTex = nullptr;

static float s_orbitYaw = 0.0f;
static float s_turntableAngle = 0.0f;
static float s_fanAngle = 0.0f;
static bool  s_autoRotate = true;

// Part opening animation states: 0.0 = closed, 1.0 = open
static float s_doorTarget[2] = { 0.0f, 0.0f }; // 0: left (driver), 1: right (passenger)
static float s_doorT[2]      = { 0.0f, 0.0f };
static float s_hoodTarget    = 0.0f;
static float s_hoodT         = 0.0f;
static float s_trunkTarget   = 0.0f;
static float s_trunkT        = 0.0f;

static bool s_renderCar = false;
static uint32_t s_carColor = 0xFFFFFFFF; // Grand Prix White
static int  s_carVariant = 0; // 0:Carrera, 1:Carrera 4, 2:Carrera S, 3:Carrera 4S, 4:Targa, 5:Cabrio, 6:Turbo/GT2
static int  s_carRoofOpen = 0;
static int  s_headlightsMode = 0;
static std::vector<GarageMesh> s_carMeshes;
static THRASHTEXTURE *s_carShadowTex = nullptr;
static THRASHTEXTURE *s_carExtIntTex = nullptr;
static THRASHTEXTURE *s_carExteriorTex = nullptr;
static THRASHTEXTURE *s_carInteriorTex = nullptr;
static THRASHTEXTURE *s_carGlassTex = nullptr;

static inline Vec3 Normalize(const Vec3 &v) {
    float len = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    if (len > 1e-6f) {
        float inv = 1.0f / len;
        return Vec3(v.x * inv, v.y * inv, v.z * inv);
    }
    return Vec3(0, 0, 0);
}

static inline Vec3 Cross(const Vec3 &a, const Vec3 &b) {
    return Vec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

static inline float Dot(const Vec3 &a, const Vec3 &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static FSHImage* FindSubimage(FSHContainer *fsh, const char *prefix)
{
    if (!fsh) return nullptr;
    size_t prefixLen = strlen(prefix);
    int count = FSH_GetImageCount(fsh);
    for (int i = 0; i < count; ++i) {
        FSHImage *img = FSH_GetImage(fsh, i);
        if (!img || !img->name) continue;
        if (strncmp(img->name, prefix, prefixLen) == 0) {
            return img;
        }
    }
    return nullptr;
}

static void DecodeAtlasSubimage(FSHContainer *fsh, const char *name,
                                uint32_t *atlas, int atlasW, int atlasH,
                                int destX, int destY)
{
    FSHImage *img = FindSubimage(fsh, name);
    if (!img || !img->rgba_pixels || img->width <= 0 || img->height <= 0) return;

    for (int y = 0; y < img->height; ++y) {
        int dstY = destY + y;
        if (dstY >= atlasH) break;
        for (int x = 0; x < img->width; ++x) {
            int dstX = destX + x;
            if (dstX >= atlasW) break;
            atlas[dstY * atlasW + dstX] = img->rgba_pixels[y * img->width + x];
        }
    }
}

static bool ShouldKeepCarMesh(const std::string &name) {
    std::string low = name;
    for (char &c : low) c = (char)tolower((unsigned char)c);
    // Driver/passenger body parts — always hidden
    if (low.find("driver") != std::string::npos) return false;
    if (low.find("passenger") != std::string::npos) return false;
    if (low.find("arm") != std::string::npos) return false;
    if (low.find("lefthand") != std::string::npos || low.find("righthand") != std::string::npos) return false;
    if (low.find("legs") != std::string::npos) return false;
    // Mechanical/hidden parts
    if (low.find("engine") != std::string::npos) return false;
    if (low.find("visor") != std::string::npos) return false;
    if (low.find("trunkspace") != std::string::npos) return false;
    if (low.find("needle") != std::string::npos) return false;
    if (low.find("glare") != std::string::npos) return false;
    if (low.find("cabrio") != std::string::npos) return false;
    if (low.find("gauge") != std::string::npos) return false;
    // Alternate body variants
    if (low.find("spoilerup") != std::string::npos) return false;
    if (low.find("spoilerw") != std::string::npos) return false;
    if (low.find("body1") != std::string::npos) return false;
    // Keep all 993 body/roof/spoiler/wheel variants so runtime variant switching
    // (Carrera / Carrera S / Targa / Cabriolet / Turbo-GT2) works without reload.
    if (low == "interiorsunroofglass") return false;
    if (low == "interiorglass" || low == "interiorroof1glass" ||
        low == "interiorroofglass" || low == "interiordoorglass") return false;
    if (low == "bottom1" || low == "bottom2") return false;
    if (low.find("wheelshadow") != std::string::npos) return false;

    // Race livery decals and alternate model badges
    if (low == "decaltrunk1" || low == "decaltrunk2" || low == "decaltrunk3" ||
        low == "decaltrunk4" || low == "decaltrunk5") return false;
    if (low == "decaldoorl" || low == "decaldoorr" || low == "decalhoodr" || low == "decalhood1") return false;

    return true;
}

// Dynamic visibility filter by active Porsche 993 body variant & roof toggle
static bool IsActiveCarMesh(const std::string &name)
{
    bool isWide   = (s_carVariant == 2 || s_carVariant == 3 || s_carVariant == 6);
    bool isTurbo  = (s_carVariant == 6);
    bool isAeroS  = (s_carVariant == 2 || s_carVariant == 3);
    bool isTarga  = (s_carVariant == 4);
    bool isCabrio = (s_carVariant == 5);

    if (name == "Body")       return !isWide;
    if (name == "Body1")      return isWide;
    if (name == "SkirtF")     return !isWide;
    if (name == "SkirtF1")    return isWide;
    if (name == "WheelWell")  return !isWide;
    if (name == "WheelWell1") return isWide;
    if (name == "WheelFront")  return !isWide;
    if (name == "WheelFront1") return isWide;
    if (name == "WheelRear")   return !isWide;
    if (name == "WheelRear1")  return isWide;

    if (name == "TrunkOut")   return !isAeroS && !isTurbo;
    if (name == "TrunkOut1")  return isAeroS;
    if (name == "TrunkOut2")  return isTurbo;
    if (name == "SpoilerDown") return !isTurbo;
    if (name == "SpoilerUp")   return false;
    if (name == "SpoilerW")    return isTurbo;

    if (name == "Roof")       return !isTarga && !isCabrio;
    if (name == "SunRoof")    return !isTarga && !isCabrio && !s_carRoofOpen;
    if (name == "Roof1")      return isTarga;
    if (name == "InteriorRoof")  return !isTarga && !isCabrio;
    if (name == "InteriorRoof1") return isTarga;
    if (name == "Cabrio")     return isCabrio;
    if (name == "CabrioUp")   return isCabrio && !s_carRoofOpen;
    if (name == "CabrioDown") return isCabrio && s_carRoofOpen;

    return true;
}

// Parse a 0x10xx 'rp' render-packet chunk, honoring the per-batch stream byte
// offsets at +0x28/+0x30 (skind: 1=tv vertex base, 2=vu UV base) so mirrored
// left/right damage halves (TrunkOut, SpoilerDown, HoodOut, Seat, Lights, etc.)
// index their true vertex/normal/UV sub-ranges instead of aliasing offset 0.
static void ParseCarRPChunk(const uint8_t *rp, size_t sz, std::vector<Triangle> &outTris)
{
    if (!rp || sz < 0x30) return;
    int mat = rp[4];

    int vBase = 0;
    int uvBase = 0;
    uint32_t numStreams = *(const uint32_t*)(rp + 0x28);
    if (numStreams <= 8 && 0x30 + (size_t)numStreams * 16 <= sz) {
        for (uint32_t s = 0; s < numStreams; ++s) {
            const uint8_t *sp = rp + 0x30 + s * 16;
            uint32_t soff = *(const uint32_t*)(sp + 4);
            uint16_t skind = *(const uint16_t*)(sp + 10);
            if (skind == 1) {
                vBase = (int)(soff / 16u);
            } else if (skind == 2) {
                uvBase = (int)(soff / 8u);
            }
        }
    }

    const uint8_t *uI_ptr = nullptr;
    for (size_t k = 0; k + 10 <= sz; ++k) {
        if (rp[k] == 'u' && rp[k + 1] == 'I') {
            uI_ptr = rp + k;
            break;
        }
    }
    if (!uI_ptr) return;

    uint32_t idxCount = *(const uint32_t*)(uI_ptr + 2);
    const uint8_t *vIdx = uI_ptr + 6;
    const uint8_t *uIdx = uI_ptr + 6 + idxCount;
    if (idxCount > sz || (size_t)(uIdx + idxCount - rp) > sz) return;

    for (uint32_t t = 0; t + 2 < idxCount; t += 3) {
        Triangle tri;
        tri.v[0] = (int)vIdx[t + 0] + vBase;
        tri.v[1] = (int)vIdx[t + 1] + vBase;
        tri.v[2] = (int)vIdx[t + 2] + vBase;
        tri.uv[0] = (int)uIdx[t + 0] + uvBase;
        tri.uv[1] = (int)uIdx[t + 1] + uvBase;
        tri.uv[2] = (int)uIdx[t + 2] + uvBase;
        tri.mat = mat;
        outTris.push_back(tri);
    }
}

static void LoadCarModel()
{
    s_carMeshes.clear();
    size_t rawSize = 0;
    bool directAlloc = false;
    uint8_t *raw = (uint8_t*)VFS_ReadFile("GameData/CarModel/993.crp", &rawSize);
    if (!raw || rawSize < 16) {
        if (raw) VFS_FreeFile(raw);
        FILE *f = fopen("GameData/CarModel/993.crp", "rb");
        if (!f) return;
        fseek(f, 0, SEEK_END);
        rawSize = ftell(f);
        fseek(f, 0, SEEK_SET);
        raw = (uint8_t*)malloc(rawSize);
        if (raw) fread(raw, 1, rawSize, f);
        fclose(f);
        if (!raw) return;
        directAlloc = true;
    }

    uint8_t *decomp = nullptr;
    size_t decompSize = 0;
    if (QFS_IsCompressed(raw, rawSize)) {
        decompSize = QFS_GetDecompressedSize(raw, rawSize);
        if (decompSize > 0) {
            decomp = (uint8_t*)malloc(decompSize);
            if (decomp) {
                QFS_Decompress(raw, rawSize, decomp, decompSize);
            }
        }
    } else {
        decompSize = rawSize;
        decomp = (uint8_t*)malloc(decompSize);
        if (decomp) memcpy(decomp, raw, decompSize);
    }

    if (directAlloc) free(raw);
    else VFS_FreeFile(raw);

    if (!decomp || decompSize < 0x20000) {
        if (decomp) free(decomp);
        return;
    }

    // Load car contact shadow from carcmn.fsh
    FSHContainer *fshCmn = FSH_Open("GameData/CarModel/carcmn.fsh");
    if (fshCmn) {
        FSHImage *img = FSH_FindImage(fshCmn, "FESH");
        if (!img) img = FSH_GetImage(fshCmn, 0);
        if (img) {
            s_carShadowTex = FSH_CreateThrashTexture(img);
            img->thrash_tex = nullptr;
        }
        FSH_Close(fshCmn);
    }

    // Parse LOD1 meshes
    size_t pos = 0;
    GarageMesh *curMesh = nullptr;
    while (pos + 16 <= decompSize && pos < 0x237be0) {
        uint8_t tag[4];
        memcpy(tag, decomp + pos, 4);
        uint32_t rel_off = *(const uint32_t*)(decomp + pos + 12);
        size_t abs_off = pos + rel_off;
        uint32_t sz = decomp[pos + 5] | ((uint32_t)decomp[pos + 6] << 8) | ((uint32_t)decomp[pos + 7] << 16);
        uint32_t cnt = *(const uint32_t*)(decomp + pos + 8);

        if (memcmp(tag, "emaN", 4) == 0 && abs_off + 32 <= decompSize) {
            char nameBuf[33] = {0};
            memcpy(nameBuf, decomp + abs_off, 32);
            std::string meshName = nameBuf;
            printf("ALL_CAR_NODE: [%s] keep=%d\n", meshName.c_str(), ShouldKeepCarMesh(meshName) ? 1 : 0);
            if (ShouldKeepCarMesh(meshName)) {
                s_carMeshes.push_back(GarageMesh());
                curMesh = &s_carMeshes.back();
                curMesh->name = meshName;
                curMesh->sourcePos = pos;
                curMesh->isTurntable = true;
                curMesh->isFan = false;
                curMesh->centerOffset = Vec3(0, 0, 0);
                curMesh->hasRT = false;
                curMesh->isIdentRT = true;
                curMesh->animPart = CAR_PART_NONE;
                memset(curMesh->rtMat, 0, sizeof(curMesh->rtMat));
                curMesh->rtMat[0] = curMesh->rtMat[5] = curMesh->rtMat[10] = curMesh->rtMat[15] = 1.0f;
            } else {
                curMesh = nullptr;
            }
        } else if (curMesh != nullptr && abs_off <= decompSize) {
            if (tag[0] == 0x01 && tag[1] == 0x00 && tag[2] == 'r' && tag[3] == 't' && abs_off + 64 <= decompSize) {
                curMesh->hasRT = true;
                memcpy(curMesh->rtMat, decomp + abs_off, 64);
                curMesh->centerOffset = Vec3(curMesh->rtMat[12], curMesh->rtMat[13], curMesh->rtMat[14]);
                curMesh->isIdentRT = (fabsf(curMesh->rtMat[0] - 1.0f) < 1e-4f &&
                                      fabsf(curMesh->rtMat[5] - 1.0f) < 1e-4f &&
                                      fabsf(curMesh->rtMat[10] - 1.0f) < 1e-4f &&
                                      fabsf(curMesh->rtMat[1]) < 1e-4f &&
                                      fabsf(curMesh->rtMat[2]) < 1e-4f &&
                                      fabsf(curMesh->rtMat[4]) < 1e-4f &&
                                      fabsf(curMesh->rtMat[6]) < 1e-4f &&
                                      fabsf(curMesh->rtMat[8]) < 1e-4f &&
                                      fabsf(curMesh->rtMat[9]) < 1e-4f);
                std::string low = curMesh->name;
                for (char &c : low) c = (char)tolower((unsigned char)c);
                if (low == "doorout" || low == "handle" || low == "doorwindow" ||
                    low == "sidemirror" || low == "doorin" || low == "interiordoorglass" ||
                    low == "interiordooringlass" || low == "decaldoorl" || low == "decaldoorr") {
                    if (curMesh->rtMat[12] > 0.0f) {
                        curMesh->animPart = CAR_PART_DOOR_LEFT;
                    } else {
                        curMesh->animPart = CAR_PART_DOOR_RIGHT;
                    }
                } else if (low == "hoodout" || low == "hoodin" || low.rfind("decalhood", 0) == 0) {
                    curMesh->animPart = CAR_PART_HOOD;
                } else if (low == "trunkout" || low == "trunkout1" || low == "trunkout2" || low == "trunkin" || low.rfind("decaltrunk", 0) == 0 || low == "spoilerdown") {
                    curMesh->animPart = CAR_PART_TRUNK;
                }
            } else if (tag[0] == 0x01 && tag[1] == 0x00 && tag[2] == 't' && tag[3] == 'v' && abs_off + cnt * 16 <= decompSize) {
                curMesh->verts.resize(cnt);
                for (uint32_t i = 0; i < cnt; ++i) {
                    const float *vf = (const float*)(decomp + abs_off + i * 16);
                    curMesh->verts[i] = Vec3(vf[0], vf[1], vf[2]);
                }
            } else if (tag[0] == 0x01 && tag[1] == 0x00 && tag[2] == 'v' && tag[3] == 'u' && abs_off + cnt * 8 <= decompSize) {
                curMesh->uvs.resize(cnt);
                for (uint32_t i = 0; i < cnt; ++i) {
                    const float *uf = (const float*)(decomp + abs_off + i * 8);
                    curMesh->uvs[i] = Vec2(uf[0], uf[1]);
                }
            } else if (tag[0] == 0x01 && tag[1] == 0x00 && tag[2] == 'm' && tag[3] == 'n' && abs_off + cnt * 16 <= decompSize) {
                curMesh->normals.resize(cnt);
                for (uint32_t i = 0; i < cnt; ++i) {
                    const float *nf = (const float*)(decomp + abs_off + i * 16);
                    curMesh->normals[i] = Vec3(nf[0], nf[1], nf[2]);
                }
            } else if (tag[1] == 0x10 && tag[2] == 'r' && tag[3] == 'p' && abs_off + sz <= decompSize) {
                ParseCarRPChunk(decomp + abs_off, sz, curMesh->tris);
            }
        }
        pos += 16;
    }

    // Ensure all car triangles have valid normals
    for (auto &mesh : s_carMeshes) {
        for (auto &tri : mesh.tris) {
            if (tri.normal.x == 0.0f && tri.normal.y == 0.0f && tri.normal.z == 0.0f) {
                if (tri.v[0] < (int)mesh.verts.size() &&
                    tri.v[1] < (int)mesh.verts.size() &&
                    tri.v[2] < (int)mesh.verts.size()) {
                    Vec3 edge1(mesh.verts[tri.v[1]].x - mesh.verts[tri.v[0]].x,
                               mesh.verts[tri.v[1]].y - mesh.verts[tri.v[0]].y,
                               mesh.verts[tri.v[1]].z - mesh.verts[tri.v[0]].z);
                    Vec3 edge2(mesh.verts[tri.v[2]].x - mesh.verts[tri.v[0]].x,
                               mesh.verts[tri.v[2]].y - mesh.verts[tri.v[0]].y,
                               mesh.verts[tri.v[2]].z - mesh.verts[tri.v[0]].z);
                    tri.normal = Normalize(Cross(edge1, edge2));
                }
            }
        }
    }

    for (const auto &mesh : s_carMeshes) {
        if (mesh.verts.empty()) continue;
        float minX = 1e9, maxX = -1e9, minY = 1e9, maxY = -1e9, minZ = 1e9, maxZ = -1e9;
        for (const auto &v : mesh.verts) {
            if (v.x < minX) minX = v.x; if (v.x > maxX) maxX = v.x;
            if (v.y < minY) minY = v.y; if (v.y > maxY) maxY = v.y;
            if (v.z < minZ) minZ = v.z; if (v.z > maxZ) maxZ = v.z;
        }
        float minU = 1e9, maxU = -1e9, minV = 1e9, maxV = -1e9;
        for (const auto &uv : mesh.uvs) {
            if (uv.u < minU) minU = uv.u; if (uv.u > maxU) maxU = uv.u;
            if (uv.v < minV) minV = uv.v; if (uv.v > maxV) maxV = uv.v;
        }
        int m0 = mesh.tris.empty() ? -1 : mesh.tris[0].mat;
        printf("CAR_MESH: [%-18s] v=%3zu, t=%3zu, m=%d, bounds=[(%.2f,%.2f,%.2f)..(%.2f,%.2f,%.2f)] hasRT=%d ident=%d anim=%d center=(%.2f,%.2f,%.2f)\n",
               mesh.name.c_str(), mesh.verts.size(), mesh.tris.size(), m0, minX, minY, minZ, maxX, maxY, maxZ,
               mesh.hasRT, mesh.isIdentRT, mesh.animPart, mesh.centerOffset.x, mesh.centerOffset.y, mesh.centerOffset.z);
        if (mesh.name == "Steer") {
            printf("STEER_RT: [%.4f, %.4f, %.4f, %.4f] [%.4f, %.4f, %.4f, %.4f] [%.4f, %.4f, %.4f, %.4f] [%.4f, %.4f, %.4f, %.4f]\n",
                   mesh.rtMat[0], mesh.rtMat[1], mesh.rtMat[2], mesh.rtMat[3],
                   mesh.rtMat[4], mesh.rtMat[5], mesh.rtMat[6], mesh.rtMat[7],
                   mesh.rtMat[8], mesh.rtMat[9], mesh.rtMat[10], mesh.rtMat[11],
                   mesh.rtMat[12], mesh.rtMat[13], mesh.rtMat[14], mesh.rtMat[15]);
        }
    }

    // Decode car textures from decompressed 993.crp
    // 1. extint.fsh at 0x30be20 (128x128 atlas)
    if (decompSize >= 0x30be20 + 8) {
        uint32_t fshExtIntSz = *(const uint32_t*)(decomp + 0x30be20 + 4);
        if (0x30be20 + fshExtIntSz <= decompSize) {
                FSHContainer *fshExtInt = FSH_OpenMemory(decomp + 0x30be20, fshExtIntSz);
            if (fshExtInt) {
                for (int i = 0; i < FSH_GetImageCount(fshExtInt); ++i) {
                    FSHImage *img = FSH_GetImage(fshExtInt, i);
                    if (img && img->rgba_pixels && img->width > 0 && img->height > 0) {
                        char fname[128];
                        std::string iname = img->name ? img->name : "unnamed";
                        while (!iname.empty() && iname.back() == ' ') iname.pop_back();
                        snprintf(fname, sizeof(fname), "/tmp/extint_%s.ppm", iname.c_str());
                        FILE *fp = fopen(fname, "wb");
                        if (fp) {
                            fprintf(fp, "P6\n%d %d\n255\n", img->width, img->height);
                            for (int p = 0; p < img->width * img->height; ++p) {
                                uint32_t c = img->rgba_pixels[p];
                                uint8_t rgb[3] = { (uint8_t)(c & 0xFF), (uint8_t)((c >> 8) & 0xFF), (uint8_t)((c >> 16) & 0xFF) };
                                fwrite(rgb, 1, 3, fp);
                            }
                            fclose(fp);
                        }
                    }
                }
                std::vector<uint32_t> extintAtlas(128 * 128, 0xFF000000);
                DecodeAtlasSubimage(fshExtInt, "whf", extintAtlas.data(), 128, 128, 0, 0);
                DecodeAtlasSubimage(fshExtInt, "whg", extintAtlas.data(), 128, 128, 64, 0);
                DecodeAtlasSubimage(fshExtInt, "tref", extintAtlas.data(), 128, 128, 0, 64);
                DecodeAtlasSubimage(fshExtInt, "treg", extintAtlas.data(), 128, 128, 16, 64);
                DecodeAtlasSubimage(fshExtInt, "whei", extintAtlas.data(), 128, 128, 32, 64);
                DecodeAtlasSubimage(fshExtInt, "lice", extintAtlas.data(), 128, 128, 48, 64);
                DecodeAtlasSubimage(fshExtInt, "bott", extintAtlas.data(), 128, 128, 0, 96);
                s_carExtIntTex = THRASH_talloc(128, 128, THRASHPF_ARGB8888, 1, NULL);
                if (s_carExtIntTex) {
                    THRASH_tupdate(s_carExtIntTex, extintAtlas.data(), 128 * 4);
                }
                FSH_Close(fshExtInt);
            }
        }
    }

    // 2. exterior.fsh at 0x237be0 (256x256 atlas)
    if (decompSize >= 0x237be0 + 8) {
        uint32_t fshExtSz = *(const uint32_t*)(decomp + 0x237be0 + 4);
        if (0x237be0 + fshExtSz <= decompSize) {
            FSHContainer *fshExt = FSH_OpenMemory(decomp + 0x237be0, fshExtSz);
            if (fshExt) {
                std::vector<uint32_t> extAtlas(256 * 256, 0xFF000000);
                DecodeAtlasSubimage(fshExt, "top", extAtlas.data(), 256, 256, 0, 128);
                DecodeAtlasSubimage(fshExt, "sid", extAtlas.data(), 256, 256, 0, 192);
                DecodeAtlasSubimage(fshExt, "fro", extAtlas.data(), 256, 256, 192, 64);
                DecodeAtlasSubimage(fshExt, "rea", extAtlas.data(), 256, 256, 192, 0);
                DecodeAtlasSubimage(fshExt, "lit2", extAtlas.data(), 256, 256, 0, 16);
                DecodeAtlasSubimage(fshExt, "exha", extAtlas.data(), 256, 256, 128, 16);
                DecodeAtlasSubimage(fshExt, "dec1", extAtlas.data(), 256, 256, 0, 32);
                DecodeAtlasSubimage(fshExt, "lit3", extAtlas.data(), 256, 256, 0, 48);
                DecodeAtlasSubimage(fshExt, "lit1", extAtlas.data(), 256, 256, 144, 48);
                DecodeAtlasSubimage(fshExt, "gri", extAtlas.data(), 256, 256, 112, 48);
                DecodeAtlasSubimage(fshExt, "hand", extAtlas.data(), 256, 256, 32, 64);
                DecodeAtlasSubimage(fshExt, "decr", extAtlas.data(), 256, 256, 32, 80);
                DecodeAtlasSubimage(fshExt, "deh", extAtlas.data(), 256, 256, 16, 96);
                DecodeAtlasSubimage(fshExt, "dec", extAtlas.data(), 256, 256, 0, 112);
                DecodeAtlasSubimage(fshExt, "line", extAtlas.data(), 256, 256, 93, 2);
                DecodeAtlasSubimage(fshExt, "trui", extAtlas.data(), 256, 256, 128, 0);
                s_carExteriorTex = THRASH_talloc(256, 256, THRASHPF_ARGB8888, 1, NULL);
                if (s_carExteriorTex) {
                    THRASH_tupdate(s_carExteriorTex, extAtlas.data(), 256 * 4);
                }
                FSH_Close(fshExt);
            }
        }
    }

    // 3. interior.fsh at 0x2c90e0 (256x256 atlas)
    if (decompSize >= 0x2c90e0 + 8) {
        uint32_t fshIntSz = *(const uint32_t*)(decomp + 0x2c90e0 + 4);
        if (0x2c90e0 + fshIntSz <= decompSize) {
            FSHContainer *fshInt = FSH_OpenMemory(decomp + 0x2c90e0, fshIntSz);
            if (fshInt) {
                printf("INTERIOR_FSH: count=%d\n", FSH_GetImageCount(fshInt));
                for (int ii = 0; ii < FSH_GetImageCount(fshInt); ++ii) {
                    FSHImage *img = FSH_GetImage(fshInt, ii);
                    if (img) printf("  int_img[%d]: '%s' %dx%d\n", ii, img->name, img->width, img->height);
                }
                std::vector<uint32_t> intAtlas(256 * 256, 0xFFBA9672);
                DecodeAtlasSubimage(fshInt, "radi", intAtlas.data(), 256, 256, 0, 0);
                DecodeAtlasSubimage(fshInt, "vent", intAtlas.data(), 256, 256, 64, 0);
                DecodeAtlasSubimage(fshInt, "logo", intAtlas.data(), 256, 256, 64, 32);
                DecodeAtlasSubimage(fshInt, "trus", intAtlas.data(), 256, 256, 0, 48);
                DecodeAtlasSubimage(fshInt, "dooi", intAtlas.data(), 256, 256, 128, 0);
                DecodeAtlasSubimage(fshInt, "seaf", intAtlas.data(), 256, 256, 0, 112);
                DecodeAtlasSubimage(fshInt, "seab", intAtlas.data(), 256, 256, 48, 112);
                DecodeAtlasSubimage(fshInt, "seas", intAtlas.data(), 256, 256, 48, 128);
                DecodeAtlasSubimage(fshInt, "dasl", intAtlas.data(), 256, 256, 128, 128);
                DecodeAtlasSubimage(fshInt, "dasm", intAtlas.data(), 256, 256, 128, 176);
                DecodeAtlasSubimage(fshInt, "gal1", intAtlas.data(), 256, 256, 128, 208);
                DecodeAtlasSubimage(fshInt, "gal2", intAtlas.data(), 256, 256, 176, 208);
                s_carInteriorTex = THRASH_talloc(256, 256, THRASHPF_ARGB8888, 1, NULL);
                if (s_carInteriorTex) {
                    THRASH_tupdate(s_carInteriorTex, intAtlas.data(), 256 * 4);
                }
                FSH_Close(fshInt);
            }
        }
    }

    // 4. glass.fsh at 0x3688a0 (64x64)
    if (decompSize >= 0x3688a0 + 8) {
        uint32_t fshGlassSz = *(const uint32_t*)(decomp + 0x3688a0 + 4);
        if (0x3688a0 + fshGlassSz <= decompSize) {
            FSHContainer *fshGlass = FSH_OpenMemory(decomp + 0x3688a0, fshGlassSz);
            if (fshGlass) {
                FSHImage *img = FSH_GetImage(fshGlass, 0);
                if (img) {
                    s_carGlassTex = FSH_CreateThrashTexture(img);
                    img->thrash_tex = nullptr;
                }
                FSH_Close(fshGlass);
            }
        }
    }

    free(decomp);
    int totalCarTris = 0;
    for (const auto &m : s_carMeshes) totalCarTris += (int)m.tris.size();
    printf("FEGarage3D: loaded %d car meshes, %d total car tris, carShadowTex=%p, extintTex=%p, extTex=%p, intTex=%p, glassTex=%p\n",
           (int)s_carMeshes.size(), totalCarTris, s_carShadowTex, s_carExtIntTex, s_carExteriorTex, s_carInteriorTex, s_carGlassTex);
}

} // namespace

extern "C" {

int FEGarage3D_Init(void)
{
    if (s_initialized) return 1;

    s_meshes.clear();
    s_carMeshes.clear();

    // 1. Load and decompress FEDATA/Models/garage.crp
    size_t rawSize = 0;
    bool directAlloc = false;
    uint8_t *raw = (uint8_t*)VFS_ReadFile("FEDATA/Models/garage.crp", &rawSize);
    if (!raw || rawSize < 16) {
        if (raw) VFS_FreeFile(raw);
        // Try direct file open
        FILE *f = fopen("FEDATA/Models/garage.crp", "rb");
        if (!f) return 0;
        fseek(f, 0, SEEK_END);
        rawSize = ftell(f);
        fseek(f, 0, SEEK_SET);
        raw = (uint8_t*)malloc(rawSize);
        if (raw) fread(raw, 1, rawSize, f);
        fclose(f);
        if (!raw) return 0;
        directAlloc = true;
    }

    uint8_t *decomp = nullptr;
    size_t decompSize = 0;

    if (QFS_IsCompressed(raw, rawSize)) {
        decompSize = QFS_GetDecompressedSize(raw, rawSize);
        if (decompSize > 0) {
            decomp = (uint8_t*)malloc(decompSize);
            if (decomp) {
                QFS_Decompress(raw, rawSize, decomp, decompSize);
            }
        }
    } else {
        decompSize = rawSize;
        decomp = (uint8_t*)malloc(decompSize);
        if (decomp) memcpy(decomp, raw, decompSize);
    }

    if (directAlloc) free(raw);
    else VFS_FreeFile(raw);

    if (!decomp || decompSize < 0x50000) {
        if (decomp) free(decomp);
        return 0;
    }

    // 2. Decode Embedded Textures
    // SHPI 1 at 0x165f0: exterior.fsh (256x256 atlas with 11 subimages)
    FSHContainer *fshExt = FSH_OpenMemory(decomp + 0x165f0, 0x2d718);
    if (fshExt) {
        std::vector<uint32_t> atlas(256 * 256, 0xFF000000);
        DecodeAtlasSubimage(fshExt, "wlbo", atlas.data(), 256, 256, 0, 0);
        DecodeAtlasSubimage(fshExt, "door", atlas.data(), 256, 256, 0, 128);
        DecodeAtlasSubimage(fshExt, "wlto", atlas.data(), 256, 256, 128, 0);
        DecodeAtlasSubimage(fshExt, "lamp", atlas.data(), 256, 256, 128, 80);
        DecodeAtlasSubimage(fshExt, "tire", atlas.data(), 256, 256, 128, 128);
        DecodeAtlasSubimage(fshExt, "tool", atlas.data(), 256, 256, 128, 160);
        DecodeAtlasSubimage(fshExt, "tirt", atlas.data(), 256, 256, 128, 224);
        DecodeAtlasSubimage(fshExt, "deta", atlas.data(), 256, 256, 160, 224);
        DecodeAtlasSubimage(fshExt, "gasc", atlas.data(), 256, 256, 192, 128);
        DecodeAtlasSubimage(fshExt, "roof", atlas.data(), 256, 256, 192, 192);
        DecodeAtlasSubimage(fshExt, "cap",  atlas.data(), 256, 256, 240, 128);

        s_atlasTex = THRASH_talloc(256, 256, THRASHPF_ARGB8888, 1, NULL);
        if (s_atlasTex) {
            THRASH_tupdate(s_atlasTex, atlas.data(), 256 * 4);
        }
        FSH_Close(fshExt);
    }

    // SHPI 2 at 0x43d10: floor.fsh (64x64)
    FSHContainer *fshFloor = FSH_OpenMemory(decomp + 0x43d10, 0x3028);
    if (fshFloor) {
        FSHImage *img = FSH_GetImage(fshFloor, 0);
        if (img) {
            s_floorTex = FSH_CreateThrashTexture(img);
            img->thrash_tex = nullptr;
        }
        FSH_Close(fshFloor);
    }

    // SHPI 3 at 0x46d40: platform.fsh (64x64)
    FSHContainer *fshPlat = FSH_OpenMemory(decomp + 0x46d40, 0x3028);
    if (fshPlat) {
        FSHImage *img = FSH_GetImage(fshPlat, 0);
        if (img) {
            s_platTex = FSH_CreateThrashTexture(img);
            img->thrash_tex = nullptr;
        }
        FSH_Close(fshPlat);
    }

    // SHPI 4 at 0x49d70: spotlite.fsh (128x128)
    FSHContainer *fshSpot = FSH_OpenMemory(decomp + 0x49d70, 0x10028);
    if (fshSpot) {
        FSHImage *img = FSH_GetImage(fshSpot, 0);
        if (img) {
            s_spotTex = FSH_CreateThrashTexture(img);
            img->thrash_tex = nullptr;
        }
        FSH_Close(fshSpot);
    }

    // SHPI 5 at 0x59da0: light.fsh (64x64)
    FSHContainer *fshLight = FSH_OpenMemory(decomp + 0x59da0, 0x4028);
    if (fshLight) {
        FSHImage *img = FSH_GetImage(fshLight, 0);
        if (img) {
            s_lightTex = FSH_CreateThrashTexture(img);
            img->thrash_tex = nullptr;
        }
        FSH_Close(fshLight);
    }

    // Assign material index mappings:
    // mat 0: exterior atlas (Room, Door, Beams, Vent, Pole, Logo, Roof)
    // mat 1: floor texture
    // mat 2: platform texture (LightRod)
    // mat 3: floor texture (Floor repeating)
    // mat 4: platform texture (GaragePit concrete)
    // mat 5: turntable / spotlight (GarageSpot)
    // mat 6: ceiling lights (Lightcast additive beams)
    s_textures[0] = s_atlasTex;
    s_textures[1] = s_floorTex ? s_floorTex : s_atlasTex;
    s_textures[2] = s_platTex  ? s_platTex  : s_atlasTex;
    s_textures[3] = s_floorTex ? s_floorTex : s_atlasTex;
    s_textures[4] = s_platTex  ? s_platTex  : s_atlasTex;
    s_textures[5] = s_spotTex  ? s_spotTex  : s_platTex;
    s_textures[6] = s_lightTex ? s_lightTex : s_atlasTex;

    // 3. Parse 33 Mesh Nodes
    s_meshes.clear();
    GarageMesh *curMesh = nullptr;
    size_t pos = 0;

    while (pos < 0x1400 && pos + 16 <= decompSize) {
        uint8_t tag[4];
        memcpy(tag, decomp + pos, 4);
        uint32_t rel_off = *(const uint32_t*)(decomp + pos + 12);
        size_t abs_off = pos + rel_off;
        uint32_t sz = decomp[pos + 5] | ((uint32_t)decomp[pos + 6] << 8) | ((uint32_t)decomp[pos + 7] << 16);
        uint32_t cnt = *(const uint32_t*)(decomp + pos + 8);

        if (memcmp(tag, "emaN", 4) == 0 && abs_off + 32 <= decompSize) {
            char nameBuf[33] = {0};
            memcpy(nameBuf, decomp + abs_off, 32);
            std::string meshName = nameBuf;
            s_meshes.push_back(GarageMesh());
            curMesh = &s_meshes.back();
            curMesh->name = meshName;
            curMesh->isTurntable = (meshName == "GaragePit");
            curMesh->isFan = (meshName == "Fan01" || meshName == "Fan02");
            if (meshName == "Fan01") {
                curMesh->fanCenter = Vec3(4.025f, 0.26f, -5.765f);
            } else if (meshName == "Fan02") {
                curMesh->fanCenter = Vec3(-3.975f, 0.26f, -5.765f);
            } else {
                curMesh->fanCenter = Vec3(0, 0, 0);
            }
        } else if (curMesh != nullptr && abs_off <= decompSize) {
            if (memcmp(tag + 2, "tv", 2) == 0 && abs_off + cnt * 16 <= decompSize) {
                curMesh->verts.resize(cnt);
                for (uint32_t i = 0; i < cnt; ++i) {
                    const float *vf = (const float*)(decomp + abs_off + i * 16);
                    curMesh->verts[i] = Vec3(vf[0], vf[1], vf[2]);
                }
            } else if (memcmp(tag + 2, "vu", 2) == 0 && abs_off + cnt * 8 <= decompSize) {
                curMesh->uvs.resize(cnt);
                for (uint32_t i = 0; i < cnt; ++i) {
                    const float *uf = (const float*)(decomp + abs_off + i * 8);
                    curMesh->uvs[i] = Vec2(uf[0], uf[1]);
                }
            } else if (memcmp(tag + 2, "mn", 2) == 0 && abs_off + cnt * 16 <= decompSize) {
                curMesh->normals.resize(cnt);
                for (uint32_t i = 0; i < cnt; ++i) {
                    const float *nf = (const float*)(decomp + abs_off + i * 16);
                    curMesh->normals[i] = Vec3(nf[0], nf[1], nf[2]);
                }
            } else if (memcmp(tag + 2, "rp", 2) == 0 && abs_off + sz <= decompSize) {
                const uint8_t *rp = decomp + abs_off;
                int mat = rp[4];
                // Locate "uI" tag
                const uint8_t *uI_ptr = nullptr;
                for (size_t k = 0; k + 10 <= sz; ++k) {
                    if (rp[k] == 'u' && rp[k+1] == 'I') {
                        uI_ptr = rp + k;
                        break;
                    }
                }
                if (uI_ptr) {
                    uint32_t idxCount = *(const uint32_t*)(uI_ptr + 2);
                    const uint8_t *vIdx = uI_ptr + 6;
                    const uint8_t *uIdx = uI_ptr + 6 + idxCount;
                    if ((size_t)(uIdx + idxCount - rp) <= sz) {
                        for (uint32_t t = 0; t + 2 < idxCount; t += 3) {
                            Triangle tri;
                            tri.v[0] = vIdx[t + 0];
                            tri.v[1] = vIdx[t + 1];
                            tri.v[2] = vIdx[t + 2];
                            tri.uv[0] = uIdx[t + 0];
                            tri.uv[1] = uIdx[t + 1];
                            tri.uv[2] = uIdx[t + 2];
                            tri.mat = mat;
                            // Calculate face normal
                            if (tri.v[0] < (int)curMesh->verts.size() &&
                                tri.v[1] < (int)curMesh->verts.size() &&
                                tri.v[2] < (int)curMesh->verts.size()) {
                                Vec3 edge1(curMesh->verts[tri.v[1]].x - curMesh->verts[tri.v[0]].x,
                                           curMesh->verts[tri.v[1]].y - curMesh->verts[tri.v[0]].y,
                                           curMesh->verts[tri.v[1]].z - curMesh->verts[tri.v[0]].z);
                                Vec3 edge2(curMesh->verts[tri.v[2]].x - curMesh->verts[tri.v[0]].x,
                                           curMesh->verts[tri.v[2]].y - curMesh->verts[tri.v[0]].y,
                                           curMesh->verts[tri.v[2]].z - curMesh->verts[tri.v[0]].z);
                                tri.normal = Normalize(Cross(edge1, edge2));
                            }
                            curMesh->tris.push_back(tri);
                        }
                    }
                }
            }
        }
        pos += 16;
    }

    // Ensure all garage room triangles have valid normals
    for (auto &mesh : s_meshes) {
        for (auto &tri : mesh.tris) {
            if (tri.normal.x == 0.0f && tri.normal.y == 0.0f && tri.normal.z == 0.0f) {
                if (tri.v[0] < (int)mesh.verts.size() &&
                    tri.v[1] < (int)mesh.verts.size() &&
                    tri.v[2] < (int)mesh.verts.size()) {
                    Vec3 edge1(mesh.verts[tri.v[1]].x - mesh.verts[tri.v[0]].x,
                               mesh.verts[tri.v[1]].y - mesh.verts[tri.v[0]].y,
                               mesh.verts[tri.v[1]].z - mesh.verts[tri.v[0]].z);
                    Vec3 edge2(mesh.verts[tri.v[2]].x - mesh.verts[tri.v[0]].x,
                               mesh.verts[tri.v[2]].y - mesh.verts[tri.v[0]].y,
                               mesh.verts[tri.v[2]].z - mesh.verts[tri.v[0]].z);
                    tri.normal = Normalize(Cross(edge1, edge2));
                }
            }
        }
    }

    free(decomp);
    LoadCarModel();
    s_initialized = true;
    int totalTris = 0;
    for (const auto &m : s_meshes) totalTris += (int)m.tris.size();
    printf("FEGarage3D_Init: loaded %d meshes, %d total tris, atlasTex=%p, floorTex=%p, platTex=%p, spotTex=%p, lightTex=%p\n",
           (int)s_meshes.size(), totalTris, s_atlasTex, s_floorTex, s_platTex, s_spotTex, s_lightTex);
    for (const auto &m : s_meshes) {
        if (m.verts.empty()) continue;
        float minX = 1e9, maxX = -1e9, minY = 1e9, maxY = -1e9, minZ = 1e9, maxZ = -1e9;
        for (const auto &v : m.verts) {
            if (v.x < minX) minX = v.x; if (v.x > maxX) maxX = v.x;
            if (v.y < minY) minY = v.y; if (v.y > maxY) maxY = v.y;
            if (v.z < minZ) minZ = v.z; if (v.z > maxZ) maxZ = v.z;
        }
        int m0 = m.tris.empty() ? -1 : m.tris[0].mat;
        printf("GARAGE_BOUNDS: [%-12s] t=%zu, m=%d, bounds=[(%.2f,%.2f,%.2f)..(%.2f,%.2f,%.2f)]\n",
               m.name.c_str(), m.tris.size(), m0, minX, minY, minZ, maxX, maxY, maxZ);
    }
    return 1;
}

void FEGarage3D_Shutdown(void)
{
    if (s_atlasTex) { THRASH_tfree(s_atlasTex); s_atlasTex = nullptr; }
    if (s_floorTex) { THRASH_tfree(s_floorTex); s_floorTex = nullptr; }
    if (s_platTex)  { THRASH_tfree(s_platTex);  s_platTex  = nullptr; }
    if (s_spotTex)  { THRASH_tfree(s_spotTex);  s_spotTex  = nullptr; }
    if (s_lightTex) { THRASH_tfree(s_lightTex); s_lightTex = nullptr; }
    if (s_carShadowTex)   { THRASH_tfree(s_carShadowTex);   s_carShadowTex = nullptr; }
    if (s_carExtIntTex)   { THRASH_tfree(s_carExtIntTex);   s_carExtIntTex = nullptr; }
    if (s_carExteriorTex) { THRASH_tfree(s_carExteriorTex); s_carExteriorTex = nullptr; }
    if (s_carInteriorTex) { THRASH_tfree(s_carInteriorTex); s_carInteriorTex = nullptr; }
    if (s_carGlassTex)    { THRASH_tfree(s_carGlassTex);    s_carGlassTex = nullptr; }
    s_carMeshes.clear();
    s_renderCar = false;
    for (int i = 0; i < 7; ++i) s_textures[i] = nullptr;
    s_meshes.clear();
    s_initialized = false;
}

void FEGarage3D_Render(float dt)
{
    if (!s_initialized) {
        if (!FEGarage3D_Init()) return;
    }

    static int s_renderFrame = 0;
    s_renderFrame++;
    int drawnTris[2] = {0, 0};

    if (dt < 0.0f) dt = 0.016f;
    if (dt > 0.1f) dt = 0.1f;

    // Update rotation angles
    // Continuous turntable rotation in Quick Race
    if (s_autoRotate) {
        s_turntableAngle += 0.20f * dt;
        if (s_turntableAngle > (float)(2.0 * M_PI)) s_turntableAngle -= (float)(2.0 * M_PI);
    }
    if (!s_renderCar) {
        s_orbitYaw += 0.12f * dt;
        if (s_orbitYaw > (float)(2.0 * M_PI)) s_orbitYaw -= (float)(2.0 * M_PI);
    }

    s_fanAngle += 6.0f * dt;
    if (s_fanAngle > (float)(2.0 * M_PI)) s_fanAngle -= (float)(2.0 * M_PI);

    // Update part opening animation interpolation
    const float animSpeed = 2.5f;
    for (int i = 0; i < 2; ++i) {
        if (s_doorT[i] < s_doorTarget[i]) {
            s_doorT[i] += animSpeed * dt;
            if (s_doorT[i] > s_doorTarget[i]) s_doorT[i] = s_doorTarget[i];
        } else if (s_doorT[i] > s_doorTarget[i]) {
            s_doorT[i] -= animSpeed * dt;
            if (s_doorT[i] < s_doorTarget[i]) s_doorT[i] = s_doorTarget[i];
        }
    }
    if (s_hoodT < s_hoodTarget) {
        s_hoodT += animSpeed * dt;
        if (s_hoodT > s_hoodTarget) s_hoodT = s_hoodTarget;
    } else if (s_hoodT > s_hoodTarget) {
        s_hoodT -= animSpeed * dt;
        if (s_hoodT < s_hoodTarget) s_hoodT = s_hoodTarget;
    }
    if (s_trunkT < s_trunkTarget) {
        s_trunkT += animSpeed * dt;
        if (s_trunkT > s_trunkTarget) s_trunkT = s_trunkTarget;
    } else if (s_trunkT > s_trunkTarget) {
        s_trunkT -= animSpeed * dt;
        if (s_trunkT < s_trunkTarget) s_trunkT = s_trunkTarget;
    }

    // Camera parameters:
    // Quick Race: static camera matching authentic Porsche Quick Race framing
    // Main Menu:  orbiting camera, radius=4.80, height=1.10
    float orbitRadius, orbitHeight;
    Vec3 target;
    float fovY;
    if (s_renderCar) {
        // Quick Race — authentic Porsche Quick Race framing
        fovY = 38.0f;
        orbitRadius = 6.60f;
        orbitHeight = 1.60f;
        target = Vec3(-0.45f, 0.32f, 0.0f);
        if (s_orbitYaw == 0.0f || s_orbitYaw == -0.65f) {
            s_orbitYaw = -0.54f;
        }
        const char *eFov = getenv("NFS5_CAM_FOV");
        if (eFov) fovY = (float)atof(eFov);
        const char *eRad = getenv("NFS5_CAM_RADIUS");
        if (eRad) orbitRadius = (float)atof(eRad);
        const char *eH = getenv("NFS5_CAM_HEIGHT");
        if (eH) orbitHeight = (float)atof(eH);
        const char *eTx = getenv("NFS5_CAM_TARGET_X");
        if (eTx) target.x = (float)atof(eTx);
        const char *eTy = getenv("NFS5_CAM_TARGET_Y");
        if (eTy) target.y = (float)atof(eTy);
        const char *eYaw = getenv("NFS5_CAM_YAW");
        if (eYaw) s_orbitYaw = (float)atof(eYaw);
    } else {
        // Main Menu — orbiting room view
        fovY = 45.0f;
        orbitRadius = 4.80f;
        orbitHeight = 1.10f;
        target = Vec3(0.0f, 0.75f, 0.0f);
    }
    Vec3 eye(orbitRadius * sinf(s_orbitYaw),
             orbitHeight,
             orbitRadius * cosf(s_orbitYaw));

    // LookAt vectors
    Vec3 F = Normalize(Vec3(target.x - eye.x, target.y - eye.y, target.z - eye.z));
    Vec3 up(0.0f, 1.0f, 0.0f);
    Vec3 R = Normalize(Cross(F, up));
    Vec3 U = Cross(R, F);

    // Authentic Porsche 0x4E8FD0 lighting parameters
    const float ambR = 55.0f / 255.0f;  // 0.216f
    const float ambG = 65.0f / 255.0f;  // 0.255f
    const float ambB = 55.0f / 255.0f;  // 0.216f

    const float dirR = 120.0f / 255.0f; // 0.471f
    const float dirG = 120.0f / 255.0f; // 0.471f
    const float dirB = 120.0f / 255.0f; // 0.471f

    Vec3 lightDir = Normalize(Vec3(0.14f, 0.98f, -0.114f));

    // 1. OpenGL 3D Projection Matrix
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    const float aspect = 640.0f / 480.0f;
    const float zNear = 0.25f;
    const float zFar = 50.0f;
    float top = zNear * tanf(fovY * 0.5f * (float)M_PI / 180.0f);
    float bottom = -top;
    float right = top * aspect;
    float left = -right;
    glFrustum(left, right, bottom, top, zNear, zFar);

    // 2. OpenGL 3D ModelView Matrix (LookAt camera)
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    float m[16] = {
         R.x,  U.x, -F.x, 0.0f,
         R.y,  U.y, -F.y, 0.0f,
         R.z,  U.z, -F.z, 0.0f,
        0.0f, 0.0f,  0.0f, 1.0f
    };
    glMultMatrixf(m);
    glTranslatef(-eye.x, -eye.y, -eye.z);

    // Set 3D render states
    THRASH_setstate(THRASH_STATE_DEPTHBUFFER, 1);
    THRASH_setstate(THRASH_STATE_CULL, THRASH_CULL_NONE);

    // Render loop: Pass 0 = Opaque, Pass 1 = Translucent (additive lights)
    for (int pass = 0; pass < 2; ++pass) {
        if (pass == 0) {
            THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_NONE);
            glDepthMask(GL_TRUE);
        } else {
            THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_ADD);
            glDepthMask(GL_FALSE);
        }

        THRASHTEXTURE *boundTex = (THRASHTEXTURE*)-1;

        for (const auto &mesh : s_meshes) {
            if (mesh.verts.empty() || mesh.tris.empty()) continue;

            // Turntable transform: rotate around (0, 0, 0)
            float cosTurntable = cosf(s_turntableAngle);
            float sinTurntable = sinf(s_turntableAngle);

            // Fan transform: rotate around local center
            float cosFan = cosf(s_fanAngle);
            float sinFan = sinf(s_fanAngle);

            for (const auto &tri : mesh.tris) {
                // Filter by pass: mat == 5 (spotlight) and mat == 6 (ceiling light beams) are additive translucent
                bool isTranslucent = (tri.mat == 5 || tri.mat == 6);
                if ((pass == 0 && isTranslucent) || (pass == 1 && !isTranslucent)) {
                    continue;
                }

                // Check indices
                if (tri.v[0] >= (int)mesh.verts.size() ||
                    tri.v[1] >= (int)mesh.verts.size() ||
                    tri.v[2] >= (int)mesh.verts.size()) continue;

                Vec3 worldV[3];
                for (int k = 0; k < 3; ++k) {
                    Vec3 p = mesh.verts[tri.v[k]];
                    if (mesh.isTurntable) {
                        float px = p.x;
                        float pz = p.z - 0.20f;
                        worldV[k] = Vec3(px * cosTurntable + pz * sinTurntable,
                                         p.y,
                                         -px * sinTurntable + pz * cosTurntable + 0.20f);
                    } else if (mesh.isFan) {
                        worldV[k] = Vec3(mesh.fanCenter.x + p.x * cosFan - p.y * sinFan,
                                         mesh.fanCenter.y + p.x * sinFan + p.y * cosFan,
                                         mesh.fanCenter.z + p.z);
                    } else {
                        worldV[k] = p;
                    }
                }

                // Submit 3D vertices directly to OpenGL pipeline (hardware clipped and perspective-correct)
                THRASHVERTEX tv[3];
                for (int k = 0; k < 3; ++k) {
                    tv[k].x = worldV[k].x;
                    tv[k].y = worldV[k].y;
                    tv[k].z = worldV[k].z;
                    tv[k].w = 1.0f;

                    // UVs
                    if (tri.uv[k] < (int)mesh.uvs.size()) {
                        tv[k].u = mesh.uvs[tri.uv[k]].u;
                        tv[k].v = mesh.uvs[tri.uv[k]].v;
                    } else {
                        tv[k].u = 0.0f;
                        tv[k].v = 0.0f;
                    }

                    tv[k].specular = 0;

                    if (pass == 1) {
                        if (tri.mat == 6) {
                            tv[k].color = 0x2288A0B0; // Subtle translucent cyan/white light beam at ceiling
                        } else {
                            tv[k].color = 0xBBFFFFFF; // Bright circular spotlight on floor
                        }
                    } else {
                        Vec3 vn = (tri.v[k] < (int)mesh.normals.size()) ? mesh.normals[tri.v[k]] : tri.normal;
                        float diff = Dot(vn, lightDir);
                        if (diff < 0.0f) diff = 0.0f;
                        float litR = ambR + dirR * diff;
                        float litG = ambG + dirG * diff;
                        float litB = ambB + dirB * diff;

                        uint32_t colR = (uint32_t)(litR * 255.0f); if (colR > 255) colR = 255;
                        uint32_t colG = (uint32_t)(litG * 255.0f); if (colG > 255) colG = 255;
                        uint32_t colB = (uint32_t)(litB * 255.0f); if (colB > 255) colB = 255;
                        tv[k].color = 0xFF000000 | (colR << 16) | (colG << 8) | colB;
                    }
                }

                // Bind texture if changed
                int mat = (tri.mat >= 0 && tri.mat < 7) ? tri.mat : 0;
                THRASHTEXTURE *curTex = s_textures[mat];
                if (curTex != boundTex) {
                    THRASH_settexture(curTex);
                    boundTex = curTex;
                    if (mat == 1 || mat == 3) {
                        THRASH_setstate(THRASH_STATE_TEXTURECLAMP, 0); // Repeat for floor tiles
                    } else {
                        THRASH_setstate(THRASH_STATE_TEXTURECLAMP, 1); // Clamp
                    }
                }

                THRASH_drawtri(&tv[0], &tv[1], &tv[2]);
                drawnTris[pass]++;
            }
        }

        // If car rendering is enabled and pass == 0 (opaque pass), render shadow and car meshes
        if (pass == 0 && s_renderCar && !s_carMeshes.empty()) {
            float cosTurntable = cosf(s_turntableAngle);
            float sinTurntable = sinf(s_turntableAngle);

            // 1. Car contact shadow on turntable platform
            if (s_carShadowTex) {
                THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_DEFAULT);
                THRASH_settexture(s_carShadowTex);
                THRASH_setstate(THRASH_STATE_TEXTURECLAMP, 1);
                glDepthMask(GL_FALSE);

                float sx = 1.05f, sz = 2.15f;
                float sy = 0.005f;
                Vec3 corners[4] = {
                    Vec3(-sx, sy, -sz),
                    Vec3( sx, sy, -sz),
                    Vec3( sx, sy,  sz),
                    Vec3(-sx, sy,  sz)
                };
                THRASHVERTEX sv[4];
                for (int k = 0; k < 4; ++k) {
                    float px = corners[k].x;
                    float pz = corners[k].z;
                    sv[k].x = px * cosTurntable + pz * sinTurntable;
                    sv[k].y = corners[k].y;
                    sv[k].z = -px * sinTurntable + pz * cosTurntable + 0.20f;
                    sv[k].w = 1.0f;
                    sv[k].color = 0xDDFFFFFF;
                    sv[k].specular = 0;
                }
                sv[0].u = 0.0f; sv[0].v = 0.0f;
                sv[1].u = 1.0f; sv[1].v = 0.0f;
                sv[2].u = 1.0f; sv[2].v = 1.0f;
                sv[3].u = 0.0f; sv[3].v = 1.0f;

                THRASH_drawquad(&sv[0], &sv[1], &sv[2], &sv[3]);
                glDepthMask(GL_TRUE);
            }

            // 2. Car geometry
            THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_NONE);
            THRASH_setstate(THRASH_STATE_TEXTURECLAMP, 1);
            THRASHTEXTURE *boundCarTex = (THRASHTEXTURE*)-1;
            float cr = ((s_carColor >> 16) & 0xFF) / 255.0f;
            float cg = ((s_carColor >> 8) & 0xFF) / 255.0f;
            float cb = (s_carColor & 0xFF) / 255.0f;

            auto TransformCarVertex = [&](const GarageMesh &mesh, int vIdx, const Vec3 &triNormal,
                                          float cosT, float sinT, Vec3 &outPos, Vec3 &outNorm) {
                Vec3 p = mesh.verts[vIdx];
                Vec3 vn = (vIdx < (int)mesh.normals.size()) ? mesh.normals[vIdx] : triNormal;

                // Apply part opening animation around hinge origin
                if (mesh.animPart == CAR_PART_DOOR_LEFT && s_doorT[0] > 0.001f) {
                    float theta = s_doorT[0] * 0.95f;
                    float cosA = cosf(theta), sinA = sinf(theta);
                    float rx = p.x * cosA + p.z * sinA;
                    float rz = -p.x * sinA + p.z * cosA;
                    p.x = rx; p.z = rz;
                    float nrx = vn.x * cosA + vn.z * sinA;
                    float nrz = -vn.x * sinA + vn.z * cosA;
                    vn.x = nrx; vn.z = nrz;
                } else if (mesh.animPart == CAR_PART_DOOR_RIGHT && s_doorT[1] > 0.001f) {
                    float theta = -s_doorT[1] * 0.95f;
                    float cosA = cosf(theta), sinA = sinf(theta);
                    float rx = p.x * cosA + p.z * sinA;
                    float rz = -p.x * sinA + p.z * cosA;
                    p.x = rx; p.z = rz;
                    float nrx = vn.x * cosA + vn.z * sinA;
                    float nrz = -vn.x * sinA + vn.z * cosA;
                    vn.x = nrx; vn.z = nrz;
                } else if (mesh.animPart == CAR_PART_HOOD && s_hoodT > 0.001f) {
                    float theta = s_hoodT * 0.85f;
                    float cosA = cosf(theta), sinA = sinf(theta);
                    float ry = p.y * cosA - p.z * sinA;
                    float rz = p.y * sinA + p.z * cosA;
                    p.y = ry; p.z = rz;
                    float nry = vn.y * cosA - vn.z * sinA;
                    float nrz = vn.y * sinA + vn.z * cosA;
                    vn.y = nry; vn.z = nrz;
                } else if (mesh.animPart == CAR_PART_TRUNK && s_trunkT > 0.001f) {
                    float theta = -s_trunkT * 0.80f;
                    float cosA = cosf(theta), sinA = sinf(theta);
                    float ry = p.y * cosA - p.z * sinA;
                    float rz = p.y * sinA + p.z * cosA;
                    p.y = ry; p.z = rz;
                    float nry = vn.y * cosA - vn.z * sinA;
                    float nrz = vn.y * sinA + vn.z * cosA;
                    vn.y = nry; vn.z = nrz;
                }

                // Apply local RT transform
                float px, py, pz;
                if (mesh.hasRT) {
                    if (mesh.isIdentRT) {
                        px = p.x + mesh.centerOffset.x;
                        py = p.y + mesh.centerOffset.y;
                        pz = p.z + mesh.centerOffset.z;
                    } else {
                        px = p.x * mesh.rtMat[0] + p.y * mesh.rtMat[4] + p.z * mesh.rtMat[8]  + mesh.centerOffset.x;
                        py = p.x * mesh.rtMat[1] + p.y * mesh.rtMat[5] + p.z * mesh.rtMat[9]  + mesh.centerOffset.y;
                        pz = p.x * mesh.rtMat[2] + p.y * mesh.rtMat[6] + p.z * mesh.rtMat[10] + mesh.centerOffset.z;
                        float nx = vn.x * mesh.rtMat[0] + vn.y * mesh.rtMat[4] + vn.z * mesh.rtMat[8];
                        float ny = vn.x * mesh.rtMat[1] + vn.y * mesh.rtMat[5] + vn.z * mesh.rtMat[9];
                        float nz = vn.x * mesh.rtMat[2] + vn.y * mesh.rtMat[6] + vn.z * mesh.rtMat[10];
                        vn = Vec3(nx, ny, nz);
                    }
                } else {
                    px = p.x;
                    py = p.y;
                    pz = p.z;
                }

                // Turntable rotation
                outPos = Vec3(px * cosT + pz * sinT,
                              py,
                              -px * sinT + pz * cosT + 0.20f);

                outNorm = Vec3(vn.x * cosT + vn.z * sinT,
                               vn.y,
                               -vn.x * sinT + vn.z * cosT);
            };

            for (const auto &mesh : s_carMeshes) {
                if (mesh.verts.empty() || mesh.tris.empty() || !IsActiveCarMesh(mesh.name)) continue;

                for (const auto &tri : mesh.tris) {
                    int mat = tri.mat;
                    bool isPaint = (mat == 4 || mat == 15 || mesh.name == "SunRoof");
                    bool isGlass = (!isPaint && (mesh.name == "DoorWindow" || mat == 31 || mat == 37 || mat == 38 || mat == 39));

                    // Skip glass tris in opaque pass — handled in transparent pass below
                    if (isGlass) continue;

                    if (tri.v[0] >= (int)mesh.verts.size() ||
                        tri.v[1] >= (int)mesh.verts.size() ||
                        tri.v[2] >= (int)mesh.verts.size()) continue;

                    Vec3 worldV[3];
                    Vec3 worldN[3];
                    for (int k = 0; k < 3; ++k) {
                        TransformCarVertex(mesh, tri.v[k], tri.normal, cosTurntable, sinTurntable, worldV[k], worldN[k]);
                    }

                    // Determine texture atlas
                    THRASHTEXTURE *targetTex = nullptr;
                    if (isPaint) {
                        // Body paint panels: pure untextured glossy metal!
                        targetTex = nullptr;
                    } else if (mat == 32 || mat == 33 || mat == 34 || mat == 29) {
                        // Wheels, tires, undercarriage, license
                        targetTex = s_carExtIntTex;
                    } else if (mat == 21 || mat == 22 || mat == 23 || mat == 24 || mat == 25 || mat == 27 || mat == 30) {
                        // Interior cabin
                        targetTex = s_carInteriorTex;
                    } else {
                        // Exterior details (grilles, lights, badges, handles)
                        targetTex = s_carExteriorTex;
                    }

                    if (targetTex != boundCarTex) {
                        THRASH_settexture(targetTex);
                        boundCarTex = targetTex;
                    }

                    THRASHVERTEX tv[3];
                    for (int k = 0; k < 3; ++k) {
                        tv[k].x = worldV[k].x;
                        tv[k].y = worldV[k].y;
                        tv[k].z = worldV[k].z;
                        tv[k].w = 1.0f;
                        if (tri.uv[k] < (int)mesh.uvs.size()) {
                            tv[k].u = mesh.uvs[tri.uv[k]].u;
                            tv[k].v = mesh.uvs[tri.uv[k]].v;
                        } else {
                            tv[k].u = 0.0f;
                            tv[k].v = 0.0f;
                        }
                        tv[k].specular = 0;

                        float diff = Dot(worldN[k], lightDir);
                        if (diff < 0.0f) diff = 0.0f;

                        // Authentic car lighting formula (cardif multiplier)
                        float litR = ambR + dirR * (diff * 1.5f);
                        float litG = ambG + dirG * (diff * 1.5f);
                        float litB = ambB + dirB * (diff * 1.5f);

                        if (isPaint) {
                            // Body paint panels: modulate with s_carColor + specular highlight
                            Vec3 viewDir = Normalize(Vec3(eye.x - worldV[k].x, eye.y - worldV[k].y, eye.z - worldV[k].z));
                            Vec3 H = Normalize(Vec3(lightDir.x + viewDir.x, lightDir.y + viewDir.y, lightDir.z + viewDir.z));
                            float spec = Dot(worldN[k], H);
                            if (spec > 0.0f) {
                                spec = powf(spec, 24.0f) * 0.45f;
                            } else {
                                spec = 0.0f;
                            }

                            uint32_t lr = (uint32_t)((litR * cr + spec) * 255.0f); if (lr > 255) lr = 255;
                            uint32_t lg = (uint32_t)((litG * cg + spec) * 255.0f); if (lg > 255) lg = 255;
                            uint32_t lb = (uint32_t)((litB * cb + spec) * 255.0f); if (lb > 255) lb = 255;
                            tv[k].color = 0xFF000000 | (lr << 16) | (lg << 8) | lb;
                        } else {
                            // Lights, handles, badges, grille, interior, wheels
                            uint32_t lr = (uint32_t)(litR * 255.0f); if (lr > 255) lr = 255;
                            uint32_t lg = (uint32_t)(litG * 255.0f); if (lg > 255) lg = 255;
                            uint32_t lb = (uint32_t)(litB * 255.0f); if (lb > 255) lb = 255;
                            tv[k].color = 0xFF000000 | (lr << 16) | (lg << 8) | lb;
                        }
                    }
                    THRASH_drawtri(&tv[0], &tv[1], &tv[2]);
                    drawnTris[pass]++;
                }
            }

            // Transparent glass pass: render windshield and window glass with alpha blending
            THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_DEFAULT);
            glDepthMask(GL_FALSE);
            THRASH_settexture(NULL);

            for (const auto &mesh : s_carMeshes) {
                if (mesh.verts.empty() || mesh.tris.empty() || !IsActiveCarMesh(mesh.name)) continue;

                for (const auto &tri : mesh.tris) {
                    int mat = tri.mat;
                    bool isPaint = (mat == 4 || mat == 15 || mesh.name == "SunRoof");
                    bool isGlass = (!isPaint && (mesh.name == "DoorWindow" || mat == 31 || mat == 37 || mat == 38 || mat == 39));
                    if (!isGlass) continue; // only glass

                    if (tri.v[0] >= (int)mesh.verts.size() ||
                        tri.v[1] >= (int)mesh.verts.size() ||
                        tri.v[2] >= (int)mesh.verts.size()) continue;

                    Vec3 worldV[3];
                    Vec3 worldN[3];
                    for (int k = 0; k < 3; ++k) {
                        TransformCarVertex(mesh, tri.v[k], tri.normal, cosTurntable, sinTurntable, worldV[k], worldN[k]);
                    }

                    THRASHVERTEX tv[3];
                    for (int k = 0; k < 3; ++k) {
                        tv[k].x = worldV[k].x;
                        tv[k].y = worldV[k].y;
                        tv[k].z = worldV[k].z;
                        tv[k].w = 1.0f;
                        tv[k].u = 0.0f;
                        tv[k].v = 0.0f;
                        tv[k].specular = 0;

                        float diff = Dot(worldN[k], lightDir);
                        if (diff < 0.0f) diff = 0.0f;
                        float litR = ambR + dirR * (diff * 1.5f);
                        float litG = ambG + dirG * (diff * 1.5f);
                        float litB = ambB + dirB * (diff * 1.5f);

                        // Semi-transparent tinted glass
                        uint32_t lr = (uint32_t)(litR * 0x1A);
                        uint32_t lg = (uint32_t)(litG * 0x26);
                        uint32_t lb = (uint32_t)(litB * 0x36);
                        tv[k].color = 0x78000000 | (lr << 16) | (lg << 8) | lb;
                    }
                    THRASH_drawtri(&tv[0], &tv[1], &tv[2]);
                    drawnTris[pass]++;
                }
            }

            glDepthMask(GL_TRUE);
            THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_NONE);
        }
    }

    if (s_renderFrame <= 3) {
        printf("FEGarage3D_Render [frame %d]: drawnTris pass0=%d, pass1=%d\n",
               s_renderFrame, drawnTris[0], drawnTris[1]);
    }

    // Restore 2D matrix state (virtual 640x480 screen)
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, 640, 480, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Restore 2D render state
    THRASH_settexture(NULL);
    glDepthMask(GL_TRUE);
    THRASH_setstate(THRASH_STATE_DEPTHBUFFER, 0);
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_DEFAULT);
    THRASH_setstate(THRASH_STATE_CULL, THRASH_CULL_NONE);
}

void FEGarage3D_SetRenderCar(int enable)
{
    s_renderCar = (enable != 0);
}

void FEGarage3D_SetCarColor(uint32_t argb)
{
    s_carColor = argb;
}

void FEGarage3D_SetCarVariant(int variant, int roofOpen)
{
    s_carVariant = variant;
    s_carRoofOpen = roofOpen ? 1 : 0;
}

int FEGarage3D_GetCarVariant(void)
{
    return s_carVariant;
}

void FEGarage3D_SetHeadlights(int mode)
{
    s_headlightsMode = mode ? 1 : 0;
}

int FEGarage3D_GetRenderCar(void)
{
    return s_renderCar ? 1 : 0;
}

uint32_t FEGarage3D_GetCarColor(void)
{
    return s_carColor;
}

void FEGarage3D_AddTurntableAngle(float delta)
{
    s_turntableAngle += delta;
}

void FEGarage3D_SetTurntableAngle(float angle)
{
    s_turntableAngle = angle;
}

float FEGarage3D_GetTurntableAngle(void)
{
    return s_turntableAngle;
}

void FEGarage3D_SetOrbitYaw(float yaw)
{
    s_orbitYaw = yaw;
}

float FEGarage3D_GetOrbitYaw(void)
{
    return s_orbitYaw;
}

void FEGarage3D_ToggleDriverDoor(void)
{
    s_doorTarget[0] = (s_doorTarget[0] > 0.5f) ? 0.0f : 1.0f;
}

void FEGarage3D_TogglePassengerDoor(void)
{
    s_doorTarget[1] = (s_doorTarget[1] > 0.5f) ? 0.0f : 1.0f;
}

void FEGarage3D_ToggleHood(void)
{
    s_hoodTarget = (s_hoodTarget > 0.5f) ? 0.0f : 1.0f;
}

void FEGarage3D_ToggleTrunk(void)
{
    s_trunkTarget = (s_trunkTarget > 0.5f) ? 0.0f : 1.0f;
}

void FEGarage3D_ToggleAllDoors(void)
{
    bool anyOpen = (s_doorTarget[0] > 0.5f || s_doorTarget[1] > 0.5f || s_hoodTarget > 0.5f || s_trunkTarget > 0.5f);
    float target = anyOpen ? 0.0f : 1.0f;
    s_doorTarget[0] = target;
    s_doorTarget[1] = target;
    s_hoodTarget    = target;
    s_trunkTarget   = target;
}

int FEGarage3D_GetPartOpen(int part)
{
    switch (part) {
        case 0: return (s_doorTarget[0] > 0.5f) ? 1 : 0;
        case 1: return (s_doorTarget[1] > 0.5f) ? 1 : 0;
        case 2: return (s_hoodTarget > 0.5f) ? 1 : 0;
        case 3: return (s_trunkTarget > 0.5f) ? 1 : 0;
        default: return 0;
    }
}

void FEGarage3D_SetDoorsImmediate(float t)
{
    s_doorTarget[0] = s_doorT[0] = t;
    s_doorTarget[1] = s_doorT[1] = t;
    s_hoodTarget    = s_hoodT    = t;
    s_trunkTarget   = s_trunkT   = t;
}

void FEGarage3D_SetPartOpenImmediate(int part, float t)
{
    switch (part) {
        case 0: s_doorTarget[0] = s_doorT[0] = t; break;
        case 1: s_doorTarget[1] = s_doorT[1] = t; break;
        case 2: s_hoodTarget    = s_hoodT    = t; break;
        case 3: s_trunkTarget   = s_trunkT   = t; break;
        default: break;
    }
}

void FEGarage3D_SetAutoRotate(int enable)
{
    s_autoRotate = (enable != 0);
}

int FEGarage3D_GetAutoRotate(void)
{
    return s_autoRotate ? 1 : 0;
}

static char s_licensePlateText[32] = "ALEX";

void FEGarage3D_SetLicensePlateText(const char *text)
{
    if (text) {
        strncpy(s_licensePlateText, text, sizeof(s_licensePlateText) - 1);
        s_licensePlateText[sizeof(s_licensePlateText) - 1] = '\0';
    }
}

const char* FEGarage3D_GetLicensePlateText(void)
{
    return s_licensePlateText;
}

static Vec2 ProjectCarPoint(const Vec3 &p, float turntableAngle) {
    float cosT = cosf(turntableAngle);
    float sinT = sinf(turntableAngle);
    float pz = p.z - 0.20f;
    float wx = p.x * cosT + pz * sinT;
    float wy = p.y;
    float wz = -p.x * sinT + pz * cosT + 0.20f;

    float orbitRadius = 6.60f;
    float orbitHeight = 1.60f;
    Vec3 target(-0.45f, 0.32f, 0.0f);
    float yaw = s_orbitYaw;
    if (yaw == 0.0f || yaw == -0.65f) yaw = -0.54f;
    Vec3 eye(orbitRadius * sinf(yaw), orbitHeight, orbitRadius * cosf(yaw));

    Vec3 F = Normalize(Vec3(target.x - eye.x, target.y - eye.y, target.z - eye.z));
    Vec3 up(0.0f, 1.0f, 0.0f);
    Vec3 R = Normalize(Cross(F, up));
    Vec3 U = Cross(R, F);

    Vec3 d(wx - eye.x, wy - eye.y, wz - eye.z);
    float vx = Dot(d, R);
    float vy = Dot(d, U);
    float vz = Dot(d, F);

    float fovY = 38.0f;
    float aspect = 640.0f / 480.0f;
    float top = tanf(fovY * 0.5f * (float)M_PI / 180.0f);
    float right = top * aspect;

    if (vz <= 0.1f) return Vec2(-1000.0f, -1000.0f);

    float ndcX = (vx / vz) / right;
    float ndcY = (vy / vz) / top;

    float sx = (ndcX + 1.0f) * 0.5f * 640.0f;
    float sy = (1.0f - ndcY) * 0.5f * 480.0f;
    return Vec2(sx, sy);
}

int FEGarage3D_PickPart(int screenX, int screenY)
{
    if (!s_renderCar || !s_initialized) return 0;

    // 1. Check Hood (front trunk)
    Vec2 hoodPt = ProjectCarPoint(Vec3(0.0f, 0.65f, -1.40f), s_turntableAngle);
    float dxH = (float)screenX - hoodPt.u;
    float dyH = (float)screenY - hoodPt.v;
    if (dxH * dxH + dyH * dyH <= 75.0f * 75.0f) {
        return 3; // Hood
    }

    // 2. Check Driver Door (left)
    Vec2 ddoorPt = ProjectCarPoint(Vec3(0.85f, 0.65f, -0.05f), s_turntableAngle);
    float dxD = (float)screenX - ddoorPt.u;
    float dyD = (float)screenY - ddoorPt.v;
    if (dxD * dxD + dyD * dyD <= 60.0f * 60.0f) {
        return 1; // Driver door
    }

    // 3. Check Passenger Door (right)
    Vec2 pdoorPt = ProjectCarPoint(Vec3(-0.85f, 0.65f, -0.05f), s_turntableAngle);
    float dxP = (float)screenX - pdoorPt.u;
    float dyP = (float)screenY - pdoorPt.v;
    if (dxP * dxP + dyP * dyP <= 60.0f * 60.0f) {
        return 2; // Passenger door
    }

    // 4. Check Trunk / Engine Lid (rear)
    Vec2 trunkPt = ProjectCarPoint(Vec3(0.0f, 0.85f, 1.30f), s_turntableAngle);
    float dxT = (float)screenX - trunkPt.u;
    float dyT = (float)screenY - trunkPt.v;
    if (dxT * dxT + dyT * dyT <= 65.0f * 65.0f) {
        return 4; // Trunk / Engine lid
    }

    // 5. Check Turntable / Car Body
    Vec2 centerPt = ProjectCarPoint(Vec3(0.0f, 0.40f, 0.0f), s_turntableAngle);
    float dxC = (float)screenX - centerPt.u;
    float dyC = (float)screenY - centerPt.v;
    if (dxC * dxC + dyC * dyC <= 195.0f * 195.0f) {
        return 5; // Turntable / Car body
    }

    return 0;
}

void FEGarage3D_RenderCockpit(float steerAngle, float speedKmh, float rpm, float headBobX, float headBobY)
{
    if (!s_initialized) {
        if (!FEGarage3D_Init()) return;
    }

    // Cockpit Camera parameters
    float fovY = 56.0f;
    const float aspect = 640.0f / 480.0f;
    const float zNear = 0.05f;
    const float zFar = 50.0f;

    // Driver eye position in cabin (Authentic Porsche 993 LHD driver camera)
    Vec3 eye(-0.35f + headBobX, 0.98f + headBobY, 0.45f);
    Vec3 target(-0.16f + headBobX * 0.5f, 0.76f + headBobY * 0.5f, -4.0f);

    Vec3 F = Normalize(Vec3(target.x - eye.x, target.y - eye.y, target.z - eye.z));
    Vec3 up(0.0f, 1.0f, 0.0f);
    Vec3 R = Normalize(Cross(F, up));
    Vec3 U = Cross(R, F);

    // 1. OpenGL 3D Projection Matrix
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    float top = zNear * tanf(fovY * 0.5f * (float)M_PI / 180.0f);
    float bottom = -top;
    float right = top * aspect;
    float left = -right;
    glFrustum(left, right, bottom, top, zNear, zFar);

    // 2. OpenGL 3D ModelView Matrix (LookAt camera)
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    float m[16] = {
         R.x,  U.x, -F.x, 0.0f,
         R.y,  U.y, -F.y, 0.0f,
         R.z,  U.z, -F.z, 0.0f,
        0.0f, 0.0f,  0.0f, 1.0f
    };
    glMultMatrixf(m);
    glTranslatef(-eye.x, -eye.y, -eye.z);

    // Set 3D render states
    THRASH_setstate(THRASH_STATE_DEPTHBUFFER, 1);
    THRASH_setstate(THRASH_STATE_CULL, THRASH_CULL_NONE);
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_NONE);
    glDepthMask(GL_TRUE);

    // Interior lighting parameters (warm cashmere beige leather interior)
    const float ambR = 135.0f / 255.0f;
    const float ambG = 115.0f / 255.0f;
    const float ambB = 90.0f  / 255.0f;

    const float dirR = 160.0f / 255.0f;
    const float dirG = 140.0f / 255.0f;
    const float dirB = 110.0f / 255.0f;

    Vec3 lightDir = Normalize(Vec3(0.2f, 0.9f, -0.3f));

    THRASHTEXTURE *boundTex = (THRASHTEXTURE*)-1;

    // Render cockpit meshes (clean interior view without camera-clipping seats/roof/low-poly wheel)
    for (const auto &mesh : s_carMeshes) {
        if (mesh.verts.empty() || mesh.tris.empty()) continue;

        bool isWiper = (mesh.name == "Wiper1a");
        bool isHood = (mesh.name == "HoodOut");
        bool isDriverMirror = (mesh.name == "SideMirror" && mesh.animPart == CAR_PART_DOOR_LEFT);

        if (!isWiper && !isHood && !isDriverMirror) continue;

        for (const auto &tri : mesh.tris) {
            int mat = tri.mat;
            bool isGlass = (mesh.name == "DoorWindow" || mat == 31 || mat == 37 || mat == 38 || mat == 39);
            if (isGlass) continue;

            if (tri.v[0] >= (int)mesh.verts.size() ||
                tri.v[1] >= (int)mesh.verts.size() ||
                tri.v[2] >= (int)mesh.verts.size()) continue;

            Vec3 worldV[3];
            Vec3 worldN[3];

            for (int k = 0; k < 3; ++k) {
                int vi = tri.v[k];
                Vec3 p = mesh.verts[vi];
                Vec3 vn = (vi < (int)mesh.normals.size()) ? mesh.normals[vi] : tri.normal;

                if (mesh.hasRT) {
                    if (mesh.isIdentRT) {
                        p.x += mesh.centerOffset.x;
                        p.y += mesh.centerOffset.y;
                        p.z += mesh.centerOffset.z;
                    } else {
                        float px = p.x * mesh.rtMat[0] + p.y * mesh.rtMat[4] + p.z * mesh.rtMat[8]  + mesh.centerOffset.x;
                        float py = p.x * mesh.rtMat[1] + p.y * mesh.rtMat[5] + p.z * mesh.rtMat[9]  + mesh.centerOffset.y;
                        float pz = p.x * mesh.rtMat[2] + p.y * mesh.rtMat[6] + p.z * mesh.rtMat[10] + mesh.centerOffset.z;
                        float nx = vn.x * mesh.rtMat[0] + vn.y * mesh.rtMat[4] + vn.z * mesh.rtMat[8];
                        float ny = vn.x * mesh.rtMat[1] + vn.y * mesh.rtMat[5] + vn.z * mesh.rtMat[9];
                        float nz = vn.x * mesh.rtMat[2] + vn.y * mesh.rtMat[6] + vn.z * mesh.rtMat[10];
                        p = Vec3(px, py, pz);
                        vn = Vec3(nx, ny, nz);
                    }
                }

                // Invert X from car model coordinates to OpenGL driver world space
                p.x = -p.x;
                vn.x = -vn.x;

                worldV[k] = p;
                worldN[k] = vn;
            }

            // After X inversion, winding order is reversed; swap vertices 1 and 2
            Vec3 v0 = worldV[0];
            Vec3 v1 = worldV[2];
            Vec3 v2 = worldV[1];
            Vec2 uv0 = (tri.uv[0] < (int)mesh.uvs.size()) ? mesh.uvs[tri.uv[0]] : Vec2(0, 0);
            Vec2 uv1 = (tri.uv[2] < (int)mesh.uvs.size()) ? mesh.uvs[tri.uv[2]] : Vec2(0, 0);
            Vec2 uv2 = (tri.uv[1] < (int)mesh.uvs.size()) ? mesh.uvs[tri.uv[1]] : Vec2(0, 0);

            Vec3 faceN = Normalize(Cross(v1 - v0, v2 - v0));

            THRASHTEXTURE *targetTex = nullptr;
            if (isHood) {
                targetTex = nullptr;
            } else if (isWiper) {
                targetTex = nullptr;
            } else if (mat == 21 || mat == 22 || mat == 23 || mat == 24 || mat == 25 || mat == 27 || mat == 30) {
                targetTex = s_carInteriorTex;
            } else {
                targetTex = s_carInteriorTex;
            }

            if (targetTex != boundTex) {
                THRASH_settexture(targetTex);
                boundTex = targetTex;
            }

            THRASHVERTEX tv[3];
            Vec3 vList[3] = { v0, v1, v2 };
            Vec2 uvList[3] = { uv0, uv1, uv2 };

            for (int k = 0; k < 3; ++k) {
                tv[k].x = vList[k].x;
                tv[k].y = vList[k].y;
                tv[k].z = vList[k].z;
                tv[k].w = 1.0f;
                tv[k].u = uvList[k].u;
                tv[k].v = uvList[k].v;
                tv[k].specular = 0;

                float diff = Dot(faceN, lightDir);
                if (diff < 0.0f) diff = 0.0f;

                float litR = ambR + dirR * diff;
                float litG = ambG + dirG * diff;
                float litB = ambB + dirB * diff;

                if (isHood) {
                    // Authentic hood reflecting selected car color with lighting
                    float baseR = ((s_carColor >> 16) & 0xFF) / 255.0f;
                    float baseG = ((s_carColor >> 8) & 0xFF) / 255.0f;
                    float baseB = (s_carColor & 0xFF) / 255.0f;
                    litR = baseR * (0.75f + 0.25f * diff);
                    litG = baseG * (0.75f + 0.25f * diff);
                    litB = baseB * (0.75f + 0.25f * diff);
                } else if (isWiper) {
                    // Matte dark metallic wiper arms
                    litR = 0.18f + 0.06f * diff;
                    litG = 0.18f + 0.06f * diff;
                    litB = 0.18f + 0.06f * diff;
                }

                uint32_t lr = (uint32_t)(litR * 255.0f); if (lr > 255) lr = 255;
                uint32_t lg = (uint32_t)(litG * 255.0f); if (lg > 255) lg = 255;
                uint32_t lb = (uint32_t)(litB * 255.0f); if (lb > 255) lb = 255;
                tv[k].color = 0xFF000000 | (lr << 16) | (lg << 8) | lb;
            }
            THRASH_drawtri(&tv[0], &tv[1], &tv[2]);
        }
    }

    // Restore 2D matrix state (virtual 640x480 screen)
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    // Restore 2D render state
    THRASH_settexture(NULL);
    glDepthMask(GL_TRUE);
    THRASH_setstate(THRASH_STATE_DEPTHBUFFER, 0);
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_NONE);
    THRASH_setstate(THRASH_STATE_CULL, THRASH_CULL_NONE);

    // Helper lambdas for drawing circles and rings
    auto DrawSolidCircle = [](float cx, float cy, float r, uint32_t color, int segments) {
        THRASHVERTEX cv[3];
        cv[0].x = cx; cv[0].y = cy; cv[0].z = 0.5f; cv[0].w = 1.0f;
        cv[0].color = color; cv[0].specular = 0; cv[0].u = 0; cv[0].v = 0;
        for (int i = 0; i < segments; ++i) {
            float a0 = (float)i * 2.0f * (float)M_PI / (float)segments;
            float a1 = (float)(i + 1) * 2.0f * (float)M_PI / (float)segments;
            cv[1].x = cx + cosf(a0) * r; cv[1].y = cy + sinf(a0) * r; cv[1].z = 0.5f; cv[1].w = 1.0f;
            cv[1].color = color; cv[1].specular = 0; cv[1].u = 0; cv[1].v = 0;
            cv[2].x = cx + cosf(a1) * r; cv[2].y = cy + sinf(a1) * r; cv[2].z = 0.5f; cv[2].w = 1.0f;
            cv[2].color = color; cv[2].specular = 0; cv[2].u = 0; cv[2].v = 0;
            THRASH_drawtri(&cv[0], &cv[1], &cv[2]);
        }
    };

    auto DrawRing = [](float cx, float cy, float rIn, float rOut, uint32_t color, int segments) {
        THRASHVERTEX qv[4];
        for (int i = 0; i < segments; ++i) {
            float a0 = (float)i * 2.0f * (float)M_PI / (float)segments;
            float a1 = (float)(i + 1) * 2.0f * (float)M_PI / (float)segments;
            float c0 = cosf(a0), s0 = sinf(a0);
            float c1 = cosf(a1), s1 = sinf(a1);
            qv[0].x = cx + c0 * rIn;  qv[0].y = cy + s0 * rIn;  qv[0].z = 0.5f; qv[0].w = 1.0f; qv[0].color = color; qv[0].specular = 0; qv[0].u = 0; qv[0].v = 0;
            qv[1].x = cx + c0 * rOut; qv[1].y = cy + s0 * rOut; qv[1].z = 0.5f; qv[1].w = 1.0f; qv[1].color = color; qv[1].specular = 0; qv[1].u = 0; qv[1].v = 0;
            qv[2].x = cx + c1 * rOut; qv[2].y = cy + s1 * rOut; qv[2].z = 0.5f; qv[2].w = 1.0f; qv[2].color = color; qv[2].specular = 0; qv[2].u = 0; qv[2].v = 0;
            qv[3].x = cx + c1 * rIn;  qv[3].y = cy + s1 * rIn;  qv[3].z = 0.5f; qv[3].w = 1.0f; qv[3].color = color; qv[3].specular = 0; qv[3].u = 0; qv[3].v = 0;
            THRASH_drawquad(&qv[0], &qv[1], &qv[2], &qv[3]);
        }
    };

    // 1. Render Porsche 993 cashmere beige interior dashboard structure
    float bobX = headBobX * 20.0f;
    float bobY = headBobY * 20.0f;

    // Left door inner panel
    THRASHVERTEX dp[4];
    dp[0].x = 0.0f;  dp[0].y = 358.0f + bobY; dp[0].z = 0.5f; dp[0].w = 1.0f; dp[0].color = 0xFF6A4728; dp[0].specular = 0; dp[0].u = 0; dp[0].v = 0;
    dp[1].x = 88.0f + bobX; dp[1].y = 358.0f + bobY; dp[1].z = 0.5f; dp[1].w = 1.0f; dp[1].color = 0xFF7D5836; dp[1].specular = 0; dp[1].u = 0; dp[1].v = 0;
    dp[2].x = 88.0f + bobX; dp[2].y = 480.0f; dp[2].z = 0.5f; dp[2].w = 1.0f; dp[2].color = 0xFF634123; dp[2].specular = 0; dp[2].u = 0; dp[2].v = 0;
    dp[3].x = 0.0f;  dp[3].y = 480.0f;        dp[3].z = 0.5f; dp[3].w = 1.0f; dp[3].color = 0xFF54341A; dp[3].specular = 0; dp[3].u = 0; dp[3].v = 0;
    THRASH_drawquad(&dp[0], &dp[1], &dp[2], &dp[3]);

    // A-pillar on left side
    THRASHVERTEX ap[4];
    ap[0].x = 0.0f;  ap[0].y = 0.0f;   ap[0].z = 0.5f; ap[0].w = 1.0f; ap[0].color = 0xFF583B22; ap[0].specular = 0; ap[0].u = 0; ap[0].v = 0;
    ap[1].x = 18.0f; ap[1].y = 0.0f;   ap[1].z = 0.5f; ap[1].w = 1.0f; ap[1].color = 0xFF7A5636; ap[1].specular = 0; ap[1].u = 0; ap[1].v = 0;
    ap[2].x = 88.0f + bobX; ap[2].y = 360.0f + bobY; ap[2].z = 0.5f; ap[2].w = 1.0f; ap[2].color = 0xFF825D3B; ap[2].specular = 0; ap[2].u = 0; ap[2].v = 0;
    ap[3].x = 0.0f;  ap[3].y = 360.0f + bobY; ap[3].z = 0.5f; ap[3].w = 1.0f; ap[3].color = 0xFF583B22; ap[3].specular = 0; ap[3].u = 0; ap[3].v = 0;
    THRASH_drawquad(&ap[0], &ap[1], &ap[2], &ap[3]);

    // Lower dashboard leather apron (from cowl bottom down to screen edge)
    THRASHVERTEX db[4];
    db[0].x = 0.0f;   db[0].y = 360.0f + bobY; ap[0].z = 0.5f; db[0].w = 1.0f; db[0].color = 0xFF8C6641; db[0].specular = 0; db[0].u = 0; db[0].v = 0;
    db[1].x = 640.0f; db[1].y = 345.0f + bobY; ap[1].z = 0.5f; db[1].w = 1.0f; db[1].color = 0xFF9E7750; db[1].specular = 0; db[1].u = 0; db[1].v = 0;
    db[2].x = 640.0f; db[2].y = 480.0f;        ap[2].z = 0.5f; db[2].w = 1.0f; db[2].color = 0xFF7A5432; db[2].specular = 0; db[2].u = 0; db[2].v = 0;
    db[3].x = 0.0f;   db[3].y = 480.0f;        ap[3].z = 0.5f; db[3].w = 1.0f; db[3].color = 0xFF6D4828; db[3].specular = 0; db[3].u = 0; db[3].v = 0;
    THRASH_drawquad(&db[0], &db[1], &db[2], &db[3]);

    // Upper dashboard cowl: curves over the 5 dials
    const int cowlSegs = 16;
    float cowlX[17];
    float cowlY[17];
    for (int i = 0; i <= cowlSegs; ++i) {
        float t = (float)i / (float)cowlSegs;
        if (t < 0.15f) {
            // Transition from left pillar to cluster hood
            float u = t / 0.15f;
            cowlX[i] = 70.0f + u * 125.0f + bobX;
            cowlY[i] = 360.0f - u * 72.0f + bobY;
        } else if (t < 0.80f) {
            // Instrument binnacle arch
            float u = (t - 0.15f) / 0.65f;
            float archAngle = (1.0f - u) * (float)M_PI;
            cowlX[i] = 195.0f + u * 290.0f + bobX;
            cowlY[i] = 288.0f - sinf(archAngle) * 15.0f + bobY;
        } else {
            // Step down to passenger dash ledge
            float u = (t - 0.80f) / 0.20f;
            cowlX[i] = 485.0f + u * 155.0f + bobX;
            cowlY[i] = 288.0f + u * 24.0f + bobY;
        }
    }

    for (int i = 0; i < cowlSegs; ++i) {
        THRASHVERTEX cvq[4];
        cvq[0].x = cowlX[i];     cvq[0].y = cowlY[i];     cvq[0].z = 0.5f; cvq[0].w = 1.0f; cvq[0].color = 0xFFB38D66; cvq[0].specular = 0; cvq[0].u = 0; cvq[0].v = 0;
        cvq[1].x = cowlX[i+1];   cvq[1].y = cowlY[i+1];   cvq[1].z = 0.5f; cvq[1].w = 1.0f; cvq[1].color = 0xFFB38D66; cvq[1].specular = 0; cvq[1].u = 0; cvq[1].v = 0;
        cvq[2].x = cowlX[i+1];   cvq[2].y = cowlY[i+1] + 80.0f; cvq[2].z = 0.5f; cvq[2].w = 1.0f; cvq[2].color = 0xFF8A6540; cvq[2].specular = 0; cvq[2].u = 0; cvq[2].v = 0;
        cvq[3].x = cowlX[i];     cvq[3].y = cowlY[i] + 80.0f;   cvq[3].z = 0.5f; cvq[3].w = 1.0f; cvq[3].color = 0xFF8A6540; cvq[3].specular = 0; cvq[3].u = 0; cvq[3].v = 0;
        THRASH_drawquad(&cvq[0], &cvq[1], &cvq[2], &cvq[3]);

        // Highlight line along cowl top ridge
        THRASHVERTEX hlv[2];
        hlv[0].x = cowlX[i];   hlv[0].y = cowlY[i];   hlv[0].z = 0.5f; hlv[0].w = 1.0f; hlv[0].color = 0xFFC9A47D; hlv[0].specular = 0; hlv[0].u = 0; hlv[0].v = 0;
        hlv[1].x = cowlX[i+1]; hlv[1].y = cowlY[i+1]; hlv[1].z = 0.5f; hlv[1].w = 1.0f; hlv[1].color = 0xFFC9A47D; hlv[1].specular = 0; hlv[1].u = 0; hlv[1].v = 0;
        THRASH_drawline(&hlv[0], &hlv[1]);
    }

    // Recessed dark matte instrument panel housing the 5 dials (arched to match dials)
    DrawSolidCircle(224.0f + bobX, 346.0f + bobY, 23.0f, 0xFF141312, 20);
    DrawSolidCircle(268.0f + bobX, 338.0f + bobY, 28.0f, 0xFF141312, 20);
    DrawSolidCircle(328.0f + bobX, 326.0f + bobY, 36.0f, 0xFF141312, 20);
    DrawSolidCircle(390.0f + bobX, 336.0f + bobY, 30.0f, 0xFF141312, 20);
    DrawSolidCircle(440.0f + bobX, 348.0f + bobY, 24.0f, 0xFF141312, 20);

    THRASHVERTEX pan[4];
    pan[0].x = 224.0f + bobX; pan[0].y = 295.0f + bobY; pan[0].z = 0.5f; pan[0].w = 1.0f; pan[0].color = 0xFF141312; pan[0].specular = 0; pan[0].u = 0; pan[0].v = 0;
    pan[1].x = 440.0f + bobX; pan[1].y = 295.0f + bobY; pan[1].z = 0.5f; pan[1].w = 1.0f; pan[1].color = 0xFF141312; pan[1].specular = 0; pan[1].u = 0; pan[1].v = 0;
    pan[2].x = 450.0f + bobX; pan[2].y = 372.0f + bobY; pan[2].z = 0.5f; pan[2].w = 1.0f; pan[2].color = 0xFF1E1D1B; pan[2].specular = 0; pan[2].u = 0; pan[2].v = 0;
    pan[3].x = 214.0f + bobX; pan[3].y = 372.0f + bobY; pan[3].z = 0.5f; pan[3].w = 1.0f; pan[3].color = 0xFF1E1D1B; pan[3].specular = 0; pan[3].u = 0; pan[3].v = 0;
    THRASH_drawquad(&pan[0], &pan[1], &pan[2], &pan[3]);

    // 2. Render 5 authentic dashboard instrument dials aligned with vid_100s.png
    struct DialInfo {
        float cx, cy, r;
        float norm; // 0..1
        bool hasNeedle;
        bool isTach;
    };
    DialInfo dials[5] = {
        { 224.0f + bobX, 346.0f + bobY, 18.0f, 0.45f, true, false },
        { 268.0f + bobX, 338.0f + bobY, 24.0f, 0.55f, true, false },
        { 328.0f + bobX, 326.0f + bobY, 32.0f, std::max(0.0f, std::min(1.0f, rpm / 8000.0f)), true, true },
        { 390.0f + bobX, 336.0f + bobY, 26.0f, std::max(0.0f, std::min(1.0f, speedKmh / 300.0f)), true, false },
        { 440.0f + bobX, 348.0f + bobY, 19.0f, 0.50f, true, false }
    };

    for (int d = 0; d < 5; ++d) {
        float dcx = dials[d].cx;
        float dcy = dials[d].cy;
        float dr = dials[d].r;

        // Outer dark bezel
        DrawSolidCircle(dcx, dcy, dr + 2.5f, 0xFF141414, 24);
        DrawRing(dcx, dcy, dr + 1.5f, dr + 2.5f, 0xFF353535, 24);

        // Cream dial face (matching video_20.png / vid_100s.png)
        DrawSolidCircle(dcx, dcy, dr, 0xFFF2ECE0, 24);

        // Inner shadow rim
        DrawRing(dcx, dcy, dr - 1.5f, dr, 0xFFD8D0C2, 24);

        // Tick marks
        for (int tk = 0; tk < 12; ++tk) {
            float ta = (float)tk * 2.0f * (float)M_PI / 12.0f;
            float tLen = (tk % 3 == 0) ? (dr * 0.28f) : (dr * 0.16f);
            float x0 = dcx + cosf(ta) * (dr - tLen);
            float y0 = dcy + sinf(ta) * (dr - tLen);
            float x1 = dcx + cosf(ta) * (dr - 2.0f);
            float y1 = dcy + sinf(ta) * (dr - 2.0f);
            THRASHVERTEX lv[2];
            lv[0].x = x0; lv[0].y = y0; lv[0].z = 0.5f; lv[0].w = 1.0f; lv[0].color = 0xFF222222; lv[0].specular = 0; lv[0].u = 0; lv[0].v = 0;
            lv[1].x = x1; lv[1].y = y1; lv[1].z = 0.5f; lv[1].w = 1.0f; lv[1].color = 0xFF222222; lv[1].specular = 0; lv[1].u = 0; lv[1].v = 0;
            THRASH_drawline(&lv[0], &lv[1]);
        }

        // Redline arc on tachometer (from 6.8k to 8.0k RPM)
        if (dials[d].isTach) {
            for (int rtk = 0; rtk < 4; ++rtk) {
                float rNorm = 0.85f + (float)rtk * 0.05f;
                float ra = (135.0f - rNorm * 270.0f) * (float)M_PI / 180.0f;
                float x0 = dcx + cosf(ra) * (dr * 0.72f);
                float y0 = dcy - sinf(ra) * (dr * 0.72f);
                float x1 = dcx + cosf(ra) * (dr - 2.0f);
                float y1 = dcy - sinf(ra) * (dr - 2.0f);
                THRASHVERTEX rlv[2];
                rlv[0].x = x0; rlv[0].y = y0; rlv[0].z = 0.5f; rlv[0].w = 1.0f; rlv[0].color = 0xFFD81010; rlv[0].specular = 0; rlv[0].u = 0; rlv[0].v = 0;
                rlv[1].x = x1; rlv[1].y = y1; rlv[1].z = 0.5f; rlv[1].w = 1.0f; rlv[1].color = 0xFFD81010; rlv[1].specular = 0; rlv[1].u = 0; rlv[1].v = 0;
                THRASH_drawline(&rlv[0], &rlv[1]);
            }

            // Digital odometer box at bottom of tachometer
            THRASHVERTEX odo[4];
            odo[0].x = dcx - 11.0f; odo[0].y = dcy + 10.0f; odo[0].z = 0.5f; odo[0].w = 1.0f; odo[0].color = 0xFF141414; odo[0].specular = 0; odo[0].u = 0; odo[0].v = 0;
            odo[1].x = dcx + 11.0f; odo[1].y = dcy + 10.0f; odo[1].z = 0.5f; odo[1].w = 1.0f; odo[1].color = 0xFF141414; odo[1].specular = 0; odo[1].u = 0; odo[1].v = 0;
            odo[2].x = dcx + 11.0f; odo[2].y = dcy + 18.0f; odo[2].z = 0.5f; odo[2].w = 1.0f; odo[2].color = 0xFF141414; odo[2].specular = 0; odo[2].u = 0; odo[2].v = 0;
            odo[3].x = dcx - 11.0f; odo[3].y = dcy + 18.0f; odo[3].z = 0.5f; odo[3].w = 1.0f; odo[3].color = 0xFF141414; odo[3].specular = 0; odo[3].u = 0; odo[3].v = 0;
            THRASH_drawquad(&odo[0], &odo[1], &odo[2], &odo[3]);
        }

        // Dynamic needle
        if (dials[d].hasNeedle) {
            float deg = 135.0f - dials[d].norm * 270.0f;
            float rad = deg * (float)M_PI / 180.0f;
            float ca = cosf(rad);
            float sa = sinf(rad);
            float nLen = dr * 0.82f;
            float nTipX = dcx + ca * nLen;
            float nTipY = dcy - sa * nLen;
            float pX = -sa * 1.5f;
            float pY = -ca * 1.5f;

            THRASHVERTEX ntri[3];
            ntri[0].x = dcx - pX; ntri[0].y = dcy - pY; ntri[0].z = 0.5f; ntri[0].w = 1.0f;
            ntri[0].color = 0xFF181818; ntri[0].specular = 0; ntri[0].u = 0; ntri[0].v = 0;
            ntri[1].x = dcx + pX; ntri[1].y = dcy + pY; ntri[1].z = 0.5f; ntri[1].w = 1.0f;
            ntri[1].color = 0xFF181818; ntri[1].specular = 0; ntri[1].u = 0; ntri[1].v = 0;
            ntri[2].x = nTipX; ntri[2].y = nTipY; ntri[2].z = 0.5f; ntri[2].w = 1.0f;
            ntri[2].color = 0xFF222222; ntri[2].specular = 0; ntri[2].u = 0; ntri[2].v = 0;
            THRASH_drawtri(&ntri[0], &ntri[1], &ntri[2]);

            // Silver hub cap
            DrawSolidCircle(dcx, dcy, 3.5f, 0xFFB0B0B0, 12);
            DrawSolidCircle(dcx, dcy, 2.0f, 0xFF333333, 12);
        }
    }

    // 3. Render authentic 4-spoke Porsche steering wheel (matching vid_100s.png)
    struct Point2D { float x, y; };
    float wcx = 320.0f + headBobX * 25.0f;
    float wcy = 470.0f + headBobY * 25.0f;
    float wRot = -steerAngle * 1.60f;
    float cRot = cosf(wRot);
    float sRot = sinf(wRot);

    auto RotatePoint = [&](float px, float py) -> Point2D {
        float dx = px - wcx;
        float dy = py - wcy;
        return Point2D{ wcx + dx * cRot - dy * sRot,
                        wcy + dx * sRot + dy * cRot };
    };

    // 4 Spokes: Left, Right, Bottom-Left, Bottom-Right
    struct SpokeDef {
        float aCenter; // angle in degrees
        float wInner;  // width at hub
        float wOuter;  // width at rim
    };
    SpokeDef spokes[4] = {
        { 180.0f, 24.0f, 28.0f }, // Left spoke
        {   0.0f, 24.0f, 28.0f }, // Right spoke
        { 240.0f, 18.0f, 22.0f }, // Bottom-left spoke
        { 300.0f, 18.0f, 22.0f }  // Bottom-right spoke
    };

    for (int s = 0; s < 4; ++s) {
        float angRad = spokes[s].aCenter * (float)M_PI / 180.0f;
        float cosA = cosf(angRad), sinA = sinf(angRad);
        float perpX = -sinA, perpY = cosA;

        float r0 = 26.0f; // from hub edge
        float r1 = 106.0f; // to rim edge
        float hw0 = spokes[s].wInner * 0.5f;
        float hw1 = spokes[s].wOuter * 0.5f;

        Point2D p0 = RotatePoint(wcx + cosA * r0 - perpX * hw0, wcy + sinA * r0 - perpY * hw0);
        Point2D p1 = RotatePoint(wcx + cosA * r0 + perpX * hw0, wcy + sinA * r0 + perpY * hw0);
        Point2D p2 = RotatePoint(wcx + cosA * r1 + perpX * hw1, wcy + sinA * r1 + perpY * hw1);
        Point2D p3 = RotatePoint(wcx + cosA * r1 - perpX * hw1, wcy + sinA * r1 - perpY * hw1);

        THRASHVERTEX spv[4];
        spv[0].x = p0.x; spv[0].y = p0.y; spv[0].z = 0.5f; spv[0].w = 1.0f; spv[0].color = 0xFF9E7C57; spv[0].specular = 0; spv[0].u = 0; spv[0].v = 0;
        spv[1].x = p1.x; spv[1].y = p1.y; spv[1].z = 0.5f; spv[1].w = 1.0f; spv[1].color = 0xFFC29D76; spv[1].specular = 0; spv[1].u = 0; spv[1].v = 0;
        spv[2].x = p2.x; spv[2].y = p2.y; spv[2].z = 0.5f; spv[2].w = 1.0f; spv[2].color = 0xFFC29D76; spv[2].specular = 0; spv[2].u = 0; spv[2].v = 0;
        spv[3].x = p3.x; spv[3].y = p3.y; spv[3].z = 0.5f; spv[3].w = 1.0f; spv[3].color = 0xFF9E7C57; spv[3].specular = 0; spv[3].u = 0; spv[3].v = 0;
        THRASH_drawquad(&spv[0], &spv[1], &spv[2], &spv[3]);
    }

    // Outer rim (annulus with outer radius 124, inner radius 104, leather shading)
    float rIn = 104.0f;
    float rOut = 124.0f;
    const int rimSegs = 48;
    for (int i = 0; i < rimSegs; ++i) {
        float a0 = (float)i * 2.0f * (float)M_PI / (float)rimSegs;
        float a1 = (float)(i + 1) * 2.0f * (float)M_PI / (float)rimSegs;

        float c0 = cosf(a0), s0 = sinf(a0);
        float c1 = cosf(a1), s1 = sinf(a1);

        Point2D p0 = RotatePoint(wcx + c0 * rIn,  wcy + s0 * rIn);
        Point2D p1 = RotatePoint(wcx + c0 * rOut, wcy + s0 * rOut);
        Point2D p2 = RotatePoint(wcx + c1 * rOut, wcy + s1 * rOut);
        Point2D p3 = RotatePoint(wcx + c1 * rIn,  wcy + s1 * rIn);

        // Gradient lighting across rim
        float lightFactor = (s0 * 0.4f) + (c0 * 0.15f);
        uint32_t rCol = (lightFactor > 0.0f) ? 0xFFC9A279 : 0xFFA5805B;

        THRASHVERTEX rv[4];
        rv[0].x = p0.x; rv[0].y = p0.y; rv[0].z = 0.5f; rv[0].w = 1.0f; rv[0].color = 0xFF876341; rv[0].specular = 0; rv[0].u = 0; rv[0].v = 0;
        rv[1].x = p1.x; rv[1].y = p1.y; rv[1].z = 0.5f; rv[1].w = 1.0f; rv[1].color = rCol;       rv[1].specular = 0; rv[1].u = 0; rv[1].v = 0;
        rv[2].x = p2.x; rv[2].y = p2.y; rv[2].z = 0.5f; rv[2].w = 1.0f; rv[2].color = rCol;       rv[2].specular = 0; rv[2].u = 0; rv[2].v = 0;
        rv[3].x = p3.x; rv[3].y = p3.y; rv[3].z = 0.5f; rv[3].w = 1.0f; rv[3].color = 0xFF876341; rv[3].specular = 0; rv[3].u = 0; rv[3].v = 0;
        THRASH_drawquad(&rv[0], &rv[1], &rv[2], &rv[3]);
    }

    // Center hub: trapezoid with beveled border
    Point2D h0 = RotatePoint(wcx - 24.0f, wcy - 22.0f);
    Point2D h1 = RotatePoint(wcx + 24.0f, wcy - 22.0f);
    Point2D h2 = RotatePoint(wcx + 29.0f, wcy + 24.0f);
    Point2D h3 = RotatePoint(wcx - 29.0f, wcy + 24.0f);

    THRASHVERTEX hv[4];
    hv[0].x = h0.x; hv[0].y = h0.y; hv[0].z = 0.5f; hv[0].w = 1.0f; hv[0].color = 0xFFB08C65; hv[0].specular = 0; hv[0].u = 0; hv[0].v = 0;
    hv[1].x = h1.x; hv[1].y = h1.y; hv[1].z = 0.5f; hv[1].w = 1.0f; hv[1].color = 0xFFBF9B74; hv[1].specular = 0; hv[1].u = 0; hv[1].v = 0;
    hv[2].x = h2.x; hv[2].y = h2.y; hv[2].z = 0.5f; hv[2].w = 1.0f; hv[2].color = 0xFFA07B55; hv[2].specular = 0; hv[2].u = 0; hv[2].v = 0;
    hv[3].x = h3.x; hv[3].y = h3.y; hv[3].z = 0.5f; hv[3].w = 1.0f; hv[3].color = 0xFF906D48; hv[3].specular = 0; hv[3].u = 0; hv[3].v = 0;
    THRASH_drawquad(&hv[0], &hv[1], &hv[2], &hv[3]);

    // Embossed gold & black Porsche crest on center hub
    Point2D cr0 = RotatePoint(wcx - 8.0f, wcy - 10.0f);
    Point2D cr1 = RotatePoint(wcx + 8.0f, wcy - 10.0f);
    Point2D cr2 = RotatePoint(wcx + 7.0f, wcy + 4.0f);
    Point2D cr3 = RotatePoint(wcx - 7.0f, wcy + 4.0f);
    Point2D crTip = RotatePoint(wcx, wcy + 12.0f);

    THRASHVERTEX crv[4];
    crv[0].x = cr0.x; crv[0].y = cr0.y; crv[0].z = 0.5f; crv[0].w = 1.0f; crv[0].color = 0xFFB89030; crv[0].specular = 0; crv[0].u = 0; crv[0].v = 0;
    crv[1].x = cr1.x; crv[1].y = cr1.y; crv[1].z = 0.5f; crv[1].w = 1.0f; crv[1].color = 0xFFD8B045; crv[1].specular = 0; crv[1].u = 0; crv[1].v = 0;
    crv[2].x = cr2.x; crv[2].y = cr2.y; crv[2].z = 0.5f; crv[2].w = 1.0f; crv[2].color = 0xFF8A6818; crv[2].specular = 0; crv[2].u = 0; crv[2].v = 0;
    crv[3].x = cr3.x; crv[3].y = cr3.y; crv[3].z = 0.5f; crv[3].w = 1.0f; crv[3].color = 0xFF8A6818; crv[3].specular = 0; crv[3].u = 0; crv[3].v = 0;
    THRASH_drawquad(&crv[0], &crv[1], &crv[2], &crv[3]);

    THRASHVERTEX crt[3];
    crt[0].x = cr3.x; crt[0].y = cr3.y; crt[0].z = 0.5f; crt[0].w = 1.0f; crt[0].color = 0xFF8A6818; crt[0].specular = 0; crt[0].u = 0; crt[0].v = 0;
    crt[1].x = cr2.x; crt[1].y = cr2.y; crt[1].z = 0.5f; crt[1].w = 1.0f; crt[1].color = 0xFF8A6818; crt[1].specular = 0; crt[1].u = 0; crt[1].v = 0;
    crt[2].x = crTip.x; crt[2].y = crTip.y; crt[2].z = 0.5f; crt[2].w = 1.0f; crt[2].color = 0xFF654A10; crt[2].specular = 0; crt[2].u = 0; crt[2].v = 0;
    THRASH_drawtri(&crt[0], &crt[1], &crt[2]);
}

void FEGarage3D_RenderCar3D(float x, float y, float z,
                            float yaw, float pitch, float roll,
                            float steerAngle, float wheelRot,
                            uint32_t bodyColor, int brakeLights,
                            const char *licensePlate, float shadowAlpha)
{
    (void)licensePlate;
    if (s_carMeshes.empty()) return;

    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(yaw * 180.0f / (float)M_PI, 0.0f, 1.0f, 0.0f);
    glRotatef(pitch * 180.0f / (float)M_PI, 1.0f, 0.0f, 0.0f);
    glRotatef(roll * 180.0f / (float)M_PI, 0.0f, 0.0f, 1.0f);

    // 1. Car Contact Shadow on Ground
    if (s_carShadowTex && shadowAlpha > 0.01f) {
        THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_DEFAULT);
        THRASH_settexture(s_carShadowTex);
        THRASH_setstate(THRASH_STATE_TEXTURECLAMP, 1);
        glDepthMask(GL_FALSE);

        float sx = 1.05f, sz = 2.15f;
        float sy = 0.015f;
        uint32_t a = (uint32_t)(std::min(1.0f, shadowAlpha) * 220.0f);
        uint32_t col = (a << 24) | 0xFFFFFF;

        THRASHVERTEX sv[4];
        sv[0].x = -sx; sv[0].y = sy; sv[0].z = -sz; sv[0].w = 1.0f; sv[0].color = col; sv[0].specular = 0; sv[0].u = 0.0f; sv[0].v = 0.0f;
        sv[1].x =  sx; sv[1].y = sy; sv[1].z = -sz; sv[1].w = 1.0f; sv[1].color = col; sv[1].specular = 0; sv[1].u = 1.0f; sv[1].v = 0.0f;
        sv[2].x =  sx; sv[2].y = sy; sv[2].z =  sz; sv[2].w = 1.0f; sv[2].color = col; sv[2].specular = 0; sv[2].u = 1.0f; sv[2].v = 1.0f;
        sv[3].x = -sx; sv[3].y = sy; sv[3].z =  sz; sv[3].w = 1.0f; sv[3].color = col; sv[3].specular = 0; sv[3].u = 0.0f; sv[3].v = 1.0f;
        THRASH_drawquad(&sv[0], &sv[1], &sv[2], &sv[3]);
        glDepthMask(GL_TRUE);
    }

    // 2. Opaque Car Meshes
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_NONE);
    THRASH_setstate(THRASH_STATE_TEXTURECLAMP, 1);
    glDepthMask(GL_TRUE);
    THRASHTEXTURE *boundCarTex = (THRASHTEXTURE*)-1;

    float cr = ((bodyColor >> 16) & 0xFF) / 255.0f;
    float cg = ((bodyColor >> 8) & 0xFF) / 255.0f;
    float cb = (bodyColor & 0xFF) / 255.0f;

    Vec3 lightDir = Normalize(Vec3(0.08f, 0.92f, -0.38f));
    float ambR = 0.42f, ambG = 0.42f, ambB = 0.45f;
    float dirR = 0.65f, dirG = 0.65f, dirB = 0.60f;

    float cosSteer = cosf(steerAngle);
    float sinSteer = sinf(steerAngle);
    float cosRot = cosf(wheelRot);
    float sinRot = sinf(wheelRot);

    for (const auto &mesh : s_carMeshes) {
        if (mesh.verts.empty() || mesh.tris.empty() || !IsActiveCarMesh(mesh.name)) continue;
        if (mesh.name == "TrunkIn" || mesh.name == "HoodIn" || mesh.name == "InteriorDoorInGlass" ||
            mesh.name == "Interior" || mesh.name == "DecalInterior" || mesh.name == "InteriorRoof" || mesh.name == "InteriorRoof1") continue;

        bool isFrontWheel = (mesh.name == "WheelFront" || mesh.name == "WheelFront1");
        bool isRearWheel = (mesh.name == "WheelRear" || mesh.name == "WheelRear1");

        for (const auto &tri : mesh.tris) {
            int mat = tri.mat;
            bool isPaint = (mat == 4 || mat == 15 || mesh.name == "SunRoof");
            bool isGlass = (!isPaint && (mesh.name == "DoorWindow" || mat == 31 || mat == 37 || mat == 38 || mat == 39));
            if (isGlass) continue;

            if (tri.v[0] >= (int)mesh.verts.size() ||
                tri.v[1] >= (int)mesh.verts.size() ||
                tri.v[2] >= (int)mesh.verts.size()) continue;

            THRASHTEXTURE *targetTex = nullptr;
            if (isPaint) {
                targetTex = nullptr;
            } else if (mat == 32 || mat == 33 || mat == 34 || mat == 29) {
                targetTex = s_carExtIntTex;
            } else if (mat == 21 || mat == 22 || mat == 23 || mat == 24 || mat == 25 || mat == 27 || mat == 30) {
                targetTex = s_carInteriorTex;
            } else {
                targetTex = s_carExteriorTex;
            }

            if (targetTex != boundCarTex) {
                THRASH_settexture(targetTex);
                boundCarTex = targetTex;
            }

            THRASHVERTEX tv[3];
            for (int k = 0; k < 3; ++k) {
                int vIdx = tri.v[k];
                Vec3 p = mesh.verts[vIdx];
                Vec3 vn = (vIdx < (int)mesh.normals.size()) ? mesh.normals[vIdx] : tri.normal;

                if (isFrontWheel) {
                    float rx = p.x;
                    float ry = p.y;
                    float rz = p.z;
                    float y1 = ry * cosRot - rz * sinRot;
                    float z1 = ry * sinRot + rz * cosRot;
                    float x2 = rx * cosSteer + z1 * sinSteer;
                    float z2 = -rx * sinSteer + z1 * cosSteer;
                    p.x = x2 + mesh.centerOffset.x;
                    p.y = y1 + mesh.centerOffset.y;
                    p.z = z2 + mesh.centerOffset.z;
                } else if (isRearWheel) {
                    float rx = p.x;
                    float ry = p.y;
                    float rz = p.z;
                    float y1 = ry * cosRot - rz * sinRot;
                    float z1 = ry * sinRot + rz * cosRot;
                    p.x = rx + mesh.centerOffset.x;
                    p.y = y1 + mesh.centerOffset.y;
                    p.z = z1 + mesh.centerOffset.z;
                } else if (mesh.hasRT) {
                    if (mesh.isIdentRT) {
                        p.x += mesh.centerOffset.x;
                        p.y += mesh.centerOffset.y;
                        p.z += mesh.centerOffset.z;
                    } else {
                        float px = p.x * mesh.rtMat[0] + p.y * mesh.rtMat[4] + p.z * mesh.rtMat[8]  + mesh.centerOffset.x;
                        float py = p.x * mesh.rtMat[1] + p.y * mesh.rtMat[5] + p.z * mesh.rtMat[9]  + mesh.centerOffset.y;
                        float pz = p.x * mesh.rtMat[2] + p.y * mesh.rtMat[6] + p.z * mesh.rtMat[10] + mesh.centerOffset.z;
                        p = Vec3(px, py, pz);
                    }
                }

                tv[k].x = p.x;
                tv[k].y = p.y;
                tv[k].z = p.z;
                tv[k].w = 1.0f;
                if (tri.uv[k] < (int)mesh.uvs.size()) {
                    tv[k].u = mesh.uvs[tri.uv[k]].u;
                    tv[k].v = mesh.uvs[tri.uv[k]].v;
                } else {
                    tv[k].u = 0.0f;
                    tv[k].v = 0.0f;
                }
                tv[k].specular = 0;

                float diff = Dot(vn, lightDir);
                if (diff < 0.0f) diff = 0.0f;
                float litR = ambR + dirR * (diff * 1.5f);
                float litG = ambG + dirG * (diff * 1.5f);
                float litB = ambB + dirB * (diff * 1.5f);

                bool isBrakeLight = (brakeLights && (mesh.name == "LightRear" || (mat == 29 && p.z > 1.4f && p.y > 0.4f)));
                bool isHeadLight  = (s_headlightsMode && (mesh.name == "Light1" || (mat == 9 && p.z < -1.5f)));

                if (isBrakeLight) {
                    tv[k].color = 0xFFFF1212; // Vivid illuminated red taillight
                } else if (isHeadLight) {
                    tv[k].color = 0xFFFFF8D8; // Illuminated xenon/halogen headlight beam
                } else if (isPaint) {
                    float spec = Dot(vn, Normalize(Vec3(lightDir.x, lightDir.y + 1.0f, lightDir.z)));
                    if (spec > 0.0f) spec = powf(spec, 22.0f) * 0.42f; else spec = 0.0f;
                    uint32_t lr = (uint32_t)((litR * cr + spec) * 255.0f); if (lr > 255) lr = 255;
                    uint32_t lg = (uint32_t)((litG * cg + spec) * 255.0f); if (lg > 255) lg = 255;
                    uint32_t lb = (uint32_t)((litB * cb + spec) * 255.0f); if (lb > 255) lb = 255;
                    tv[k].color = 0xFF000000 | (lr << 16) | (lg << 8) | lb;
                } else {
                    uint32_t lr = (uint32_t)(litR * 255.0f); if (lr > 255) lr = 255;
                    uint32_t lg = (uint32_t)(litG * 255.0f); if (lg > 255) lg = 255;
                    uint32_t lb = (uint32_t)(litB * 255.0f); if (lb > 255) lb = 255;
                    tv[k].color = 0xFF000000 | (lr << 16) | (lg << 8) | lb;
                }
            }
            THRASH_drawtri(&tv[0], &tv[1], &tv[2]);
        }
    }

    // 3. Glass Pass
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_DEFAULT);
    glDepthMask(GL_FALSE);
    THRASH_settexture(NULL);

    for (const auto &mesh : s_carMeshes) {
        if (mesh.verts.empty() || mesh.tris.empty() || !IsActiveCarMesh(mesh.name)) continue;
        if (mesh.name == "TrunkIn" || mesh.name == "HoodIn" || mesh.name == "InteriorDoorInGlass") continue;
        for (const auto &tri : mesh.tris) {
            int mat = tri.mat;
            bool isPaint = (mat == 4 || mat == 15 || mesh.name == "SunRoof");
            bool isGlass = (!isPaint && (mesh.name == "DoorWindow" || mat == 31 || mat == 37 || mat == 38 || mat == 39));
            if (!isGlass) continue;

            if (tri.v[0] >= (int)mesh.verts.size() ||
                tri.v[1] >= (int)mesh.verts.size() ||
                tri.v[2] >= (int)mesh.verts.size()) continue;

            THRASHVERTEX tv[3];
            for (int k = 0; k < 3; ++k) {
                int vIdx = tri.v[k];
                Vec3 p = mesh.verts[vIdx];
                if (mesh.hasRT) {
                    if (mesh.isIdentRT) {
                        p.x += mesh.centerOffset.x;
                        p.y += mesh.centerOffset.y;
                        p.z += mesh.centerOffset.z;
                    } else {
                        float px = p.x * mesh.rtMat[0] + p.y * mesh.rtMat[4] + p.z * mesh.rtMat[8]  + mesh.centerOffset.x;
                        float py = p.x * mesh.rtMat[1] + p.y * mesh.rtMat[5] + p.z * mesh.rtMat[9]  + mesh.centerOffset.y;
                        float pz = p.x * mesh.rtMat[2] + p.y * mesh.rtMat[6] + p.z * mesh.rtMat[10] + mesh.centerOffset.z;
                        p = Vec3(px, py, pz);
                    }
                }
                tv[k].x = p.x; tv[k].y = p.y; tv[k].z = p.z; tv[k].w = 1.0f;
                tv[k].u = 0.0f; tv[k].v = 0.0f; tv[k].specular = 0;
                tv[k].color = 0x8C182230;
            }
            THRASH_drawtri(&tv[0], &tv[1], &tv[2]);
        }
    }

    glDepthMask(GL_TRUE);
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_NONE);
    glPopMatrix();
}

} // extern "C"

