# Contributing

## Who can contribute
Anyone. No CLA. No corporate sign-off. Fork freely.

## The rules
1. Read the code first. All ~700 lines.
2. Keep the stack. libc + libm only.
3. No new dependencies. Ever.
4. Match the style: verb_noun functions, no malloc chains.
5. Test on the target: i3-380M, no AVX, 3.7 GB RAM.
6. If it does not run on the Dell, it does not merge.

## What is welcome
- New quant type decoders (see FORMATS.md for gaps)
- SIMD matmul behind a runtime CPU check
- Multi-thread support (pthread optional)
- Bug fixes with test cases
- Documentation improvements

## What is not welcome
- Framework additions (no BLAS, no OpenMP required, no CUDA)
- Network features
- GUI that is not behind the [SHIM] boundary
- "Smart" features: no auto-prompt, no auto-tune, no chat

## How to submit
1. Fork the repo
2. Make a branch
3. Write code + test on real GGUF files
4. Update CHANGELOG.md
5. Commit with a clear message
6. Send a diff or a fossil bundle

## Style guide
- C11
- 4-space indent
- No tabs
- 100-column soft limit
- Braces on same line as `if` / `for` / `while`
- One blank line between functions
- Comments explain why, not what
