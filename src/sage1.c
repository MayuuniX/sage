/* SPDX-License-Identifier: MXFDL-1.0 */
/* sage1.c — write a minimal GGUF v3 file. SAGE-1 test model. */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static void w_u32(FILE *f, uint32_t v){ fwrite(&v,4,1,f); }
static void w_u64(FILE *f, uint64_t v){ fwrite(&v,8,1,f); }
static void w_f32(FILE *f, float    v){ fwrite(&v,4,1,f); }
static void w_str(FILE *f, const char *s){
    uint64_t n = strlen(s);
    fwrite(&n, 8, 1, f);
    fwrite(s, 1, n, f);
}
static void w_pad(FILE *f, uint64_t align){
    long p = ftell(f);
    long pad = (align - (p % align)) % align;
    for (long i=0;i<pad;i++) fputc(0,f);
}

/* type codes */
#define T_U32 4
#define T_I32 5
#define T_F32 6
#define T_STR 8
#define T_ARR 9

static void kv_u32(FILE *f, const char *k, uint32_t v){
    w_str(f,k); w_u32(f,T_U32); w_u32(f,v);
}
static void kv_f32(FILE *f, const char *k, float v){
    w_str(f,k); w_u32(f,T_F32); w_f32(f,v);
}
static void kv_str(FILE *f, const char *k, const char *v){
    w_str(f,k); w_u32(f,T_STR); w_str(f,v);
}
static void kv_str_arr(FILE *f, const char *k, char **arr, int n){
    w_str(f,k); w_u32(f,T_ARR);
    w_u32(f,T_STR); w_u64(f,(uint64_t)n);
    for (int i=0;i<n;i++) w_str(f, arr[i]);
}
static void kv_f32_arr(FILE *f, const char *k, float *arr, int n){
    w_str(f,k); w_u32(f,T_ARR);
    w_u32(f,T_F32); w_u64(f,(uint64_t)n);
    for (int i=0;i<n;i++) w_f32(f, arr[i]);
}
static void kv_i32_arr(FILE *f, const char *k, int32_t *arr, int n){
    w_str(f,k); w_u32(f,T_ARR);
    w_u32(f,T_I32); w_u64(f,(uint64_t)n);
    for (int i=0;i<n;i++) fwrite(&arr[i], 4, 1, f);
}

struct tensor { const char *name; uint32_t nd; uint64_t d[4]; float *data; };

static float *make_tensor(int n_in, int n_out){
    float *d = calloc((size_t)n_in * n_out, sizeof(float));
    for (int i = 0; i < n_in * n_out; i++)
        d[i] = ((i * 13 % 7) - 3) * 0.02f;
    return d;
}
static float *make_ones(int n){
    float *d = malloc(n * sizeof(float));
    for (int i = 0; i < n; i++) d[i] = 1.0f;
    return d;
}

int main(int argc, char **argv){
    const char *path = (argc > 1) ? argv[1] : "sage-1-test.gguf";
    FILE *f = fopen(path, "wb");
    if (!f){ perror("fopen"); return 1; }

    int EMB = 16, FF = 32, VOCAB = 3, HEADS = 1, KV = 1, CTX = 32;

    /* tensor data */
    struct tensor T[16];
    int nT = 0;
    #define ADD(nm, i, o, ones) do { T[nT].name = nm; T[nT].nd = 2; \
        T[nT].d[0]=i; T[nT].d[1]=o; \
        T[nT].data = ones ? make_ones(i) : make_tensor(i,o); nT++; } while(0)
    #define ADD1(nm, n, ones) do { T[nT].name = nm; T[nT].nd = 1; \
        T[nT].d[0]=n; T[nT].d[1]=1; \
        T[nT].data = ones ? make_ones(n) : make_tensor(n,1); nT++; } while(0)

    ADD("token_embd.weight",    EMB, VOCAB, 0);
    ADD1("output_norm.weight",  EMB, 1);
    ADD("output.weight",        EMB, VOCAB, 0);
    ADD1("blk.0.attn_norm.weight", EMB, 1);
    ADD("blk.0.attn_q.weight",  EMB, EMB, 0);
    ADD("blk.0.attn_k.weight",  EMB, EMB, 0);
    ADD("blk.0.attn_v.weight",  EMB, EMB, 0);
    ADD("blk.0.attn_output.weight", EMB, EMB, 0);
    ADD1("blk.0.ffn_norm.weight", EMB, 1);
    ADD("blk.0.ffn_gate.weight", EMB, FF, 0);
    ADD("blk.0.ffn_up.weight",   EMB, FF, 0);
    ADD("blk.0.ffn_down.weight", FF, EMB, 0);

    /* header */
    fwrite("GGUF", 1, 4, f);
    w_u32(f, 3);            /* version */
    w_u64(f, nT);           /* tensor count */
    w_u64(f, 15);           /* kv count */

    /* metadata */
    kv_str(f, "general.architecture", "llama");
    kv_str(f, "general.name", "SAGE-1");
    kv_u32(f, "llama.block_count", 1);
    kv_u32(f, "llama.context_length", CTX);
    kv_u32(f, "llama.embedding_length", EMB);
    kv_u32(f, "llama.feed_forward_length", FF);
    kv_u32(f, "llama.attention.head_count", HEADS);
    kv_u32(f, "llama.attention.head_count_kv", KV);
    kv_u32(f, "llama.rope.dimension_count", EMB);
    kv_f32(f, "llama.attention.layer_norm_rms_epsilon", 1e-5f);
    kv_f32(f, "llama.rope.freq_base", 10000.0f);
    kv_str(f, "tokenizer.ggml.model", "llama");

    char *toks[3] = { "<unk>", "<s>", "</s>" };
    kv_str_arr(f, "tokenizer.ggml.tokens", toks, 3);
    float scores[3] = {0,0,0};
    kv_f32_arr(f, "tokenizer.ggml.scores", scores, 3);
    int32_t ttypes[3] = {2,3,3};
    kv_i32_arr(f, "tokenizer.ggml.token_type", ttypes, 3);

    /* tensor offsets */
    uint64_t offsets[16];
    uint64_t off = 0;
    for (int i = 0; i < nT; i++){
        offsets[i] = off;
        off += (uint64_t)T[i].d[0] * T[i].d[1] * 4;
    }

    /* tensor info */
    for (int i = 0; i < nT; i++){
        w_str(f, T[i].name);
        w_u32(f, T[i].nd);
        w_u64(f, T[i].d[0]);
        if (T[i].nd > 1) w_u64(f, T[i].d[1]);
        w_u32(f, 0);      /* GGUF tensor type: 0 = F32 */
        w_u64(f, offsets[i]);
    }
    w_pad(f, 32);

    /* tensor data */
    for (int i = 0; i < nT; i++){
        fwrite(T[i].data, 4, T[i].d[0] * T[i].d[1], f);
    }

    fclose(f);
    printf("wrote %s\n", path);
    printf("  %d tensors, F32, vocab %d, embd %d, ff %d\n", nT, VOCAB, EMB, FF);
    return 0;
}
