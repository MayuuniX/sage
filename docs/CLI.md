# CLI Reference

## Usage
sage11 <model.gguf> --text "<prompt>" <n_tokens>

sage11 <model.gguf> <tok1> <tok2> <tok3> ...

## Flags
--text "<prompt>"    text mode. tokenize, run, generate.
                     prompt is a quoted string.
                     n_tokens is the count to generate.

<n_tokens>           number of tokens to generate (1..200)

## Examples

# Text prompt, 20 tokens
sage11 model.gguf --text "Once upon a time" 20

# Token IDs directly (no tokenizer)
sage11 model.gguf 1 2 3 4 5

# Show top-5 candidates for the last prompt token
sage11 model.gguf 1 2 3 4 5    (prints top-5 first)

## Output format
model:  path
layers: N  embd: N  heads: N  kv: N
ff:     N  ctx: N  vocab: N  eps: N

model loaded. running forward pass...
vocab:  N tokens loaded

prompt:  "..."
tokens:  N N N ...

running prompt through model...
generating N tokens:

PROMPT:  <text with continuation>

full generated text:
   <complete text>

done.

## Exit codes
0   success
1   bad args, missing file, cannot load, no vocab
2   model too big for RAM budget

## Environment
HOME   used for default paths in launcher
