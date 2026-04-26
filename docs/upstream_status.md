# llama.cpp upstream status

This file tracks proposed upstream work for llama.cpp.

## PR 1: DFlash GGUF architecture

Status: not started

Scope:

- add `LLM_ARCH_DFLASH`
- add DFlash tensor names and metadata keys
- add DFlash graph builder
- add converter support if accepted upstream

## PR 2: Auxiliary layer capture API

Status: not started

Scope:

- expose selected intermediate layer outputs from a target context
- support multiple selected layers
- support sequence/position-aware retrieval
- avoid relying on graph tensor labels from eval callbacks

## PR 3: Speculative decoding integration

Status: not started

Scope:

- add `COMMON_SPECULATIVE_TYPE_DFLASH`
- add DFlash speculative state
- wire CLI/server arguments
- support target verification and cache rollback

## PR 4: Example

Status: not started

Scope:

- add a minimal `dflash-simple` example
- document target GGUF plus DFlash GGUF usage
- include acceptance and exactness checks

