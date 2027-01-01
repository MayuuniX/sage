# Architecture

## Layers

    CLI          main() — parses args, drives the loop
    Tokenizer    encode_text / decode_tokens
    Sampler      sample_argmax
    Model        forward() — full pipeline
    Layer        transformer_layer() × n_layer
    Attention    attention() with KV cache
    FFN          ffn() with SwiGLU
    Norm         rmsnorm_f()
    RoPE         rope_inplace()
    Matmul       matvec() — scalar
    Dequant      dq_q4K, dq_q5_0, dq_q6K, dq_q8_0
    Loader       load_tensor, load_model
    Reader       rd_u32, rd_u64, rd_str, skip_value

## Data flow

    GGUF file
        ↓ open, read header
    Tensor table (name, dims, type, offset)
        ↓ load_tensor(name)
    float[] in RAM, mlock'd
        ↓
    forward(token, pos)
        ↓ embed
        ↓ for each layer:
           rmsnorm → attention → residual
           rmsnorm → ffn → residual
        ↓ final norm
        ↓ matvec(out_w)
        ↓ logits[vocab]
    sample_argmax → next token
        ↓ decode_tokens
    text

## Memory layout

Per-token activation: n_embd floats
Per-layer KV cache: n_ctx * n_kv_head * head_dim floats × 2
Model weights: entire file, decompressed to float in RAM

## Key numbers (TinyLLama-5M)
n_layer 8 | n_embd 64 | n_head 16 | n_kv 16
n_ff 256  | n_ctx 2048 | vocab 32000 | eps 1e-6

## Design decisions

1. Scalar matvec — no SIMD yet. Correct first, fast later.
2. Full float in RAM — dequant once at load.
3. KV cache per layer — attention sees pos 0..current.
4. Greedy sampler — highest logit always. Deterministic.
5. SentencePiece tokens — vocab loaded from GGUF.

## MayuuniX Portability Status
✅ **AppImage (Universal Linux)**: Source may or may not be available, but binary runs on any Linux distro. Also available as .deb.
