# Usage Examples

## Generate from a text prompt
sage11 ~/Downloads/TinyLLama-v0.1-5M-F16.gguf \
       --text "Once upon a time" 20

Output:
Once upon a time, a little girl named Lily went to
the park with her mom.

## Generate from a story opening
sage11 ~/Downloads/TinyLLama-v0.1-5M-F16.gguf \
       --text "The boy and the girl" 25

Output:
The boy and the girl were playing with their toys
and having fun.
The boy was so sad and he wanted to

## Look at top-5 candidates for a token sequence
sage11 ~/Downloads/TinyLLama-v0.1-5M-F16.gguf 1 2 3 4 5

Output:
after token 5, top-5 next-token candidates:
  token 291     score 11.8940
  token 393     score  9.3728
  token 31843   score  7.9655
  token 602     score  7.6015
  token 31876   score  7.5327

## Using the launcher
~/SAGE/sage-launcher.sh

Prompts for model, prompt text, and token count.
Waits for Enter before closing.

## Run a bigger model (Qwen 0.5B)
sage11 ~/Downloads/Qwen2.5-Coder-0.5B-Instruct-Q4_K_M.gguf \
       --text "def fibonacci(n):" 40

Slower (~1 tok/s) but correct.
