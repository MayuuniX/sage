# FAQ

**What is SAGE?**
A GGUF reader and inference engine. Reads model files,
runs them, prints text. From scratch in C.

**Is it an LLM?**
No. It is an engine that runs other people's LLMs.
Same role as llama.cpp or Ollama.

**What hardware does it need?**
Minimum: any x86-64 with SSE4.2. Tested on i3-380M
(no AVX). Runs on 3.7 GB RAM.

**What models can it run?**
Any GGUF v3 file whose tensor types are all supported.
See FORMATS.md for the current type list.

**Why is the output repetitive?**
Greedy sampling. Always picks the highest-probability
next token. Fix is coming in v1.1 (temperature + top-k).

**Can I train with it?**
No. SAGE is inference only. Training is a different project.

**Does it phone home?**
Never. No network code. Not even a socket. Not in the code.

**Why 700 MB budget?**
Leaves ~2 GB for the OS and XFCE while running a model.
Editable at the top of sage11.c.

**Why is the binary so small?**
No dependencies. libc + libm. Every function is written
for the one job it does.

**Why no GPU?**
No GPU on the target machine. Also: a fair answer is that
SAGE is meant to show the CPU path clearly.

**How do I know it is working correctly?**
Run the same prompt twice. Output is deterministic
(same prompt → same text) because sampling is greedy.

**Where is the source?**
`sage11.c`. ~700 lines. Readable in one sitting.

**Can I use it in my own project?**
Yes. MayuuniX Open Licence v1.0. See LICENSE.
