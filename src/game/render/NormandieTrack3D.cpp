// src/game/render/NormandieTrack3D.cpp
// Authentic 3D Normandie Track (Farmland) Renderer for NFS5
// Loads and renders real binary GameData/Track/farmland.crp, farmland.fsh, Sky/Farmland.fsh,
// and camera/trigger spline GameData/Track/farmland_cameras.scn.

#include "NormandieTrack3D.h"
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

#ifndef GL_LINEAR
#define GL_LINEAR 0x2601
#endif
#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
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

static inline float Dot(const Vec3 &a, const Vec3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline Vec3 Cross(const Vec3 &a, const Vec3 &b) {
    return Vec3(a.y * b.z - a.z * b.y,
                a.z * b.x - a.x * b.z,
                a.x * b.y - a.y * b.x);
}
static inline float Length(const Vec3 &v) { return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
static inline Vec3 Normalize(const Vec3 &v) {
    float len = Length(v);
    return (len > 1e-6f) ? Vec3(v.x / len, v.y / len, v.z / len) : Vec3(0, 1, 0);
}

struct Waypoint {
    Vec3 center;
    Vec3 tangent;
    Vec3 up;
    Vec3 right;
    float width;
    Vec3 leftEdge;
    Vec3 rightEdge;
    float dist;
};

struct TrackSlice {
    Vec3 center;
    Vec3 tangent;
    Vec3 up;
    Vec3 right;
    float width;
    Vec3 pL;
    Vec3 pR;
    Vec3 pVL;
    Vec3 pVR;
    Vec3 pTL;
    Vec3 pTR;
    float dist;
    float yaw;
    float pitch;
    float roll;
};

struct RoadsideProp {
    int type;
    Vec3 pos;
    float scale;
    uint32_t color;
};

struct CrpMaterial {
    int texIdx;
    bool isAlpha;
    bool valid;
};

struct WorldSubMesh {
    int texIdx;
    bool isAlpha;
    std::vector<THRASHVERTEX> verts; // GL_TRIANGLES vertex list (multiple of 3)
};

struct WorldMesh {
    Vec3 center;
    float radius;
    std::vector<WorldSubMesh> batches;
};

struct RoadCollTri {
    Vec3 p[3];
    float minX, maxX, minZ, maxZ;
};

static bool s_loaded = false;
static bool s_crpLoaded = false;
static std::vector<Waypoint> s_waypoints;
static std::vector<TrackSlice> s_slices;
static std::vector<RoadsideProp> s_props;
static float s_totalLength = 0.0f;

static std::vector<THRASHTEXTURE*> s_crpTextures;
static std::vector<std::string> s_crpTexNames;
static std::vector<bool> s_crpTexHasAlpha;
static std::vector<CrpMaterial> s_crpMaterials;
static std::vector<WorldMesh> s_worldMeshes;
static std::vector<RoadCollTri> s_roadCollTris;

static THRASHTEXTURE *s_skyDomeTex = nullptr;
static THRASHTEXTURE *s_skyHorzTex = nullptr;
static THRASHTEXTURE *s_skyCloudTex = nullptr;
static THRASHTEXTURE *s_skySunTex = nullptr;
static int   s_reverseTrack = 0;
static int   s_skyRenderMode = 2; // 0=off, 1=low, 2=high
static float s_viewDistScale = 1.0f;

static bool ReadAndDecompressAsset(const char *path, std::vector<uint8_t> &out) {
    out.clear();
    size_t rawSize = 0;
    bool directAlloc = false;
    uint8_t *raw = (uint8_t*)VFS_ReadFile(path, &rawSize);
    if (!raw || rawSize == 0) {
        if (raw) VFS_FreeFile(raw);
        FILE *f = fopen(path, "rb");
        if (!f) return false;
        fseek(f, 0, SEEK_END);
        long sz = ftell(f);
        fseek(f, 0, SEEK_SET);
        if (sz <= 0) { fclose(f); return false; }
        rawSize = (size_t)sz;
        raw = (uint8_t*)malloc(rawSize);
        if (!raw) { fclose(f); return false; }
        fread(raw, 1, rawSize, f);
        fclose(f);
        directAlloc = true;
    }

    if (QFS_IsCompressed(raw, rawSize)) {
        size_t dsz = QFS_GetDecompressedSize(raw, rawSize);
        if (dsz > 0 && dsz < 64u * 1024u * 1024u) {
            out.resize(dsz);
            if (!QFS_Decompress(raw, rawSize, out.data(), (int)dsz)) {
                out.clear();
            }
        }
    } else {
        out.assign(raw, raw + rawSize);
    }

    if (directAlloc) free(raw);
    else VFS_FreeFile(raw);
    return !out.empty();
}

static bool ImageHasTransparentPixels(const FSHImage *img) {
    if (!img || !img->rgba_pixels || img->width <= 0 || img->height <= 0) return false;
    size_t count = (size_t)img->width * (size_t)img->height;
    for (size_t i = 0; i < count; ++i) {
        uint8_t a = (uint8_t)(img->rgba_pixels[i] >> 24);
        if (a < 248) return true;
    }
    return false;
}

static void LoadWorldTexturesFSH() {
    std::vector<uint8_t> fshData;
    if (!ReadAndDecompressAsset("GameData/Track/farmland.fsh", fshData)) return;

    FSHContainer *fsh = FSH_OpenMemory(fshData.data(), fshData.size());
    if (!fsh) return;

    int count = FSH_GetImageCount(fsh);
    s_crpTextures.resize(count, nullptr);
    s_crpTexNames.resize(count);
    s_crpTexHasAlpha.resize(count, false);

    for (int i = 0; i < count; ++i) {
        FSHImage *img = FSH_GetImage(fsh, i);
        if (!img) continue;
        s_crpTexNames[i] = img->name;
        s_crpTexHasAlpha[i] = ImageHasTransparentPixels(img);
        THRASHTEXTURE *tex = FSH_CreateThrashTexture(img);
        if (tex) {
            img->thrash_tex = nullptr; // transfer ownership to NormandieTrack3D
            THRASH_settexture(tex);
            THRASH_setstate(THRASH_STATE_TEXTURECLAMP, 0); // GL_REPEAT for tiled world geometry
            s_crpTextures[i] = tex;
        }
    }
    THRASH_settexture(nullptr);
    FSH_Close(fsh);
}

static void LoadSkyTexturesFSH() {
    std::vector<uint8_t> skyData;
    if (!ReadAndDecompressAsset("GameData/Track/Sky/Farmland.fsh", skyData)) return;

    FSHContainer *fsh = FSH_OpenMemory(skyData.data(), skyData.size());
    if (!fsh) return;

    auto extractTex = [&](const char *name, bool wrapU, bool wrapV) -> THRASHTEXTURE* {
        FSHImage *img = FSH_FindImage(fsh, name);
        if (!img) return nullptr;
        THRASHTEXTURE *tex = FSH_CreateThrashTexture(img);
        if (tex) {
            img->thrash_tex = nullptr;
            THRASH_settexture(tex);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapU ? GL_REPEAT : GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapV ? GL_REPEAT : GL_CLAMP_TO_EDGE);
        }
        return tex;
    };

    s_skyDomeTex  = extractTex("st1a", true, false);
    s_skyCloudTex = extractTex("cc1a", true, true);
    s_skyHorzTex  = extractTex("horz", true, false);
    s_skySunTex   = extractTex("suna", false, false);
    THRASH_settexture(nullptr);
    FSH_Close(fsh);
}

static int FindWorldTextureIndex(const char *name4) {
    if (!name4 || !name4[0]) return -1;
    for (size_t i = 0; i < s_crpTexNames.size(); ++i) {
        if (strncasecmp(s_crpTexNames[i].c_str(), name4, 4) == 0) {
            return (int)i;
        }
    }
    return -1;
}

static void EmitTriangleBatch(const uint8_t *rpData, size_t rpSize, int pt,
                              const std::vector<Vec3> &verts,
                              const std::vector<Vec2> &uvs,
                              const std::vector<Vec3> &norms,
                              std::vector<THRASHVERTEX> &outVerts) {
    const uint8_t *uiPtr = nullptr;
    for (size_t k = 0; k + 10 <= rpSize; ++k) {
        if (rpData[k] == 'u' && rpData[k + 1] == 'I') {
            uiPtr = rpData + k;
            break;
        }
    }
    if (!uiPtr) return;

    uint32_t idxCount = 0;
    memcpy(&idxCount, uiPtr + 2, sizeof(uint32_t));
    if (idxCount < 3 || (size_t)(uiPtr + 6 + idxCount * 2 - rpData) > rpSize) return;

    const uint8_t *vIdx = uiPtr + 6;
    const uint8_t *uIdx = uiPtr + 6 + idxCount;
    const Vec3 sunDir = Normalize(Vec3(0.35f, 0.90f, -0.28f));

    auto pushTri = [&](uint32_t i0, uint32_t i1, uint32_t i2,
                       uint32_t u0, uint32_t u1, uint32_t u2) {
        if (i0 == i1 || i1 == i2 || i0 == i2) return;
        if (i0 >= verts.size() || i1 >= verts.size() || i2 >= verts.size()) return;

        Vec3 faceN = Normalize(Cross(verts[i1] - verts[i0], verts[i2] - verts[i0]));
        uint32_t vis[3] = { i0, i1, i2 };
        uint32_t uis[3] = { u0, u1, u2 };

        for (int k = 0; k < 3; ++k) {
            Vec3 vn = (vis[k] < norms.size()) ? norms[vis[k]] : faceN;
            float ndotl = Dot(vn, sunDir);
            if (ndotl < 0.0f) ndotl = -ndotl * 0.35f; // wrap light softly for 2-sided terrain/foliage
            float lum = std::min(1.0f, 0.72f + 0.28f * ndotl);

            uint32_t lr = (uint32_t)(lum * 255.0f);
            uint32_t lg = (uint32_t)(lum * 246.0f);
            uint32_t lb = (uint32_t)(lum * 234.0f);
            if (lr > 255) lr = 255;
            if (lg > 255) lg = 255;
            if (lb > 255) lb = 255;

            THRASHVERTEX tv;
            tv.x = verts[vis[k]].x;
            tv.y = verts[vis[k]].y;
            tv.z = verts[vis[k]].z;
            tv.w = 1.0f;
            tv.color = 0xFF000000 | (lr << 16) | (lg << 8) | lb;
            tv.specular = 0;
            if (uis[k] < uvs.size()) {
                tv.u = uvs[uis[k]].u;
                tv.v = uvs[uis[k]].v;
            } else {
                tv.u = 0.0f;
                tv.v = 0.0f;
            }
            outVerts.push_back(tv);
        }
    };

    if (pt == 3) {
        for (uint32_t t = 0; t + 2 < idxCount; t += 3) {
            pushTri(vIdx[t], vIdx[t + 1], vIdx[t + 2], uIdx[t], uIdx[t + 1], uIdx[t + 2]);
        }
    } else if (pt == 1) {
        for (uint32_t t = 0; t + 2 < idxCount; ++t) {
            if ((t & 1u) == 0u) {
                pushTri(vIdx[t], vIdx[t + 1], vIdx[t + 2], uIdx[t], uIdx[t + 1], uIdx[t + 2]);
            } else {
                pushTri(vIdx[t + 1], vIdx[t], vIdx[t + 2], uIdx[t + 1], uIdx[t], uIdx[t + 2]);
            }
        }
    }
}

static void LoadWorldCRP() {
    s_crpLoaded = false;
    s_worldMeshes.clear();
    s_roadCollTris.clear();
    s_crpMaterials.clear();

    LoadWorldTexturesFSH();
    LoadSkyTexturesFSH();

    std::vector<uint8_t> crp;
    if (!ReadAndDecompressAsset("GameData/Track/farmland.crp", crp) || crp.size() < 0x100) {
        return;
    }
    if (memcmp(crp.data(), "karT", 4) != 0) {
        return;
    }

    // 1. Find entry table end & map all tm materials (0..244)
    size_t tableEnd = 0x10;
    s_crpMaterials.assign(256, CrpMaterial{ -1, false, false });

    while (tableEnd + 16 <= crp.size() && tableEnd < 0x50000) {
        const uint8_t *e = crp.data() + tableEnd;
        uint32_t rel = 0;
        memcpy(&rel, e + 12, 4);
        if (memcmp(e, "\0\0\0\0", 4) == 0 && rel == 0) break;

        if (e[2] == 't' && e[3] == 'm') {
            uint32_t u1 = 0;
            memcpy(&u1, e + 4, 4);
            size_t sz = u1 >> 8;
            size_t absOff = tableEnd + rel;
            size_t mid = (size_t)(e[0] | ((size_t)e[1] << 8));
            if (mid < s_crpMaterials.size() && absOff + sz <= crp.size() && sz >= 0x2C) {
                const uint8_t *raw = crp.data() + absOff;
                bool fakeSort = (memcmp(raw + 0x10, "Fake", 4) == 0);
                int texIdx = -1;
                if (raw[0x26] == 'n' && raw[0x27] == 's') {
                    char texName[5] = { (char)raw[0x28], (char)raw[0x29], (char)raw[0x2A], (char)raw[0x2B], 0 };
                    texIdx = FindWorldTextureIndex(texName);
                }
                bool alpha = fakeSort || (texIdx >= 0 && texIdx < (int)s_crpTexHasAlpha.size() && s_crpTexHasAlpha[texIdx]);
                s_crpMaterials[mid] = CrpMaterial{ texIdx, alpha, true };
            }
        }
        tableEnd += 16;
    }

    // 2. Parse articles cleanly (esaB .. next esaB)
    struct RawSubMesh {
        int pt;
        int matId;
        const uint8_t *data;
        size_t sz;
    };
    struct RawArticle {
        uint32_t flags = 0;
        std::string name;
        bool hasRt = false;
        float rtMat[16] = {0};
        const uint8_t *tvData = nullptr;
        uint32_t tvCnt = 0;
        const uint8_t *vuData = nullptr;
        uint32_t vuCnt = 0;
        const uint8_t *mnData = nullptr;
        uint32_t mnCnt = 0;
        std::vector<RawSubMesh> rps;
    };

    std::vector<RawArticle> articles;
    RawArticle *cur = nullptr;
    for (size_t p = 0x10; p < tableEnd; p += 16) {
        const uint8_t *e = crp.data() + p;
        uint32_t u1 = 0, cnt = 0, rel = 0;
        memcpy(&u1, e + 4, 4);
        memcpy(&cnt, e + 8, 4);
        memcpy(&rel, e + 12, 4);
        size_t absOff = p + rel;
        size_t sz = u1 >> 8;

        if (memcmp(e, "esaB", 4) == 0 && absOff + 16 <= crp.size()) {
            articles.emplace_back();
            cur = &articles.back();
            memcpy(&cur->flags, crp.data() + absOff, 4);
        } else if (cur && absOff <= crp.size()) {
            if (memcmp(e, "emaN", 4) == 0 && absOff < crp.size()) {
                char buf[64] = {0};
                size_t copyLen = std::min((size_t)63, std::min(sz > 0 ? sz : 32, crp.size() - absOff));
                memcpy(buf, crp.data() + absOff, copyLen);
                cur->name = buf;
            } else if (e[0] == 0x00 && e[1] == 0x00 && e[2] == 'r' && e[3] == 't' && absOff + 64 <= crp.size()) {
                cur->hasRt = true;
                memcpy(cur->rtMat, crp.data() + absOff, 64);
            } else if (e[0] == 0x00 && e[1] == 0x00 && e[2] == 't' && e[3] == 'v' && absOff + cnt * 16 <= crp.size()) {
                cur->tvData = crp.data() + absOff;
                cur->tvCnt = cnt;
            } else if (e[0] == 0x00 && e[1] == 0x00 && e[2] == 'v' && e[3] == 'u' && absOff + cnt * 8 <= crp.size()) {
                cur->vuData = crp.data() + absOff;
                cur->vuCnt = cnt;
            } else if (e[0] == 0x00 && e[1] == 0x00 && e[2] == 'm' && e[3] == 'n' && absOff + cnt * 16 <= crp.size()) {
                cur->mnData = crp.data() + absOff;
                cur->mnCnt = cnt;
            } else if (e[1] == 0x00 && e[2] == 'r' && e[3] == 'p' && absOff + sz <= crp.size() && sz >= 16) {
                uint16_t pt = 0, matId = 0;
                memcpy(&pt, crp.data() + absOff, 2);
                memcpy(&matId, crp.data() + absOff + 4, 2);
                if (pt == 3 || pt == 1) {
                    cur->rps.push_back(RawSubMesh{ (int)pt, (int)matId, crp.data() + absOff, sz });
                }
            }
        }
    }

    // 3. Build world-space batched meshes for all placed objects (skipping 0x8000 unplaced prefabs)
    std::vector<Vec3> verts;
    std::vector<Vec2> uvs;
    std::vector<Vec3> norms;

    for (const auto &a : articles) {
        if ((a.flags & 0x8000u) != 0) continue; // unplaced ModelLibrary template at (0,0,0)
        if (!a.tvData || a.tvCnt == 0 || a.rps.empty()) continue;

        verts.resize(a.tvCnt);
        for (uint32_t i = 0; i < a.tvCnt; ++i) {
            float vf[4];
            memcpy(vf, a.tvData + i * 16, 16);
            if (a.hasRt) {
                verts[i] = Vec3(
                    vf[0] * a.rtMat[0] + vf[1] * a.rtMat[4] + vf[2] * a.rtMat[8]  + a.rtMat[12],
                    vf[0] * a.rtMat[1] + vf[1] * a.rtMat[5] + vf[2] * a.rtMat[9]  + a.rtMat[13],
                    vf[0] * a.rtMat[2] + vf[1] * a.rtMat[6] + vf[2] * a.rtMat[10] + a.rtMat[14]
                );
            } else {
                verts[i] = Vec3(vf[0], vf[1], vf[2]);
            }
        }

        uvs.resize(a.vuCnt);
        for (uint32_t i = 0; i < a.vuCnt; ++i) {
            float uf[2];
            memcpy(uf, a.vuData + i * 8, 8);
            uvs[i] = Vec2(uf[0], uf[1]);
        }

        norms.resize(a.mnCnt);
        for (uint32_t i = 0; i < a.mnCnt; ++i) {
            float nf[4];
            memcpy(nf, a.mnData + i * 16, 16);
            if (a.hasRt) {
                norms[i] = Normalize(Vec3(
                    nf[0] * a.rtMat[0] + nf[1] * a.rtMat[4] + nf[2] * a.rtMat[8],
                    nf[0] * a.rtMat[1] + nf[1] * a.rtMat[5] + nf[2] * a.rtMat[9],
                    nf[0] * a.rtMat[2] + nf[1] * a.rtMat[6] + nf[2] * a.rtMat[10]
                ));
            } else {
                norms[i] = Normalize(Vec3(nf[0], nf[1], nf[2]));
            }
        }

        // Compute world bounding sphere for fast distance culling
        Vec3 bMin(1e9f, 1e9f, 1e9f), bMax(-1e9f, -1e9f, -1e9f);
        for (const auto &v : verts) {
            bMin.x = std::min(bMin.x, v.x); bMax.x = std::max(bMax.x, v.x);
            bMin.y = std::min(bMin.y, v.y); bMax.y = std::max(bMax.y, v.y);
            bMin.z = std::min(bMin.z, v.z); bMax.z = std::max(bMax.z, v.z);
        }
        // Skip anything orphaned near origin (unplaced template)
        Vec3 center = (bMin + bMax) * 0.5f;
        if (fabsf(center.x) < 10.0f && fabsf(center.z) < 10.0f) continue;

        WorldMesh wmesh;
        wmesh.center = center;
        wmesh.radius = Length(bMax - bMin) * 0.5f;

        bool isPrimaryRoad = (a.name.rfind("RD", 0) == 0);

        for (const auto &rp : a.rps) {
            if (rp.matId == 0) continue; // untextured collision/placeholder
            CrpMaterial mat = (rp.matId >= 0 && rp.matId < (int)s_crpMaterials.size())
                              ? s_crpMaterials[rp.matId]
                              : CrpMaterial{ -1, false, false };
            if (!mat.valid || mat.texIdx < 0) continue;

            WorldSubMesh batch;
            batch.texIdx = mat.texIdx;
            batch.isAlpha = mat.isAlpha;
            EmitTriangleBatch(rp.data, rp.sz, rp.pt, verts, uvs, norms, batch.verts);
            if (batch.verts.size() < 3) continue;

            if (isPrimaryRoad && !batch.isAlpha) {
                for (size_t k = 0; k + 2 < batch.verts.size(); k += 3) {
                    RoadCollTri rt;
                    rt.p[0] = Vec3(batch.verts[k].x, batch.verts[k].y, batch.verts[k].z);
                    rt.p[1] = Vec3(batch.verts[k + 1].x, batch.verts[k + 1].y, batch.verts[k + 1].z);
                    rt.p[2] = Vec3(batch.verts[k + 2].x, batch.verts[k + 2].y, batch.verts[k + 2].z);
                    rt.minX = std::min({ rt.p[0].x, rt.p[1].x, rt.p[2].x });
                    rt.maxX = std::max({ rt.p[0].x, rt.p[1].x, rt.p[2].x });
                    rt.minZ = std::min({ rt.p[0].z, rt.p[1].z, rt.p[2].z });
                    rt.maxZ = std::max({ rt.p[0].z, rt.p[1].z, rt.p[2].z });
                    s_roadCollTris.push_back(rt);
                }
            }

            wmesh.batches.push_back(std::move(batch));
        }

        if (!wmesh.batches.empty()) {
            s_worldMeshes.push_back(std::move(wmesh));
        }
    }

    s_crpLoaded = !s_worldMeshes.empty();
}

static bool SampleCRPRoadHeight(float x, float z, float refY, float &outY) {
    if (s_roadCollTris.empty()) return false;
    bool found = false;
    float bestScore = 1e9f;
    float bestY = refY;

    for (const auto &tri : s_roadCollTris) {
        if (x < tri.minX - 0.5f || x > tri.maxX + 0.5f || z < tri.minZ - 0.5f || z > tri.maxZ + 0.5f) {
            continue;
        }
        float x0 = tri.p[0].x, z0 = tri.p[0].z;
        float x1 = tri.p[1].x, z1 = tri.p[1].z;
        float x2 = tri.p[2].x, z2 = tri.p[2].z;
        float denom = (z1 - z2) * (x0 - x2) + (x2 - x1) * (z0 - z2);
        if (fabsf(denom) < 1e-5f) continue;

        float a = ((z1 - z2) * (x - x2) + (x2 - x1) * (z - z2)) / denom;
        float b = ((z2 - z0) * (x - x2) + (x0 - x2) * (z - z2)) / denom;
        float c = 1.0f - a - b;
        if (a >= -0.05f && b >= -0.05f && c >= -0.05f) {
            float y = a * tri.p[0].y + b * tri.p[1].y + c * tri.p[2].y;
            float dy = fabsf(y - refY);
            if (dy < 8.0f && dy < bestScore) {
                bestScore = dy;
                bestY = y;
                found = true;
            }
        }
    }
    if (found) outY = bestY;
    return found;
}

static Vec3 CatmullRom(const Vec3 &p0, const Vec3 &p1, const Vec3 &p2, const Vec3 &p3, float t) {
    float t2 = t * t;
    float t3 = t2 * t;
    return (p1 * 2.0f +
            (p2 - p0) * t +
            (p0 * 2.0f - p1 * 5.0f + p2 * 4.0f - p3) * t2 +
            ((p1 - p2) * 3.0f + p3 - p0) * t3) * 0.5f;
}

static void LoadWaypointsFromSCN() {
    s_waypoints.clear();

    size_t rawSize = 0;
    uint8_t *raw = (uint8_t*)VFS_ReadFile("GameData/Track/farmland_cameras.scn", &rawSize);
    std::string text;
    if (raw && rawSize > 0) {
        text.assign((const char*)raw, rawSize);
        VFS_FreeFile(raw);
    } else {
        FILE *f = fopen("GameData/Track/farmland_cameras.scn", "rb");
        if (f) {
            fseek(f, 0, SEEK_END);
            size_t sz = (size_t)ftell(f);
            fseek(f, 0, SEEK_SET);
            text.resize(sz);
            fread(&text[0], 1, sz, f);
            fclose(f);
        }
    }

    if (text.empty()) {
        static const float s_defWaypoints[][7] = {
            { -328.78f, 82.00f, 155.62f,  0.02f, -0.10f,  0.99f, 20.0f },
            { -329.07f, 85.62f, 129.65f,  0.00f, -0.14f,  0.99f, 20.4f },
            { -356.64f, 78.74f, 249.94f, -0.76f, -0.00f,  0.64f, 24.5f },
            { -407.41f, 78.61f, 269.94f, -0.99f,  0.03f, -0.04f, 24.5f },
            { -479.51f, 79.86f, 229.29f, -0.82f, -0.08f, -0.56f, 25.3f },
            { -525.06f, 78.30f, 212.26f, -0.93f, -0.02f, -0.36f, 24.0f },
            { -594.95f, 79.97f, 223.51f, -0.72f,  0.05f,  0.69f, 24.0f },
            { -647.53f, 75.72f, 322.83f, -0.42f, -0.05f,  0.90f, 24.0f },
            { -660.08f, 73.66f, 352.38f, -0.28f, -0.08f,  0.96f, 24.0f },
            { -792.31f, 50.47f, 457.57f, -0.78f, -0.15f,  0.60f, 24.0f },
            { -870.95f, 45.69f, 401.65f, -0.92f, -0.08f, -0.38f, 24.0f },
            { -994.24f, 24.98f, 326.28f, -0.91f, -0.15f, -0.38f, 24.0f },
            { -1148.9f,  3.35f, 211.15f, -0.82f, -0.16f, -0.54f, 24.0f },
            { -1273.0f,  0.35f, 154.69f, -0.75f, -0.02f, -0.66f, 24.0f }
        };
        for (size_t i = 0; i < sizeof(s_defWaypoints) / sizeof(s_defWaypoints[0]); ++i) {
            Waypoint wp;
            wp.center = Vec3(s_defWaypoints[i][0], s_defWaypoints[i][1], s_defWaypoints[i][2]);
            wp.tangent = Normalize(Vec3(s_defWaypoints[i][3], s_defWaypoints[i][4], s_defWaypoints[i][5]));
            wp.up = Vec3(0, 1, 0);
            wp.right = Normalize(Cross(wp.up, wp.tangent));
            wp.up = Normalize(Cross(wp.tangent, wp.right));
            wp.width = s_defWaypoints[i][6];
            wp.leftEdge = wp.center - wp.right * (wp.width * 0.5f);
            wp.rightEdge = wp.center + wp.right * (wp.width * 0.5f);
            wp.dist = 0.0f;
            s_waypoints.push_back(wp);
        }
    } else {
        size_t pos = 0;
        int triggerCount = 0;
        while ((pos = text.find("TRIGGER_ELEMENT", pos)) != std::string::npos && triggerCount < 70) {
            pos += 15;
            size_t endBlock = text.find("TRIGGER_ELEMENT", pos);
            if (endBlock == std::string::npos) endBlock = text.length();

            std::string block = text.substr(pos, endBlock - pos);
            std::vector<std::string> lines;
            size_t lp = 0;
            while (lp < block.length()) {
                size_t nl = block.find('\n', lp);
                if (nl == std::string::npos) nl = block.length();
                std::string line = block.substr(lp, nl - lp);
                while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) line.pop_back();
                size_t st = 0;
                while (st < line.size() && (line[st] == ' ' || line[st] == '\t')) st++;
                if (st < line.size()) lines.push_back(line.substr(st));
                lp = nl + 1;
            }

            if (lines.size() >= 4) {
                float cx = 0, cy = 0, cz = 0;
                if (sscanf(lines[1].c_str(), "%f %f %f", &cx, &cy, &cz) == 3) {
                    float tx = 0, ty = 0, tz = 1, ux = 0, uy = 1, uz = 0, rx = 1, ry = 0, rz = 0;
                    sscanf(lines[2].c_str(), "%f %f %f %f %f %f %f %f %f",
                           &tx, &ty, &tz, &ux, &uy, &uz, &rx, &ry, &rz);

                    int p1 = 0, p2 = 0;
                    float f1 = 1.0f, width = 20.0f;
                    sscanf(lines[3].c_str(), "%d %d %f %f", &p1, &p2, &f1, &width);
                    if (width < 10.0f || width > 40.0f) width = 20.0f;

                    float lx = cx - width * 0.5f, ly = cy, lz = cz;
                    float rx_edge = cx + width * 0.5f, ry_edge = cy, rz_edge = cz;
                    if (lines.size() >= 5) {
                        sscanf(lines[4].c_str(), "%f %f %f %f %f %f",
                               &lx, &ly, &lz, &rx_edge, &ry_edge, &rz_edge);
                    }

                    Waypoint wp;
                    wp.center = Vec3(cx, cy, cz);
                    wp.tangent = Normalize(Vec3(tx, ty, tz));
                    wp.up = Normalize(Vec3(ux, uy, uz));
                    wp.right = Normalize(Cross(wp.up, wp.tangent));
                    wp.width = width;
                    wp.leftEdge = Vec3(lx, ly, lz);
                    wp.rightEdge = Vec3(rx_edge, ry_edge, rz_edge);
                    wp.dist = 0.0f;
                    s_waypoints.push_back(wp);
                    triggerCount++;
                }
            }
        }
    }

    if (s_waypoints.empty()) return;

    s_waypoints[0].dist = 0.0f;
    for (size_t i = 1; i < s_waypoints.size(); ++i) {
        float d = Length(s_waypoints[i].center - s_waypoints[i - 1].center);
        s_waypoints[i].dist = s_waypoints[i - 1].dist + d;
    }
    s_totalLength = s_waypoints.back().dist;
}

static void BuildTrackRibbon() {
    s_slices.clear();
    s_props.clear();

    if (s_waypoints.size() < 2) return;

    const float stepDist = 2.0f;
    int numSlices = (int)(s_totalLength / stepDist) + 1;

    size_t curWp = 0;
    for (int s = 0; s < numSlices; ++s) {
        float targetDist = s * stepDist;
        while (curWp + 1 < s_waypoints.size() && s_waypoints[curWp + 1].dist < targetDist) {
            curWp++;
        }
        if (curWp + 1 >= s_waypoints.size()) curWp = s_waypoints.size() - 2;

        float d0 = s_waypoints[curWp].dist;
        float d1 = s_waypoints[curWp + 1].dist;
        float t = (d1 > d0) ? (targetDist - d0) / (d1 - d0) : 0.0f;
        t = std::max(0.0f, std::min(1.0f, t));

        size_t i0 = (curWp > 0) ? curWp - 1 : 0;
        size_t i1 = curWp;
        size_t i2 = curWp + 1;
        size_t i3 = (curWp + 2 < s_waypoints.size()) ? curWp + 2 : i2;

        Vec3 center = CatmullRom(s_waypoints[i0].center, s_waypoints[i1].center,
                                 s_waypoints[i2].center, s_waypoints[i3].center, t);

        float crpY = center.y;
        if (SampleCRPRoadHeight(center.x, center.z, center.y, crpY)) {
            center.y = crpY;
        }

        float nextT = std::min(1.0f, t + 0.05f);
        Vec3 nextCenter = CatmullRom(s_waypoints[i0].center, s_waypoints[i1].center,
                                     s_waypoints[i2].center, s_waypoints[i3].center, nextT);
        Vec3 tangent = Normalize(nextCenter - center);
        Vec3 up = Normalize(s_waypoints[i1].up * (1.0f - t) + s_waypoints[i2].up * t);
        Vec3 right = Normalize(Cross(up, tangent));
        up = Normalize(Cross(tangent, right));

        float width = s_waypoints[i1].width * (1.0f - t) + s_waypoints[i2].width * t;
        if (width < 14.0f) width = 16.0f;

        TrackSlice sl;
        sl.center = center;
        sl.tangent = tangent;
        sl.up = up;
        sl.right = right;
        sl.width = width;
        sl.dist = targetDist;

        sl.pL = center - right * (width * 0.5f);
        sl.pR = center + right * (width * 0.5f);
        sl.pVL = center - right * (width * 0.5f + 7.0f) - up * 0.15f;
        sl.pVR = center + right * (width * 0.5f + 7.0f) - up * 0.15f;

        float hillL = sinf(targetDist * 0.015f) * 2.5f + cosf(targetDist * 0.03f) * 1.5f;
        float hillR = cosf(targetDist * 0.018f) * 2.8f + sinf(targetDist * 0.025f) * 1.8f;
        sl.pTL = center - right * (width * 0.5f + 32.0f) + up * (1.5f + hillL);
        sl.pTR = center + right * (width * 0.5f + 32.0f) + up * (1.5f + hillR);

        sl.yaw = atan2f(tangent.x, tangent.z);
        sl.pitch = atan2f(tangent.y, sqrtf(tangent.x * tangent.x + tangent.z * tangent.z));
        sl.roll = atan2f(right.y, sqrtf(right.x * right.x + right.z * right.z));

        s_slices.push_back(sl);

        if (!s_crpLoaded) {
            if (s % 10 == 0) {
                uint32_t foliageColors[] = { 0xFFDD8815, 0xFFC85510, 0xFFA53008, 0xFFE2A422, 0xFF655020 };
                s_props.push_back(RoadsideProp{ 0, center - right * (width * 0.5f + 10.0f + (float)((s * 7) % 7)) + up * 0.2f, 0.85f + ((s * 3) % 5) * 0.10f, foliageColors[(s / 10) % 5] });
                s_props.push_back(RoadsideProp{ 0, center + right * (width * 0.5f + 9.5f + (float)((s * 11) % 6)) + up * 0.2f, 0.90f + ((s * 5) % 4) * 0.12f, foliageColors[((s / 10) + 2) % 5] });
            }
            if (targetDist >= 675.0f && targetDist <= 685.0f && (s % 5 == 0)) {
                s_props.push_back(RoadsideProp{ 1, center + right * (width * 0.5f + 4.5f), 1.0f, 0xFFC5C0B5 });
            }
        }
    }

    // Re-smooth pitch & tangent after snapping slice Y to real CRP asphalt triangles
    if (s_crpLoaded && s_slices.size() >= 3) {
        std::vector<float> smoothY(s_slices.size());
        for (size_t i = 0; i < s_slices.size(); ++i) {
            size_t im = (i > 0) ? i - 1 : i;
            size_t ip = (i + 1 < s_slices.size()) ? i + 1 : i;
            smoothY[i] = (s_slices[im].center.y + s_slices[i].center.y * 2.0f + s_slices[ip].center.y) * 0.25f;
        }
        for (size_t i = 0; i < s_slices.size(); ++i) {
            s_slices[i].center.y = smoothY[i];
        }
        for (size_t i = 0; i + 1 < s_slices.size(); ++i) {
            Vec3 tan = Normalize(s_slices[i + 1].center - s_slices[i].center);
            s_slices[i].tangent = tan;
            s_slices[i].right = Normalize(Cross(Vec3(0, 1, 0), tan));
            s_slices[i].up = Normalize(Cross(tan, s_slices[i].right));
            s_slices[i].yaw = atan2f(tan.x, tan.z);
            s_slices[i].pitch = atan2f(tan.y, sqrtf(tan.x * tan.x + tan.z * tan.z));
        }
    }

    s_loaded = true;
    printf("NormandieTrack3D: slices=%zu, crpMeshes=%zu, crpTex=%zu, roadTris=%zu, len=%.1fm\n",
           s_slices.size(), s_worldMeshes.size(), s_crpTextures.size(), s_roadCollTris.size(), s_totalLength);
}

static void RenderProceduralFallback(float camX, float camZ, float playerDist) {
    float stepDist = 2.0f;
    int curSlice = (int)(playerDist / stepDist);
    int minSlice = std::max(0, curSlice - 30);
    int maxSlice = std::min((int)s_slices.size() - 1, curSlice + 180);
    Vec3 sunDir = Normalize(Vec3(0.35f, 0.90f, -0.28f));

    for (int i = minSlice; i < maxSlice; ++i) {
        const auto &s0 = s_slices[i];
        const auto &s1 = s_slices[i + 1];
        float diff = std::max(0.25f, Dot(s0.up, sunDir));
        uint32_t colT = 0xFF000000 | ((uint32_t)(0x3A * diff) << 16) | ((uint32_t)(0x48 * diff) << 8) | (uint32_t)(0x22 * diff);

        THRASHVERTEX q[4] = {};
        auto drawStrip = [&](const Vec3 &a0, const Vec3 &b0, const Vec3 &b1, const Vec3 &a1, uint32_t c) {
            q[0] = { a0.x, a0.y, a0.z, 1.0f, c, 0, 0, 0 };
            q[1] = { b0.x, b0.y, b0.z, 1.0f, c, 0, 1, 0 };
            q[2] = { b1.x, b1.y, b1.z, 1.0f, c, 0, 1, 1 };
            q[3] = { a1.x, a1.y, a1.z, 1.0f, c, 0, 0, 1 };
            THRASH_drawquad(&q[0], &q[1], &q[2], &q[3]);
        };
        drawStrip(s0.pTL, s0.pVL, s1.pVL, s1.pTL, colT);
        drawStrip(s0.pVR, s0.pTR, s1.pTR, s1.pVR, colT);
        drawStrip(s0.pVL, s0.pL,  s1.pL,  s1.pVL, (i % 2 == 0) ? 0xFF4D4026 : 0xFF443820);
        drawStrip(s0.pR,  s0.pVR, s1.pVR, s1.pR,  (i % 2 == 0) ? 0xFF4C3F24 : 0xFF42371E);
        drawStrip(s0.pL,  s0.pR,  s1.pR,  s1.pL,  (i % 2 == 0) ? 0xFF303030 : 0xFF2A2A2A);
    }

    for (const auto &prop : s_props) {
        float dx = prop.pos.x - camX, dz = prop.pos.z - camZ;
        if (dx * dx + dz * dz > 380.0f * 380.0f) continue;
        if (prop.type == 0) {
            float th = 8.5f * prop.scale, cw = 5.2f * prop.scale;
            THRASHVERTEX q[4] = {
                { prop.pos.x - cw * 0.5f, prop.pos.y,      prop.pos.z, 1.0f, prop.color, 0, 0, 0 },
                { prop.pos.x + cw * 0.5f, prop.pos.y,      prop.pos.z, 1.0f, prop.color, 0, 1, 0 },
                { prop.pos.x + cw * 0.5f, prop.pos.y + th, prop.pos.z, 1.0f, prop.color, 0, 1, 1 },
                { prop.pos.x - cw * 0.5f, prop.pos.y + th, prop.pos.z, 1.0f, prop.color, 0, 0, 1 }
            };
            THRASH_drawquad(&q[0], &q[1], &q[2], &q[3]);
        }
    }
}

static void RenderSkyAndHorizon(float camX, float camY, float camZ) {
    glDepthMask(GL_FALSE);
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_NONE);
    THRASH_setstate(THRASH_STATE_FOGMODE, 0);

    glPushMatrix();
    glTranslatef(camX, camY, camZ);

    const int skySegs = 24;
    const float skyR = 760.0f;

    if (s_skyRenderMode == 0) return;

    // 1. Textured Zenith Sky Dome (st1a or autumn dusk gradient fallback)
    THRASH_settexture(s_skyDomeTex);
    for (int i = 0; i < skySegs; ++i) {
        float a0 = (float)i * 2.0f * (float)M_PI / (float)skySegs;
        float a1 = (float)(i + 1) * 2.0f * (float)M_PI / (float)skySegs;
        float x0 = cosf(a0) * skyR, z0 = sinf(a0) * skyR;
        float x1 = cosf(a1) * skyR, z1 = sinf(a1) * skyR;
        float u0 = (float)i / (float)skySegs * 2.0f;
        float u1 = (float)(i + 1) / (float)skySegs * 2.0f;

        uint32_t topCol = s_skyDomeTex ? 0xFFFFFFFF : 0xFF35485E;
        uint32_t midCol = s_skyDomeTex ? 0xFFFFDFC0 : 0xFFB8682A;
        THRASHVERTEX q[4] = {
            { x0, 420.0f, z0, 1.0f, topCol, 0, u0, 0.0f },
            { x1, 420.0f, z1, 1.0f, topCol, 0, u1, 0.0f },
            { x1,  45.0f, z1, 1.0f, midCol, 0, u1, 1.0f },
            { x0,  45.0f, z0, 1.0f, midCol, 0, u0, 1.0f }
        };
        THRASH_drawquad(&q[0], &q[1], &q[2], &q[3]);
    }

    // 2. Textured Normandie 360-degree Horizon Panorama Ring (horz)
    if (s_skyHorzTex && s_skyRenderMode >= 2) {
        THRASH_settexture(s_skyHorzTex);
        THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_DEFAULT);
        for (int i = 0; i < skySegs; ++i) {
            float a0 = (float)i * 2.0f * (float)M_PI / (float)skySegs;
            float a1 = (float)(i + 1) * 2.0f * (float)M_PI / (float)skySegs;
            float x0 = cosf(a0) * (skyR * 0.94f), z0 = sinf(a0) * (skyR * 0.94f);
            float x1 = cosf(a1) * (skyR * 0.94f), z1 = sinf(a1) * (skyR * 0.94f);
            float u0 = (float)i / (float)skySegs * 2.0f;
            float u1 = (float)(i + 1) / (float)skySegs * 2.0f;
            THRASHVERTEX q[4] = {
                { x0, 115.0f, z0, 1.0f, 0xFFFFEFE0, 0, u0, 0.0f },
                { x1, 115.0f, z1, 1.0f, 0xFFFFEFE0, 0, u1, 0.0f },
                { x1, -95.0f, z1, 1.0f, 0xFF9C6C44, 0, u1, 1.0f },
                { x0, -95.0f, z0, 1.0f, 0xFF9C6C44, 0, u0, 1.0f }
            };
            THRASH_drawquad(&q[0], &q[1], &q[2], &q[3]);
        }
        THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_NONE);
    } else {
        THRASH_settexture(nullptr);
        for (int i = 0; i < skySegs; ++i) {
            float a0 = (float)i * 2.0f * (float)M_PI / (float)skySegs;
            float a1 = (float)(i + 1) * 2.0f * (float)M_PI / (float)skySegs;
            float x0 = cosf(a0) * skyR, z0 = sinf(a0) * skyR;
            float x1 = cosf(a1) * skyR, z1 = sinf(a1) * skyR;
            THRASHVERTEX q[4] = {
                { x0,   45.0f, z0, 1.0f, 0xFFB8682A, 0, 0, 0 },
                { x1,   45.0f, z1, 1.0f, 0xFFB8682A, 0, 1, 0 },
                { x1, -110.0f, z1, 1.0f, 0xFF423522, 0, 1, 1 },
                { x0, -110.0f, z0, 1.0f, 0xFF423522, 0, 0, 1 }
            };
            THRASH_drawquad(&q[0], &q[1], &q[2], &q[3]);
        }
    }

    // 3. Sunset Sun Disc (suna)
    if (s_skySunTex) {
        THRASH_settexture(s_skySunTex);
        THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_ADD);
        THRASHVERTEX sq[4] = {
            { 180.0f, 240.0f, -520.0f, 1.0f, 0xFFFFE0A0, 0, 0, 0 },
            { 330.0f, 240.0f, -520.0f, 1.0f, 0xFFFFE0A0, 0, 1, 0 },
            { 330.0f,  90.0f, -520.0f, 1.0f, 0xFFFFB060, 0, 1, 1 },
            { 180.0f,  90.0f, -520.0f, 1.0f, 0xFFFFB060, 0, 0, 1 }
        };
        THRASH_drawquad(&sq[0], &sq[1], &sq[2], &sq[3]);
        THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_NONE);
    }

    glPopMatrix();
}

} // namespace

extern "C" {

int NormandieTrack3D_Init(void) {
    if (s_loaded) return 1;
    LoadWaypointsFromSCN();
    LoadWorldCRP();
    BuildTrackRibbon();
    return s_loaded ? 1 : 0;
}

void NormandieTrack3D_Shutdown(void) {
    for (THRASHTEXTURE *tex : s_crpTextures) {
        if (tex) THRASH_tfree(tex);
    }
    s_crpTextures.clear();
    s_crpTexNames.clear();
    s_crpTexHasAlpha.clear();
    s_crpMaterials.clear();
    s_worldMeshes.clear();
    s_roadCollTris.clear();

    if (s_skyDomeTex)  { THRASH_tfree(s_skyDomeTex);  s_skyDomeTex = nullptr; }
    if (s_skyHorzTex)  { THRASH_tfree(s_skyHorzTex);  s_skyHorzTex = nullptr; }
    if (s_skyCloudTex) { THRASH_tfree(s_skyCloudTex); s_skyCloudTex = nullptr; }
    if (s_skySunTex)   { THRASH_tfree(s_skySunTex);   s_skySunTex = nullptr; }

    s_waypoints.clear();
    s_slices.clear();
    s_props.clear();
    s_crpLoaded = false;
    s_loaded = false;
}

int NormandieTrack3D_IsLoaded(void) {
    return s_loaded ? 1 : 0;
}

float NormandieTrack3D_GetTotalLength(void) {
    return s_totalLength;
}

int NormandieTrack3D_GetWaypointCount(void) {
    if (!s_loaded) NormandieTrack3D_Init();
    return (int)s_waypoints.size();
}

int NormandieTrack3D_GetWaypointPos(int index, float *outX, float *outY, float *outZ, float *outDist) {
    if (!s_loaded) NormandieTrack3D_Init();
    if (index < 0 || index >= (int)s_waypoints.size()) return 0;
    const auto &wp = s_waypoints[index];
    if (outX) *outX = wp.center.x;
    if (outY) *outY = wp.center.y;
    if (outZ) *outZ = wp.center.z;
    if (outDist) *outDist = wp.dist;
    return 1;
}

int NormandieTrack3D_GetLoadedMeshCount(void) {
    return (int)s_worldMeshes.size();
}

int NormandieTrack3D_GetLoadedTextureCount(void) {
    int n = 0;
    for (THRASHTEXTURE *t : s_crpTextures) {
        if (t) n++;
    }
    return n;
}

int NormandieTrack3D_GetPointEx(float dist,
                                float *outPos,
                                float *outTangent,
                                float *outUp,
                                float *outRight,
                                float *outYaw,
                                float *outPitch,
                                float *outRoll,
                                float *outWidth)
{
    if (!s_loaded || s_slices.empty()) {
        NormandieTrack3D_Init();
    }
    if (s_slices.empty()) return 0;

    if (dist < 0.0f) dist = 0.0f;
    if (dist > s_totalLength) dist = s_totalLength;

    float queryDist = s_reverseTrack ? (s_totalLength - dist) : dist;
    float stepDist = 2.0f;
    int idx = (int)(queryDist / stepDist);
    if (idx >= (int)s_slices.size() - 1) idx = (int)s_slices.size() - 2;
    if (idx < 0) idx = 0;

    float t = (queryDist - idx * stepDist) / stepDist;
    t = std::max(0.0f, std::min(1.0f, t));

    const auto &s0 = s_slices[idx];
    const auto &s1 = s_slices[idx + 1];

    Vec3 p = s0.center * (1.0f - t) + s1.center * t;
    Vec3 tan = Normalize(s0.tangent * (1.0f - t) + s1.tangent * t);
    Vec3 up = Normalize(s0.up * (1.0f - t) + s1.up * t);
    Vec3 r = Normalize(s0.right * (1.0f - t) + s1.right * t);
    if (s_reverseTrack) {
        tan = tan * (-1.0f);
        r   = r * (-1.0f);
    }

    if (outPos) { outPos[0] = p.x; outPos[1] = p.y; outPos[2] = p.z; }
    if (outTangent) { outTangent[0] = tan.x; outTangent[1] = tan.y; outTangent[2] = tan.z; }
    if (outUp) { outUp[0] = up.x; outUp[1] = up.y; outUp[2] = up.z; }
    if (outRight) { outRight[0] = r.x; outRight[1] = r.y; outRight[2] = r.z; }

    float y = atan2f(-tan.x, -tan.z);
    float pitch = -atan2f(tan.y, sqrtf(tan.x * tan.x + tan.z * tan.z));
    float roll = atan2f(r.y, sqrtf(r.x * r.x + r.z * r.z));

    if (outYaw) *outYaw = y;
    if (outPitch) *outPitch = pitch;
    if (outRoll) *outRoll = roll;
    if (outWidth) *outWidth = s0.width * (1.0f - t) + s1.width * t;

    return 1;
}

int NormandieTrack3D_GetPoint(float dist,
                             float *outX, float *outY, float *outZ,
                             float *outYaw, float *outPitch, float *outRoll,
                             float *outWidth)
{
    float p[3];
    int res = NormandieTrack3D_GetPointEx(dist, p, nullptr, nullptr, nullptr, outYaw, outPitch, outRoll, outWidth);
    if (res) {
        if (outX) *outX = p[0];
        if (outY) *outY = p[1];
        if (outZ) *outZ = p[2];
    }
    return res;
}

float NormandieTrack3D_GetElevation(float x, float z) {
    if (!s_loaded || s_slices.empty()) {
        NormandieTrack3D_Init();
    }
    if (s_slices.empty()) return 0.0f;

    float minDistSq = 1e9f;
    int bestIdx = 0;
    for (size_t i = 0; i < s_slices.size(); i += 4) {
        float dx = s_slices[i].center.x - x;
        float dz = s_slices[i].center.z - z;
        float dsq = dx * dx + dz * dz;
        if (dsq < minDistSq) {
            minDistSq = dsq;
            bestIdx = (int)i;
        }
    }
    float sliceY = s_slices[bestIdx].center.y;
    float crpY = sliceY;
    if (SampleCRPRoadHeight(x, z, sliceY, crpY)) {
        return crpY;
    }
    return sliceY;
}

void NormandieTrack3D_Render(float camX, float camY, float camZ, float playerDist) {
    if (!s_loaded || s_slices.empty()) {
        NormandieTrack3D_Init();
    }
    if (s_slices.empty()) return;

    RenderSkyAndHorizon(camX, camY, camZ);

    glDepthMask(GL_TRUE);
    THRASH_setstate(THRASH_STATE_DEPTHBUFFER, 1);
    THRASH_setstate(THRASH_STATE_CULL, THRASH_CULL_NONE);

    if (!s_crpLoaded) {
        THRASH_settexture(nullptr);
        RenderProceduralFallback(camX, camZ, playerDist);
        return;
    }

    // Autumn horizon mist blending far chunks softly into Sky/horz
    float distScale = (s_viewDistScale >= 0.4f && s_viewDistScale <= 1.5f) ? s_viewDistScale : 1.0f;
    THRASH_setstate(THRASH_STATE_FOGCOLOUR, 0xFF9C6C44);
    THRASH_setstate(THRASH_STATE_FOGZNEAR, (int)(260.0f * distScale * 65536.0f));
    THRASH_setstate(THRASH_STATE_FOGZFAR, (int)(540.0f * distScale * 65536.0f));
    THRASH_setstate(THRASH_STATE_FOGMODE, GL_LINEAR);

    const float viewDist = 480.0f * distScale;
    std::vector<const WorldMesh*> visibleMeshes;
    visibleMeshes.reserve(160);
    for (const auto &wm : s_worldMeshes) {
        float dx = wm.center.x - camX;
        float dz = wm.center.z - camZ;
        float maxR = viewDist + wm.radius;
        if (dx * dx + dz * dz <= maxR * maxR) {
            visibleMeshes.push_back(&wm);
        }
    }

    THRASHTEXTURE *boundTex = (THRASHTEXTURE*)((uintptr_t)-1);

    // Pass 1: Opaque terrain, roads, churches, barns, stone walls, bridges
    THRASH_setstate(THRASH_STATE_ALPHATEST, 0);
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_NONE);
    for (const WorldMesh *wm : visibleMeshes) {
        for (const auto &batch : wm->batches) {
            if (batch.isAlpha || batch.verts.size() < 3) continue;
            THRASHTEXTURE *tex = (batch.texIdx >= 0 && batch.texIdx < (int)s_crpTextures.size())
                                 ? s_crpTextures[batch.texIdx] : nullptr;
            if (tex != boundTex) {
                THRASH_settexture(tex);
                boundTex = tex;
            }
            THRASH_drawtrimesh((int)(batch.verts.size() / 3),
                               const_cast<THRASHVERTEX*>(batch.verts.data()),
                               sizeof(THRASHVERTEX));
        }
    }

    // Pass 2: Alpha-cutout foliage, autumn trees, fences, cornfield, road signs
    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, 0.25f);
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_DEFAULT);
    for (const WorldMesh *wm : visibleMeshes) {
        for (const auto &batch : wm->batches) {
            if (!batch.isAlpha || batch.verts.size() < 3) continue;
            THRASHTEXTURE *tex = (batch.texIdx >= 0 && batch.texIdx < (int)s_crpTextures.size())
                                 ? s_crpTextures[batch.texIdx] : nullptr;
            if (tex != boundTex) {
                THRASH_settexture(tex);
                boundTex = tex;
            }
            THRASH_drawtrimesh((int)(batch.verts.size() / 3),
                               const_cast<THRASHVERTEX*>(batch.verts.data()),
                               sizeof(THRASHVERTEX));
        }
    }

    glDisable(GL_ALPHA_TEST);
    THRASH_setstate(THRASH_STATE_ALPHA, THRASH_ALPHA_NONE);
    THRASH_setstate(THRASH_STATE_FOGMODE, 0);
    THRASH_settexture(nullptr);
}

void NormandieTrack3D_SetReverse(int reverse) {
    s_reverseTrack = reverse ? 1 : 0;
}

int NormandieTrack3D_GetReverse(void) {
    return s_reverseTrack;
}

void NormandieTrack3D_SetRenderOptions(int skyMode, float viewDistScale) {
    s_skyRenderMode = skyMode;
    s_viewDistScale = viewDistScale;
}

} // extern "C"
