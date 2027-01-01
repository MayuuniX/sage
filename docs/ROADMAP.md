# Roadmap

## v1.1 — Sampler
Temperature, top-k, top-p, repeat penalty.
Stops greedy loops. Varied output.

## v1.2 — Performance
- SSE4.2 SIMD matvec (4x)
- 4-thread matmul across cores
- KV cache in Q8_0

## v1.3 — Multi-head refinement
Grouped-query attention support.
Larger Llama (1B+) with GQA.

## v1.4 — X11 face
Native window, same engine.
Text box in, text area out.
Same [SHIM] as DEVICES, YuuGauger.

## v1.5 — Extended formats
Q4_0, Q4_1, Q5_1, Q8_1, Q2_K, Q3_K, Q5_K, Q8_K.
BF16. IQ* series.

## v2.0 — Own model format
`.sage` container. Same math.
Smaller header. MayuuniX-shaped.

## Not planned
- Training from scratch
- GPU acceleration
- Cloud inference
- Chat interface
- Tool calling
