/* \real\cmn\packet.c */
#include "packet.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* CRC-16 Table for Network Packets (Original binary VA: 0x005E09C0) */
static const uint32_t s_packetCrcTable[256] = {
    0x00000000U, 0x0000C0C1U, 0x0000C181U, 0x00000140U, 0x0000C301U, 0x000003C0U, 0x00000280U, 0x0000C241U,
    0x0000C601U, 0x000006C0U, 0x00000780U, 0x0000C741U, 0x00000500U, 0x0000C5C1U, 0x0000C481U, 0x00000440U,
    0x0000CC01U, 0x00000CC0U, 0x00000D80U, 0x0000CD41U, 0x00000F00U, 0x0000CFC1U, 0x0000CE81U, 0x00000E40U,
    0x00000A00U, 0x0000CAC1U, 0x0000CB81U, 0x00000B40U, 0x0000C901U, 0x000009C0U, 0x00000880U, 0x0000C841U,
    0x0000D801U, 0x000018C0U, 0x00001980U, 0x0000D941U, 0x00001B00U, 0x0000DBC1U, 0x0000DA81U, 0x00001A40U,
    0x00001E00U, 0x0000DEC1U, 0x0000DF81U, 0x00001F40U, 0x0000DD01U, 0x00001DC0U, 0x00001C80U, 0x0000DC41U,
    0x00001400U, 0x0000D4C1U, 0x0000D581U, 0x00001540U, 0x0000D701U, 0x000017C0U, 0x00001680U, 0x0000D641U,
    0x0000D201U, 0x000012C0U, 0x00001380U, 0x0000D341U, 0x00001100U, 0x0000D1C1U, 0x0000D081U, 0x00001040U,
    0x0000F001U, 0x000030C0U, 0x00003180U, 0x0000F141U, 0x00003300U, 0x0000F3C1U, 0x0000F281U, 0x00003240U,
    0x00003600U, 0x0000F6C1U, 0x0000F781U, 0x00003740U, 0x0000F501U, 0x000035C0U, 0x00003480U, 0x0000F441U,
    0x00003C00U, 0x0000FCC1U, 0x0000FD81U, 0x00003D40U, 0x0000FF01U, 0x00003FC0U, 0x00003E80U, 0x0000FE41U,
    0x0000FA01U, 0x00003AC0U, 0x00003B80U, 0x0000FB41U, 0x00003900U, 0x0000F9C1U, 0x0000F881U, 0x00003840U,
    0x00002800U, 0x0000E8C1U, 0x0000E981U, 0x00002940U, 0x0000EB01U, 0x00002BC0U, 0x00002A80U, 0x0000EA41U,
    0x0000EE01U, 0x00002EC0U, 0x00002F80U, 0x0000EF41U, 0x00002D00U, 0x0000EDC1U, 0x0000EC81U, 0x00002C40U,
    0x0000E401U, 0x000024C0U, 0x00002580U, 0x0000E541U, 0x00002700U, 0x0000E7C1U, 0x0000E681U, 0x00002640U,
    0x00002200U, 0x0000E2C1U, 0x0000E381U, 0x00002340U, 0x0000E101U, 0x000021C0U, 0x00002080U, 0x0000E041U,
    0x0000A001U, 0x000060C0U, 0x00006180U, 0x0000A141U, 0x00006300U, 0x0000A3C1U, 0x0000A281U, 0x00006240U,
    0x00006600U, 0x0000A6C1U, 0x0000A781U, 0x00006740U, 0x0000A501U, 0x000065C0U, 0x00006480U, 0x0000A441U,
    0x00006C00U, 0x0000ACC1U, 0x0000AD81U, 0x00006D40U, 0x0000AF01U, 0x00006FC0U, 0x00006E80U, 0x0000AE41U,
    0x0000AA01U, 0x00006AC0U, 0x00006B80U, 0x0000AB41U, 0x00006900U, 0x0000A9C1U, 0x0000A881U, 0x00006840U,
    0x00007800U, 0x0000B8C1U, 0x0000B981U, 0x00007940U, 0x0000BB01U, 0x00007BC0U, 0x00007A80U, 0x0000BA41U,
    0x0000BE01U, 0x00007EC0U, 0x00007F80U, 0x0000BF41U, 0x00007D00U, 0x0000BDC1U, 0x0000BC81U, 0x00007C40U,
    0x0000B401U, 0x000074C0U, 0x00007580U, 0x0000B541U, 0x00007700U, 0x0000B7C1U, 0x0000B681U, 0x00007640U,
    0x00007200U, 0x0000B2C1U, 0x0000B381U, 0x00007340U, 0x0000B101U, 0x000071C0U, 0x00007080U, 0x0000B041U,
    0x00005000U, 0x000090C1U, 0x00009181U, 0x00005140U, 0x00009301U, 0x000053C0U, 0x00005280U, 0x00009241U,
    0x00009601U, 0x000056C0U, 0x00005780U, 0x00009741U, 0x00005500U, 0x000095C1U, 0x00009481U, 0x00005440U,
    0x00009C01U, 0x00005CC0U, 0x00005D80U, 0x00009D41U, 0x00005F00U, 0x00009FC1U, 0x00009E81U, 0x00005E40U,
    0x00005A00U, 0x00009AC1U, 0x00009B81U, 0x00005B40U, 0x00009901U, 0x000059C0U, 0x00005880U, 0x00009841U,
    0x00008801U, 0x000048C0U, 0x00004980U, 0x00008941U, 0x00004B00U, 0x00008BC1U, 0x00008A81U, 0x00004A40U,
    0x00004E00U, 0x00008EC1U, 0x00008F81U, 0x00004F40U, 0x00008D01U, 0x00004DC0U, 0x00004C80U, 0x00008C41U,
    0x00004400U, 0x000084C1U, 0x00008581U, 0x00004540U, 0x00008701U, 0x000047C0U, 0x00004680U, 0x00008641U,
    0x00008201U, 0x000042C0U, 0x00004380U, 0x00008341U, 0x00004100U, 0x000081C1U, 0x00008081U, 0x00004040U
};

/* VA: 0x005AFAC0 */
static uint16_t PACKET_calc_crc16(const uint8_t *data, int len)
{
    uint32_t u1 = 0xFBEAU;
    uint32_t u2 = 0;
    uint32_t u3 = 0;
    while (len-- > 0) {
        u2 = (*data++ ^ (uint8_t)(u1 ^ u3)) & 0xFF;
        u1 = (u1 ^ u3) >> 8;
        u3 = s_packetCrcTable[u2];
    }
    return (uint16_t)(u1 ^ u3);
}

/* VA: 0x00584150 */
int PACKET_get_id(void *packet)
{
    if (!packet) return 0;
    return *(int *)((char *)packet + 4);
}

/* VA: 0x00584360 */
void PACKET_calc_checksum(void *packet, int a2)
{
    if (!packet || a2 < 6) return;
    uint8_t *p = (uint8_t *)packet;
    p[4] = 0;
    p[5] = 0;
    uint16_t csum = PACKET_calc_crc16(p, a2);
    p[4] = (uint8_t)(csum >> 8);
    p[5] = (uint8_t)(csum & 0xFF);
}

/* VA: 0x00584390 */
void PACKET_setup_header(void *packet)
{
    if (!packet) return;
    int *p = (int *)packet;
    int id = p[0x1E];
    if (id == -1 || id == 0) {
        id = p[0x1D];
    }
    int obj = *p;
    if (obj) {
        p[10] = (int)*(uint16_t *)((char *)(uintptr_t)obj + 0x2E);
    }
    p[0x28] = ((id - 1) & 0x7F);
}

/* VA: 0x005842A0 */
int PACKET_release_ref(void *packet, void *ctx)
{
    if (!packet) return 1;
    int *pRefs = (int *)((char *)packet + 8);
    int refs = *pRefs;
    *pRefs = refs - 1;
    if (refs > 0) {
        return 1;
    }
    if (!ctx) return 1;
    PACKET_sub_5842e0(packet);
    return 1;
}

/* VA: 0x00584630 */
int PACKET_verify_checksum(void *packet, int a2)
{
    if (!packet) return 0;
    if (a2 <= 0) return 1;
    uint8_t *p = (uint8_t *)packet;
    uint8_t orig_msb = p[4];
    uint8_t orig_lsb = p[5];
    PACKET_calc_checksum(packet, a2);
    int match = (p[4] == orig_msb && p[5] == orig_lsb);
    p[4] = orig_msb;
    p[5] = orig_lsb;
    return match;
}

/* VA: 0x00584740 */
void PACKET_free_packet(void *packet)
{
    if (packet) {
        *(int *)((char *)packet + 0x28) = 0;
    }
}

/* VA: 0x00584A10 */
int PACKET_decrement_queue(void *queue, void *ctx)
{
    (void)ctx;
    if (!queue) return 1;
    int count = *(int *)((char *)queue + 8);
    if (count > 0) {
        *(int *)((char *)queue + 8) = count - 1;
    }
    return 1;
}

/* VA: 0x00584970 */
void PACKET_sub_584970(void *ctx, int a1, int a2)
{
    (void)ctx; (void)a1; (void)a2;
}

/* VA: 0x00583E45 */
int PACKET_sub_583e45(void *ctx, void *src, int a3)
{
    (void)ctx; (void)src; (void)a3;
    return 1;
}

/* VA: 0x00584160 */
void* PACKET_sub_584160(void *ctx, int a1)
{
    (void)ctx; (void)a1;
    return NULL;
}

/* VA: 0x005842E0 */
void PACKET_sub_5842e0(void *packet)
{
    (void)packet;
}

/* VA: 0x005843C0 */
int PACKET_sub_5843c0(void *packet, void *buf, int len)
{
    (void)packet; (void)buf; (void)len;
    return 0;
}

/* VA: 0x00584490 */
int PACKET_sub_584490(void *ctx, void *packet)
{
    (void)ctx; (void)packet;
    return 1;
}

/* VA: 0x00584670 */
int PACKET_sub_584670(void *packet)
{
    (void)packet;
    return 0;
}

/* VA: 0x005846F0 */
void PACKET_sub_5846f0(void *packet, int a1)
{
    (void)packet; (void)a1;
}

/* VA: 0x00584780 */
void PACKET_sub_584780(void *packet, int a1, int a2)
{
    (void)packet; (void)a1; (void)a2;
}

/* VA: 0x00584850 */
int PACKET_sub_584850(void *packet)
{
    (void)packet;
    return 0;
}

/* VA: 0x005848C0 */
int PACKET_sub_5848c0(void *packet)
{
    (void)packet;
    return 0;
}

/* VA: 0x00584930 */
int PACKET_sub_584930(void *packet)
{
    (void)packet;
    return 0;
}

/* VA: 0x0058495A */
void PACKET_sub_58495a(void)
{
}

/* VA: 0x0058495F */
int PACKET_sub_58495f(void)
{
    return 0;
}

/* VA: 0x005849B8 */
void PACKET_sub_5849b8(void *ctx, int a1)
{
    (void)ctx; (void)a1;
}

/* VA: 0x00584A50 */
int PACKET_sub_584a50(void *ctx, void *packet, int a3)
{
    (void)ctx; (void)packet; (void)a3;
    return 1;
}

