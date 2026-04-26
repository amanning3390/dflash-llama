# dflash-llama architecture plan

## Objective

Adapt DFlash, a block-diffusion draft-model speculative decoder, to run inside or alongside llama.cpp so DFlash speculation can be used with GGUF target models.

The v1 deliverable is a standalone repository that:

- converts DFlash draft checkpoints to GGUF
- loads a target GGUF with llama.cpp
- loads a DFlash draft GGUF
- captures selected target hidden states
- drafts candidate blocks
- verifies those blocks with the target model
- preserves exact target-model output under greedy decoding

## DFlash model assumptions

DFlash uses a small Qwen3-flavored transformer draft model. Each draft step receives:

- a noise embedding block: last accepted token followed by mask tokens
- selected hidden states from target-model layers
- target-model token embeddings and output head, either linked from the target model or bundled into the draft GGUF

The upstream algorithm assumes:

- target and draft tokenizer compatibility
- access to selected target layer hidden states
- target token embedding reuse
- target output head reuse
- a fixed block size per DFlash checkpoint
- a mask token id stored with the draft configuration

## llama.cpp integration points

### Target model

The target model remains a standard llama.cpp model loaded from GGUF. It owns:

- tokenizer
- embeddings
- output head
- KV cache
- sampling and verification logits

### Draft model

The DFlash draft model should be represented as a separate GGUF architecture named `dflash`.

The draft model owns:

- DFlash projection and normalization tensors
- DFlash transformer block tensors
- DFlash configuration metadata
- optional bundled embeddings and output head for debug/self-contained mode

### Hidden-state capture

The hardest integration point is extracting intermediate target hidden states.

The recommended phased strategy:

1. Use llama.cpp graph evaluation callbacks to capture tensors corresponding to selected layer outputs.
2. Build a generic auxiliary-layer API for llama.cpp as an upstreamable follow-up.
3. Replace callback capture with the upstreamed API once available.

The callback path avoids starting with a hard fork and allows early experimentation against multiple in-tree target architectures.

## Recommended design

Use a hybrid standalone plus upstream path:

- keep this repository independent
- pin llama.cpp as a submodule
- build a small C++ DFlash library on top of llama.cpp and ggml
- keep patches isolated under `patches/`
- upstream generic pieces incrementally

## Data flow

For each generation step:

1. Decode accepted tokens with the target llama.cpp context.
2. Capture selected target hidden states.
3. Build the DFlash input block: `[last_token, MASK, ..., MASK]`.
4. Run the DFlash draft graph over the block and captured hidden state.
5. Convert DFlash logits to candidate tokens.
6. Verify `[last_token, draft_1, ..., draft_n]` with the target model.
7. Accept the longest matching prefix.
8. Add the target bonus token when available.
9. Roll back target and draft KV state for unaccepted candidates.
10. Repeat until stop token or token budget.

## Module boundaries

### Public C API

```c
struct llama_dflash;

struct llama_dflash * llama_dflash_init(
    struct llama_context * ctx_tgt,
    const char * path_draft_gguf,
    const struct llama_dflash_params * params);

void llama_dflash_free(struct llama_dflash *);

int llama_dflash_attach(struct llama_dflash *);

int32_t llama_dflash_draft(
    struct llama_dflash *,
    llama_token id_last,
    llama_pos n_past,
    int32_t n_max,
    llama_token * out);

void llama_dflash_rollback(struct llama_dflash *, int n_rollback);

const struct llama_dflash_stats * llama_dflash_get_stats(
    const struct llama_dflash *);
```

### Internal modules

- `dflash-config`: GGUF metadata, hparams, validation
- `dflash-model`: draft tensor loading and optional embedding/output-head rebinding
- `dflash-graph`: ggml graph builder for DFlash blocks
- `dflash-capture`: target hidden-state capture
- `dflash-context`: draft KV cache and scratch buffers
- `dflash-verify`: candidate generation, verification, acceptance, rollback

## Build strategy

- CMake is canonical.
- llama.cpp is planned as `third_party/llama.cpp`.
- Build outputs:
  - static `dflash` library
  - `llama-dflash-cli`
  - `llama-dflash-bench`
  - optional `llama-dflash-server`
- Backends are inherited from llama.cpp: CPU, CUDA, Metal, HIP, Vulkan, BLAS, SYCL.
- Python tooling uses `pyproject.toml`.

## Compatibility model

The long-term aspiration is broad GGUF target support, but DFlash drafts are still trained per target family. Therefore the compatibility contract should be:

- any GGUF target model supported by llama.cpp
- plus a compatible DFlash draft checkpoint trained for that target family
- matching tokenizer/vocab
- matching target hidden size
- compatible target layer count and selected layer ids
- compatible target architecture metadata

## Key risks

- Hidden-state capture may require llama.cpp upstream API changes.
- Quantization drift can reduce acceptance rate even when output correctness is preserved.
- Multi-sequence capture and rollback require careful sequence/position bookkeeping.
- Some target architectures may label intermediate graph tensors differently.
- DFlash training recipes and checkpoints may remain limited.

## Definition of done for v1

- converter produces valid DFlash GGUF files
- end-to-end CLI runs target GGUF plus DFlash GGUF
- greedy output matches llama.cpp target-only output
- acceptance metrics are close to upstream DFlash reference
- benchmark report compares against target-only llama.cpp and existing speculative modes

