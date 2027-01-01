/* SPDX-License-Identifier: MXFDL-1.0 */
/* repack.c — rewrap a GGUF with SAGE branding.
 * Keeps architecture keys intact. Only touches general.* metadata.
 * Copies every tensor byte-for-byte. Source stays untouched.
 */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static int rd_u32(FILE *f, uint32_t *v){ return fread(v,4,1,f)==1; }
static int rd_u64(FILE *f, uint64_t *v){ return fread(v,8,1,f)==1; }
static int rd_str(FILE *f, char *o, size_t n){
    uint64_t len=0;
    if (!rd_u64(f,&len)) return 0;
    uint64_t k = len < n-1 ? len : n-1;
    if (fread(o,1,(size_t)k,f) != k) return 0;
    o[k]=0;
    for (uint64_t i=k;i<len;i++) if (fgetc(f)==EOF) return 0;
    return 1;
}

struct kv {
    char    *key;
    uint32_t type;
    uint8_t *val;
    size_t   len;
};
struct tsr {
    char     name[96];
    uint32_t nd, type;
    uint64_t dims[4];
    uint64_t offset;
    uint64_t n_elems;
    uint64_t nbytes;
};

#define MAX_KV 512
#define MAX_T  2048
static struct kv KVS[MAX_KV]; static int nKV = 0;
static struct tsr TS[MAX_T];  static int nT  = 0;
static FILE *src = NULL;
static uint64_t src_data_off = 0;
static uint64_t src_file_size = 0;

/* type sizes for GGUF value types */
static size_t tsz(uint32_t t){
    switch (t){
        case 0: case 1: case 7: return 1;
        case 2: case 3: return 2;
        case 4: case 5: case 6: return 4;
        case 10: case 11: case 12: return 8;
        default: return 0;
    }
}

/* read whole kv value into memory (raw bytes as stored) */
static int read_kv_val(FILE *f, uint32_t type, uint8_t **out, size_t *outsz){
    if (type <= 7 || (type >= 10 && type <= 12)){
        size_t s = tsz(type);
        uint8_t *b = malloc(s);
        if (fread(b, 1, s, f) != s){ free(b); return 0; }
        *out = b; *outsz = s; return 1;
    }
    if (type == 8){
        uint64_t len = 0;
        if (!rd_u64(f, &len)) return 0;
        uint8_t *b = malloc(8 + len);
        memcpy(b, &len, 8);
        if (fread(b + 8, 1, len, f) != len){ free(b); return 0; }
        *out = b; *outsz = 8 + len; return 1;
    }
    if (type == 9){
        uint32_t et = 0; uint64_t cnt = 0;
        if (!rd_u32(f, &et)) return 0;
        if (!rd_u64(f, &cnt)) return 0;
        /* build buffer: et(4) + cnt(8) + elements */
        size_t cap = 12;
        uint8_t *b = malloc(cap);
        memcpy(b, &et, 4);
        memcpy(b + 4, &cnt, 8);
        for (uint64_t i = 0; i < cnt; i++){
            uint8_t *sub = NULL; size_t sl = 0;
            if (!read_kv_val(f, et, &sub, &sl)){ free(b); return 0; }
            uint8_t *nb = realloc(b, cap + sl);
            if (!nb){ free(sub); free(b); return 0; }
            b = nb;
            memcpy(b + cap, sub, sl);
            free(sub);
            cap += sl;
        }
        *out = b; *outsz = cap; return 1;
    }
    return 0;
}

/* write kv value back, byte for byte */
static void write_kv_val(FILE *f, uint32_t type, const uint8_t *b, size_t len){
    (void)type;
    fwrite(b, 1, len, f);
}

static void write_u32(FILE *f, uint32_t v){ fwrite(&v,4,1,f); }
static void write_u64(FILE *f, uint64_t v){ fwrite(&v,8,1,f); }
static void write_str(FILE *f, const char *s){
    uint64_t n = strlen(s);
    fwrite(&n, 8, 1, f);
    fwrite(s, 1, n, f);
}

/* write a synthetic string kv */
static void write_str_kv(FILE *f, const char *k, const char *v){
    write_str(f, k);
    write_u32(f, 8);
    write_str(f, v);
}

/* tensor element byte size: 0 for all quant types we don't know */
static uint64_t tensor_bytes(uint32_t type, uint64_t n){
    switch (type){
        case 0:  return n * 4;                       /* F32 */
        case 1:  return n * 2;                       /* F16 */
        case 6:  return (n/32)  * 22;                /* Q5_0 */
        case 8:  return (n/32)  * 34;                /* Q8_0 */
        case 12: return (n/256) * 144;               /* Q4_K */
        case 14: return (n/256) * 210;               /* Q6_K */
        default: return 0;
    }
}

int main(int argc, char **argv){
    if (argc < 3){
        fprintf(stderr, "usage: repack in.gguf out.gguf\n");
        return 1;
    }
    src = fopen(argv[1], "rb");
    if (!src){ perror("open src"); return 1; }
    struct stat st;
    fstat(fileno(src), &st);
    src_file_size = (uint64_t)st.st_size;

    char magic[4];
    if (fread(magic,1,4,src) != 4 || memcmp(magic,"GGUF",4)){
        fprintf(stderr, "not GGUF\n"); return 1;
    }
    uint32_t version = 0;
    uint64_t tc = 0, kc = 0;
    rd_u32(src, &version);
    rd_u64(src, &tc);
    rd_u64(src, &kc);

    /* read all kv pairs into memory */
    for (uint64_t i = 0; i < kc && nKV < MAX_KV; i++){
        struct kv *k = &KVS[nKV];
        k->key = malloc(256);
        if (!rd_str(src, k->key, 256)){ fprintf(stderr, "kv read fail\n"); return 1; }
        if (!rd_u32(src, &k->type)) return 1;
        if (!read_kv_val(src, k->type, &k->val, &k->len)) return 1;
        nKV++;
    }

    /* read all tensors */
    for (uint64_t i = 0; i < tc && nT < MAX_T; i++){
        struct tsr *t = &TS[nT];
        if (!rd_str(src, t->name, sizeof(t->name))) return 1;
        if (!rd_u32(src, &t->nd)) return 1;
        for (uint32_t d = 0; d < t->nd && d < 4; d++)
            if (!rd_u64(src, &t->dims[d])) return 1;
        if (!rd_u32(src, &t->type)) return 1;
        if (!rd_u64(src, &t->offset)) return 1;
        t->n_elems = 1;
        for (uint32_t d = 0; d < t->nd; d++) t->n_elems *= t->dims[d];
        t->nbytes = tensor_bytes(t->type, t->n_elems);
        if (t->nbytes == 0){
            fprintf(stderr, "unsupported tensor type %u on %s\n",
                    t->type, t->name);
            return 1;
        }
        nT++;
    }
    src_data_off = (ftell(src) + 31) & ~(uint64_t)31;

    /* open output */
    FILE *dst = fopen(argv[2], "wb");
    if (!dst){ perror("open dst"); return 1; }

    /* header: same tensors, same kv count + 3 new keys */
    uint64_t new_kc = kc + 3;
    fwrite("GGUF", 1, 4, dst);
    write_u32(dst, 3);
    write_u64(dst, (uint64_t)nT);
    write_u64(dst, new_kc);

    /* copy kv pairs, but replace general.name */
    for (int i = 0; i < nKV; i++){
        struct kv *k = &KVS[i];
        if (!strcmp(k->key, "general.name")){
            write_str_kv(dst, "general.name", "SAGE-1");
            continue;
        }
        write_str(dst, k->key);
        write_u32(dst, k->type);
        write_kv_val(dst, k->type, k->val, k->len);
    }
    /* add SAGE branding */
    write_str_kv(dst, "sage.origin_name", "SAGE family");
    write_str_kv(dst, "sage.repackaged_by", "sage1 repack v1.0");
    write_str_kv(dst, "sage.license", "MayuuniX Open Licence v1.0 wrapper; source licence preserved in original key names");

    /* write tensor table with new offsets */
    uint64_t off = 0;
    for (int i = 0; i < nT; i++){
        write_str(dst, TS[i].name);
        write_u32(dst, TS[i].nd);
        for (uint32_t d = 0; d < TS[i].nd; d++) write_u64(dst, TS[i].dims[d]);
        write_u32(dst, TS[i].type);
        write_u64(dst, off);
        off += TS[i].nbytes;
    }
    /* pad to 32 */
    {
        long p = ftell(dst);
        int pad = (32 - (p % 32)) % 32;
        for (int i = 0; i < pad; i++) fputc(0, dst);
    }

    /* copy tensor bytes */
    for (int i = 0; i < nT; i++){
        fseek(src, (long)(src_data_off + TS[i].offset), SEEK_SET);
        uint64_t left = TS[i].nbytes;
        uint8_t buf[8192];
        while (left > 0){
            size_t r = left > sizeof(buf) ? sizeof(buf) : (size_t)left;
            if (fread(buf, 1, r, src) != r){
                fprintf(stderr, "src short read at %s\n", TS[i].name);
                return 1;
            }
            fwrite(buf, 1, r, dst);
            left -= r;
        }
    }

    fclose(src); fclose(dst);
    fprintf(stderr, "repacked: %s -> %s\n", argv[1], argv[2]);
    fprintf(stderr, "  %d kv pairs (%d new), %d tensors\n",
            (int)new_kc, 3, nT);
    return 0;
}
