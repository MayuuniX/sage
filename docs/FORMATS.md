# GGUF Types Supported

GGUF v3 file format. Types decoded by SAGE:

| Code | Name   | Bits/wt | Block  | Block size | Status |
|------|--------|---------|--------|------------|--------|
| 0    | F32    | 32      | -      | -          | ✓      |
| 1    | F16    | 16      | -      | -          | ✓      |
| 6    | Q5_0   | 5       | 32     | 22 bytes   | ✓      |
| 8    | Q8_0   | 8       | 32     | 34 bytes   | ✓      |
| 12   | Q4_K   | 4       | 256    | 144 bytes  | ✓      |
| 14   | Q6_K   | 6       | 256    | 210 bytes  | ✓      |

Not yet supported: Q4_0, Q4_1, Q5_1, Q8_1, Q2_K, Q3_K,
Q5_K, Q8_K, IQ*, BF16, I8, I16, I32, I64, F64.

Files are mixed-type. A "Q4_K_M" file typically contains
Q4_K + Q5_0 + Q6_K + Q8_0 + F32 tensors together. SAGE
dispatches per-tensor by type code.

## Tested files

| Model | Size | Types present | All read? |
|-------|------|---------------|-----------|
| TinyLLama-v0.1-5M-F16 | 10 MB | F16, F32 | yes |
| Falcon-H1-Tiny-100M | 74 MB | Q4_K, Q6_K, F32 | yes |
| Qwen2.5-Coder-0.5B | 397 MB | Q5_0, Q4_K, Q6_K, Q8_0, F32 | yes |
