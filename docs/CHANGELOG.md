# Changelog

All notable changes. Format: [Keep a Changelog].
Versioning: [Semantic Versioning].

## [1.0.0] - 2026-09-16

Full inference. Text in, text out.

### Added
- Tokenizer (SentencePiece encode + decode)
- `--text "prompt" N` mode
- Top-5 candidate print
- Text output streaming

### Changed
- Main rewritten to use tokenizer end-to-end
- Full generated text printed at end

## [1.0-text] - 2026-09-16
- First text output. Token IDs to words.

## [1.0.0-rc1] - 2026-09-16
- Full forward pass. Attention + FFN + residual.
- Greedy sampler. Logits over 32k vocab.

## [0.11.0] - 2026-09-16
- Q6_K decoder added.
- Qwen fully readable.

## [0.10.0] - 2026-09-16
- Q5_0 + Q8_0 decoders added.

## [0.9b.0] - 2026-09-16
- RoPE. Rotary position embedding.
- Length preservation verified exactly.

## [0.9a.0] - 2026-09-16
- RMSnorm. First transformer operation.

## [0.8.0] - 2026-09-16
- Q4_K dequant. 4-bit weights to float.

## [0.7.0] - 2026-09-16
- 700 MB RAM budget. Refuse over budget.

## [0.6.0] - 2026-09-16
- mlock. Model locked in RAM.

## [0.5.0] - 2026-09-16
- Matmul. First real math.

## [0.4.0] - 2026-09-16
- Single tensor load. F32 + F16.

## [0.3.0] - 2026-09-16
- Tensor list. Name, type, shape, offset.

## [0.2.0] - 2026-09-16
- Metadata key/value block parsed.

## [0.1.0] - 2026-09-16
- GGUF header. Magic, version, counts.
