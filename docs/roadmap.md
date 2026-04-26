# Roadmap

## M0: Scaffold and converter

- Create repository scaffold.
- Define DFlash GGUF metadata and tensor naming.
- Implement `python -m dflash_llama.convert`.
- Validate converted files with GGUF tooling.
- Add round-trip tensor tests.

## M1: C++ DFlash loader and graph

- Load DFlash GGUF metadata and tensors.
- Implement draft graph with bundled embeddings first.
- Match upstream DFlash reference numerically on CPU fp32/fp16.
- Add graph-shape unit tests.

## M2: Target hidden-state capture

- Implement eval-callback capture against selected target layers.
- Capture and store layer outputs by sequence and position.
- Validate captured tensors against reference forward passes.

## M3: End-to-end CLI

- Build `llama-dflash-cli`.
- Implement prompt, draft, verify, accept, bonus-token, rollback loop.
- Use `llama_memory_seq_rm` or equivalent target-cache rollback.
- Validate greedy exactness against target-only llama.cpp.

## M4: Benchmarks and quality

- Port upstream DFlash benchmark workflow.
- Measure target-only, existing llama.cpp speculative modes, and DFlash.
- Track prompt tokens/sec, generated tokens/sec, acceptance length, TTFT, RSS, and VRAM.
- Sweep block size, quantization, and temperature.

## M5: llama.cpp speculative integration

- Add `COMMON_SPECULATIVE_TYPE_DFLASH`.
- Wire into common speculative state.
- Add CLI/server flags for DFlash speculation.
- Validate multi-sequence operation.

## M6: Multi-architecture support

- Expand from Qwen3-family targets to Llama-family, MoE, and other in-tree llama.cpp architectures with trained DFlash drafts.
- Document per-target compatibility.
- Add nightly benchmark matrix.

## M7: Upstreaming

- Submit generic auxiliary-layer capture RFC/PR.
- Submit DFlash architecture support PR.
- Submit common speculative integration PR.
- Submit simple example PR.

