#include "types.h"
#include "nucore/nufile.h"

/* NuPPLoadBuffer reads three 32-bit header words before byte-swapping sizes. */
struct rnc_header_s {
    u32 signature;
    u32 unpackedSize;
    u32 packedSize;
};

s32 NuFileSeek(s32 handle, s32 offset, s32 whence);
void NuPPUnpack(void* packed, s8* output);

void (*NuErrorProlog(char* file, s32 line))();
void (*NuDebugMsgProlog(char* file, s32 line))();
static const char lbl_8018DD64[] = "../nu2api.legogc/nucore/ngc_obj/../rnc.c";
static const char str_NuPPLoadBuffer1_SeekFailureRetrying[] = "NuPPLoadBuffer1 - recoverable seek failure, retrying";
static const char str_NuPPLoadBuffer2_ReadFailureRetrying[] = "NuPPLoadBuffer2 - recoverable read failure, retrying";
static const char lbl_8018DE00[] __attribute__((section(".rodata"))) = "Seeking";
static const char str_NuPPLoadBuffer3_SeekFailureRetrying[] = "NuPPLoadBuffer3 - recoverable seek failure, retrying";
static const char lbl_8018DE40[] __attribute__((section(".rodata"))) = "Reading";
static const char str_NuPPLoadBuffer4_ReadFailureRetrying[] = "NuPPLoadBuffer4 - recoverable read failure, retrying (err%d)";
static const char lbl_8018DE88[] = "Loaded %d bytes and unpacked to %d bytes in %d ticks";
static const char lbl_8018DEC0[] = "given buffer (%d) too small for (%d)";
static const char str_NuPPLoadBuffer5_SeekFailureRetrying[] = "NuPPLoadBuffer5 - recoverable seek failure, retrying";
static const char str_NuPPLoadBuffer6_ReadFailureRetrying[] = "NuPPLoadBuffer6 - recoverable read failure, retrying";

static inline u32 RncSwap(u32 word)
{
    return (word >> 24) | ((word >> 8) & 0xff00) | ((word << 8) & 0xff0000) | (word << 24);
}

s32 NuPPLoadBuffer(s32 handle, u8* output, s32 capacity)
{
    struct rnc_header_s header;
    s32 result;
    u8* packed;
    u8* source;
    /* Retail passes an uninitialized timing register to the final diagnostic.
     * Keep this nonmatching scaffold defined while that source shape is unresolved. */
    s32 unusedTime = 0;
    do {
        while (NuFileSeek(handle, 0, 0) < 0) {
            NuDebugMsgProlog(lbl_8018DD64, 0x96)(str_NuPPLoadBuffer1_SeekFailureRetrying);
        }
        result = NuFileRead(handle, &header, 12);
        if (result < 0) {
            NuDebugMsgProlog(lbl_8018DD64, 0x9a)(str_NuPPLoadBuffer2_ReadFailureRetrying);
        }
    } while (result < 0);
    if (header.signature == 0x02434e52) {
        header.unpackedSize = RncSwap(header.unpackedSize);
        header.packedSize = RncSwap(header.packedSize) + 18;
        packed = (u8*)((u32)output + (header.unpackedSize + 0x100) - header.packedSize);
        source = packed - 4;
        do {
            NuDebugMsgProlog(lbl_8018DD64, 0xaa)(lbl_8018DE00);
            while (NuFileSeek(handle, 4, 0) < 0) {
                NuDebugMsgProlog(lbl_8018DD64, 0xac)(str_NuPPLoadBuffer3_SeekFailureRetrying);
            }
            NuDebugMsgProlog(lbl_8018DD64, 0xaf)(lbl_8018DE40);
            result = NuFileRead(handle, packed, header.packedSize - 4);
            if (result < 0) {
                NuDebugMsgProlog(lbl_8018DD64, 0xb2)(str_NuPPLoadBuffer4_ReadFailureRetrying, result);
            }
        } while (result < 0);
        NuPPUnpack(source, (s8*)output);
        NuDebugMsgProlog(lbl_8018DD64, 0xba)(lbl_8018DE88, header.packedSize, header.unpackedSize, unusedTime);
        result = header.unpackedSize;
    } else {
        result = NuFileOpenSize(handle);
        if (result > capacity) {
            NuErrorProlog(lbl_8018DD64, 0xc0)(lbl_8018DEC0, capacity, result);
        }
        do {
            while (NuFileSeek(handle, 0, 0) < 0) {
                NuDebugMsgProlog(lbl_8018DD64, 0xc6)(str_NuPPLoadBuffer5_SeekFailureRetrying);
            }
            if (NuFileRead(handle, output, result) >= 0) break;
            NuDebugMsgProlog(lbl_8018DD64, 0xca)(str_NuPPLoadBuffer6_ReadFailureRetrying);
        } while (1);
    }
    return result;
}

/* RNC method-2 unpacker using register/pointer unions matching ProDG big-endian codegen. */
void NuPPUnpack(void* packed, s8* output)
{
    typedef union {
        u32 u;
        u16 w;
        u8 b;
    } RncReg;
    typedef union {
        u32 u;
        u8* p;
    } RncPtr;
    RncReg r0, r1, r2, r3, r4, r5, r6, r7, r8;
    RncPtr a0, a1, a2, a3, a4, a5, a6;
    u16 stk[66];

    a1.u = 0;
    r8.u = a1.u;
    r4.u = r8.u;
    r3.u = r4.u;
    a0.u = r3.u;
    r2.u = a0.u;
    r1.u = r2.u;
    r0.u = r1.u;

    a2.u = (u32)(stk + 64);
    packed = (u8*)packed + 4;
    a1.u = (u32)packed;
    a0.u = (u32)output;

    r8.u = *(u8*)a1.u;
    r0.u = *(u8*)(a1.u + 1);
    r3.u = *(u8*)(a1.u + 2);
    r1.u = *(u8*)(a1.u + 3);
    r8.u = r8.u << 24;
    r0.u = r0.u << 16;
    r3.u = r3.u << 8;
    r8.u = r8.u | r0.u;
    r8.u = r8.u | r3.u;
    r8.u = r8.u | r1.u;
    a1.u = a1.u + 4;
    *(u32*)a2.u = r8.u;

    a3.u = a1.u;
    a3.u = a3.u + 10;
    a5.u = a0.u;
    a6.u = a5.u;
    a6.u = a6.u + r8.u;

    r8.u = *(u8*)a1.u;
    r0.u = *(u8*)(a1.u + 1);
    r3.u = *(u8*)(a1.u + 2);
    r1.u = *(u8*)(a1.u + 3);
    r8.u = r8.u << 24;
    r0.u = r0.u << 16;
    r3.u = r3.u << 8;
    r8.u = r8.u | r0.u;
    r8.u = r8.u | r3.u;
    r8.u = r8.u | r1.u;
    a1.u = a1.u + 4;
    a4.u = a3.u;
    a4.u = a4.u + r8.u;

    a2.u = a2.u - 2;
    *(u16*)a2.u = 0;

    r5.u = 0xffffff00;
    r1.u = 1;
    r5.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    r5.u = r5.u + r5.u;
    r5.u = r5.u + r1.u;
    r5.u = r5.u + r5.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    goto L_token;

L_refill_0:
    r5.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    r5.u = r5.u + r5.u;
    r5.u = r5.u + r1.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    goto L_bulk_acc;

L_refill_1:
    r5.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    r5.u = r5.u + r5.u;
    r5.u = r5.u + r1.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    goto L_len_acc;

L_refill_2:
    r5.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    r5.u = r5.u + r5.u;
    r5.u = r5.u + r1.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    goto L_len_ext;

L_refill_3:
    r5.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    r5.u = r5.u + r5.u;
    r5.u = r5.u + r1.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    goto L_len_low;

L_refill_4:
    r5.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    r5.u = r5.u + r5.u;
    r5.u = r5.u + r1.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    goto L_dist_pre;

L_refill_5:
    r5.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    r5.u = r5.u + r5.u;
    r5.u = r5.u + r1.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    goto L_dist_hi;

L_refill_6:
    r5.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    r5.u = r5.u + r5.u;
    r5.u = r5.u + r1.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    goto L_dist_ext;

L_refill_7:
    r5.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    r5.u = r5.u + r5.u;
    r5.u = r5.u + r1.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    goto L_dist_low_acc;

L_bulk_start:
    r6.u = 3;
    goto L_bulk_bit;

L_bulk_bit:
    r5.u = r5.u + r5.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    r5.u = r5.u & 0xff;
    if (r5.u == 0)
        goto L_refill_0;

L_bulk_acc:
    r7.u = r7.u + r7.u;
    r7.u = r7.u + r1.u;
    r1.u = r7.u >> 16;
    r1.u = r1.u & 1;
    r6.u = r6.u - 1;
    if ((s32)r6.u >= 0)
        goto L_bulk_bit;
    r7.u = r7.u + 2;

L_bulk_copy:
    r0.u = *(u8*)a3.u;
    r3.u = *(u8*)(a3.u + 1);
    *(u8*)a5.u = r0.b;
    a5.p[1] = r3.b;
    r0.u = *(u8*)(a3.u + 2);
    r3.u = *(u8*)(a3.u + 3);
    a5.p[2] = r0.b;
    a5.p[3] = r3.b;
    a3.u = a3.u + 4;
    r7.u = r7.u - 1;
    a5.u = a5.u + 4;
    if (!((s32)r7.u < 0))
        goto L_bulk_copy;
    else
        goto L_token;

L_match_len:
    r5.u = r5.u + r5.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    r5.u = r5.u & 0xff;
    if (r5.u == 0)
        goto L_refill_1;

L_len_acc:
    r6.u = r6.u + r6.u;
    r6.u = r6.u + r1.u;
    r5.u = r5.u + r5.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    r5.u = r5.u & 0xff;
    if (r5.u == 0)
        goto L_refill_2;

L_len_ext:
    if (r1.u == 0)
        goto L_match_dist;
    r6.u = r6.u - 1;
    r5.u = r5.u + r5.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    r5.u = r5.u & 0xff;
    if (r5.u == 0)
        goto L_refill_3;

L_len_low:
    r6.u = r6.u + r6.u;
    r6.u = r6.u + r1.u;
    r1.u = r6.u >> 16;
    r1.u = r1.u & 1;
    r0.u = r6.u - 9;
    if (!(r0.u == 0))
        goto L_match_dist;
    else
        goto L_bulk_start;

L_match_dist:
    r5.u = r5.u + r5.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    r5.u = r5.u & 0xff;
    if (r5.u == 0)
        goto L_refill_4;

L_dist_pre:
    if (r1.u == 0)
        goto L_read_dist;
    r5.u = r5.u + r5.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    r5.u = r5.u & 0xff;
    if (r5.u == 0)
        goto L_refill_5;

L_dist_hi:
    r7.u = r7.u + r7.u;
    r7.u = r7.u + r1.u;
    r5.u = r5.u + r5.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    r5.u = r5.u & 0xff;
    if (r5.u == 0)
        goto L_refill_6;

L_dist_ext:
    if (r1.u != 0)
        goto L_dist_ext_pre;
    if (r7.u != 0)
        goto L_dist_pack;
    r7.u = r7.u + 1;
    goto L_dist_low;

L_dist_low:
    r5.u = r5.u + r5.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    r5.u = r5.u & 0xff;
    if (r5.u == 0)
        goto L_refill_7;

L_dist_low_acc:
    r7.u = r7.u + r7.u;
    r7.u = r7.u + r1.u;
    r1.u = r7.u >> 16;
    r1.u = r1.u & 1;
    goto L_dist_pack;

L_dist_pack:
    r0.u = r7.u << 8;
    r0.u = r0.u & 0xff00;
    r7.u = r7.u >> 8;
    r7.u = r7.u | r0.u;
    goto L_read_dist;

L_read_dist:
    r4.u = r7.u & 0xff00;
    r7.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    r7.u = r7.u | r4.u;
    a1.u = a5.u;
    a1.u = a1.u - r7.u;
    a1.u = a1.u - 1;
    r1.u = r6.u & 1;
    r6.u = r6.u >> 1;
    if (r1.u == 0)
        goto L_pairs_setup;
    r0.u = *(u8*)a1.u;
    a1.u = a1.u + 1;
    *(u8*)a5.u = r0.b;
    a5.u = a5.u + 1;
    goto L_pairs_setup;

L_pairs_setup:
    r6.u = r6.u - 1;
    if (r7.u != 0)
        goto L_backref;
    r4.u = r7.u & 0xff00;
    r7.u = *(u8*)a1.u;
    r7.u = r7.u | r4.u;

L_repeat:
    *(u8*)a5.u = r7.b;
    r6.u = r6.u - 1;
    a5.p[1] = r7.b;
    a5.u = a5.u + 2;
    if (!((s32)r6.u < 0))
        goto L_repeat;
    else
        goto L_token;

L_backref:
    r3.u = *(u8*)(a1.u + 1);
    r0.u = *(u8*)a1.u;
    a5.p[1] = r3.b;
    *(u8*)a5.u = r0.b;
    a1.u = a1.u + 2;
    r6.u = r6.u - 1;
    a5.u = a5.u + 2;
    if (!((s32)r6.u < 0))
        goto L_backref;
    else
        goto L_token;

L_refill_tok:
    r5.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    r5.u = r5.u + r5.u;
    r5.u = r5.u + r1.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    if (!(r1.u != 0))
        goto L_lit_copy;
    else
        goto L_decode_match;

L_lit_copy:
    r0.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    *(u8*)a5.u = r0.b;
    a5.u = a5.u + 1;
    goto L_token;

L_token:
    r5.u = r5.u + r5.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    if (r1.u != 0)
        goto L_tok_bound;
    r0.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    *(u8*)a5.u = r0.b;
    a5.u = a5.u + 1;
    r5.u = r5.u + r5.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    if (!(r1.u == 0))
        goto L_tok_bound;
    else
        goto L_lit_copy;

L_tok_bound:
    r5.u = r5.u & 0xff;
    if (!(r5.u == 0))
        goto L_decode_match;
    else
        goto L_refill_tok;

L_decode_match:
    r6.u = 2;
    r7.u = 0;
    r5.u = r5.u + r5.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    r5.u = r5.u & 0xff;
    if (r5.u == 0)
        goto L_refill_8;

L_match_kind:
    if (r1.u == 0)
        goto L_match_len;
    r5.u = r5.u + r5.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    r5.u = r5.u & 0xff;
    if (r5.u == 0)
        goto L_refill_9;

L_match_short:
    if (r1.u == 0)
        goto L_read_dist;
    r6.u = r6.u + 1;
    r5.u = r5.u + r5.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    r5.u = r5.u & 0xff;
    if (r5.u == 0)
        goto L_refill_10;

L_match_long:
    if (r1.u == 0)
        goto L_match_dist;
    r6.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    if (r6.u == 0)
        goto L_end_check;
    r6.u = r6.u + 8;
    goto L_match_dist;

L_dist_ext_pre:
    r5.u = r5.u + r5.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    r5.u = r5.u & 0xff;
    if (r5.u == 0)
        goto L_refill_11;

L_dist_ext_bit:
    r7.u = r7.u + r7.u;
    r7.u = r7.u + r1.u;
    r1.u = r7.u >> 16;
    r1.u = r1.u & 1;
    r7.u = r7.u | 4;
    r5.u = r5.u + r5.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    r5.u = r5.u & 0xff;
    if (r5.u == 0)
        goto L_refill_12;

L_dist_ext_low:
    if (!(r1.u == 0))
        goto L_dist_pack;
    else
        goto L_dist_low;

L_refill_8:
    r5.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    r5.u = r5.u + r5.u;
    r5.u = r5.u + r1.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    goto L_match_kind;

L_refill_9:
    r5.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    r5.u = r5.u + r5.u;
    r5.u = r5.u + r1.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    goto L_match_short;

L_refill_10:
    r5.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    r5.u = r5.u + r5.u;
    r5.u = r5.u + r1.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    goto L_match_long;

L_refill_11:
    r5.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    r5.u = r5.u + r5.u;
    r5.u = r5.u + r1.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    goto L_dist_ext_bit;

L_refill_12:
    r5.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    r5.u = r5.u + r5.u;
    r5.u = r5.u + r1.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    goto L_dist_ext_low;

L_end_check:
    r5.u = r5.u + r5.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;
    r5.u = r5.u & 0xff;
    if (r5.u != 0)
        goto L_block_end;
L_refill_13:
    r5.u = *(u8*)a3.u;
    a3.u = a3.u + 1;
    r5.u = r5.u + r5.u;
    r5.u = r5.u + r1.u;
    r1.u = r5.u >> 8;
    r1.u = r1.u & 1;

L_block_end:
    if (r1.u != 0)
        goto L_token;
    r8.u = *(u16*)a2.u;
    a2.u = a2.u + 2;
    if (r8.u == 0)
        goto L_ret;

L_restore:
    r2.u = *(u16*)a2.u;
    a2.u = a2.u + 2;
    *(u8*)a5.u = r2.b;
    a5.u = a5.u + 1;
    r8.u = r8.u - 1;
    if (!(r8.u == 0))
        goto L_restore;
    else
        goto L_ret;

L_ret:
    return;
}

/* Retail .rodata 0x8018DF55: 3-byte alignment pad to the 4-aligned TU end. */
__asm__(".section \".rodata\"\n.align 2\n");
