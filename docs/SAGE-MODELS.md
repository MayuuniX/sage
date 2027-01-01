# SAGE MODEL FAMILY

Every model in the SAGE ecosystem gets a name in this shape:

    SAGE-<kind>-<size>

Where <kind> is one of the seven types below, and <size> is
the parameter count (5M, 100M, 500M, 1B).

## The seven kinds

### SAGE-embed-N
Embedding models. Turn text into vectors. No generation.
Use: search, similarity, RECALL integration.
Today: SAGE-embed-mini = all-MiniLM-L6-v2 (22M)

### SAGE-base-N
Raw pretrained. Continues text. No chat template.
Use: story continuation, code completion, fine-tune base.
Today: SAGE-base-5M = TinyLLama-v0.1-5M

### SAGE-chat-N
Finetuned on conversation. Answers. Has chat template.
Use: back-and-forth questions.
Today: SAGE-chat-500M = Qwen2.5-Coder-0.5B-Instruct (works in llamafile, SAGE support pending)

### SAGE-instruct-N
Chat with instruction emphasis. Often interchangeable with chat.
Use: "write X", "summarise Y".
Today: none yet.

### SAGE-reason-N
Chat trained to think in  thinking blocks first.
Use: maths, logic, chains of thought.
Today: none yet — both downloads were incomplete.

### SAGE-vision-N
Base or chat + image encoder (separate mmproj file).
Not supported by SAGE. Not on disk.

### SAGE-voice-N
Speech-to-text or text-to-speech. Different pipeline.
Not supported by SAGE. Not on disk.

### SAGE-multi-N
Vision + voice + chat combined.
Not supported. Not on disk.

## Naming rules

1. One kind per model. If a model is both chat and reason,
   call it SAGE-reason (the stronger claim wins).
2. Size in short form: 5M, 100M, 500M, 1B, 3B.
3. No vendor name in the SAGE name. Vendor stays in the
   source attribution keys inside the GGUF.
4. Version number never in the filename. Fossil tags track
   versions.

## Attribution — non-negotiable

Every repackaged model keeps its original:
  general.author
  general.url
  general.source.url
  general.source.huggingface.repository
  general.license

Those keys are never modified by repack. Credit is the price
of using someone else's weights.

## What a SAGE model is allowed to be

- A repackaged open model, credit kept.
- A model trained by the SAGE project (none yet).
- A fine-tune of an open model, licence respected.

## What a SAGE model is never

- A closed model renamed.
- A model with its author removed.
- A model claimed as SAGE's own without proof.

## The roadmap

SAGE-embed-22M     available now
SAGE-base-5M       available now
SAGE-chat-500M     pending SAGE Qwen2 forward pass
SAGE-reason-500M   pending a complete download
SAGE-base-100M     Falcon-H1 (hybrid SSM, needs real work)
SAGE-vision        not planned for v1.x
SAGE-voice         not planned for v1.x
