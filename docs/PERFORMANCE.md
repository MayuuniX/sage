# Performance

## Target hardware
Dell Inspiron One 2310
Intel i3-380M @ 2.53 GHz, 2 cores / 4 threads
No AVX. SSE4.2 only.
3.7 GB RAM (2.7 GB free typical).
MX Linux 25 / Debian 13 / SysVinit.

## Throughput (measured)

| Model | Params | Quant | Size | tok/s |
|-------|--------|-------|------|-------|
| TinyLLama-5M | 5M | F16 | 10 MB | ~40 |
| Falcon H1-Tiny | 100M | Q4_K_M | 74 MB | ~5 |
| Qwen2.5-Coder | 0.5B | Q4_K_M | 397 MB | <1 |

Numbers are scalar matvec. No SIMD yet.

## Memory
Model fully loaded + dequantized to float in RAM.
TinyLLama-5M:   ~40 MB
Falcon-100M:    ~300 MB
Qwen-0.5B:      ~2 GB (near ceiling)

700 MB hard budget. Files larger than budget refused.

## Cold start
Open + parse header: <100 ms
Load + dequant TinyLLama: ~500 ms
Load + dequant Falcon-100M: ~3 s
First token out: after full load.

## Future speedups
- SSE4.2 SIMD matvec: 4x expected
- 4-thread matmul: 2-3x expected
- Q8_0 KV cache: halves memory, minor speed gain
- Batch prompt: process N tokens in parallel
