# DFlash GGUF layout

This document proposes a GGUF metadata and tensor layout for DFlash draft models.

## Metadata

```text
general.architecture = "dflash"

dflash.block_size:uint32
dflash.mask_token_id:uint32
dflash.target_layer_ids:[uint32]
dflash.target_arch:string
dflash.target_hidden_size:uint32
dflash.target_block_count:uint32
dflash.bundle_embeddings:bool
```

## Standard model hparams

Use DFlash-prefixed variants of common architecture metadata:

```text
dflash.block_count:uint32
dflash.embedding_length:uint32
dflash.feed_forward_length:uint32
dflash.attention.head_count:uint32
dflash.attention.head_count_kv:uint32
dflash.attention.layer_norm_rms_epsilon:float32
dflash.rope.dimension_count:uint32
dflash.context_length:uint32
dflash.vocab_size:uint32
```

## Required DFlash tensors

```text
dflash.fc.weight              [K * target_hidden_size, dflash_embedding_length]
dflash.hidden_norm.weight     [dflash_embedding_length]
output_norm.weight            [dflash_embedding_length]
```

For each block:

```text
blk.{i}.attn_norm.weight
blk.{i}.attn_q.weight
blk.{i}.attn_q_norm.weight
blk.{i}.attn_k.weight
blk.{i}.attn_k_norm.weight
blk.{i}.attn_v.weight
blk.{i}.attn_output.weight
blk.{i}.ffn_norm.weight
blk.{i}.ffn_gate.weight
blk.{i}.ffn_up.weight
blk.{i}.ffn_down.weight
```

## Optional bundled tensors

When `dflash.bundle_embeddings = true`:

```text
tok_embd.weight
output.weight
```

The default should be linked-draft mode, where the runtime reuses the target model's token embeddings and output head.

## Validation

At attach time, the runtime should validate:

- target tokenizer/vocab compatibility
- target architecture metadata
- target hidden size
- target layer count
- selected target layer ids are in range
- draft context length and block size are supported
- embedding/output-head source is available

