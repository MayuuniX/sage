# SAGE

GGUF reader + inference engine. From scratch. C11. libc + libm.

## Quick start
gcc -O2 -Wall -o sage11 sage11.c -lm
./sage11 model.gguf --text "Once upon a time" 20

## What it does
- Reads GGUF v3
- Types: F32, F16, Q4_K, Q5_0, Q6_K, Q8_0
- mlock model in RAM (700 MB budget)
- Llama Transformer forward pass
- SentencePiece tokenizer
- Prints generated text

## What it does not
- No chat, no memory, no tools
- No GPU
- No training

## Docs
ARCHITECTURE.md, CLI.md, FORMATS.md, PERFORMANCE.md
CHANGELOG.md, ROADMAP.md, FAQ.md, SECURITY.md, CONTRIBUTING.md

## Build
gcc -O2 -Wall -Wextra -o sage11 sage11.c -lm

## Install
sudo dpkg -i sage_1.0.0-1_amd64.deb

## Creator
Mayuuej (Mayuu) — mayuujay@gmail.com
MX Linux 25 / Debian 13 / Dell Inspiron One 2310 / i3-380M

## Licence
MayuuniX Free Development Licence v1.0 (MXFDL) — South Africa.
No telemetry. No military. No Big Tech (>$10B).
