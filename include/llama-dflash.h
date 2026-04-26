#pragma once

// Public C API sketch for dflash-llama.
// This header is a placeholder until the implementation begins.

#ifdef __cplusplus
extern "C" {
#endif

struct llama_context;

struct llama_dflash;

struct llama_dflash_params {
    int block_size;
    int mask_token_id;
    int n_target_layers;
    const int * target_layer_ids;
};

struct llama_dflash_stats {
    long long n_drafted;
    long long n_accepted;
    double mean_acceptance_length;
};

struct llama_dflash * llama_dflash_init(
    struct llama_context * ctx_tgt,
    const char * path_draft_gguf,
    const struct llama_dflash_params * params);

void llama_dflash_free(struct llama_dflash * dflash);

int llama_dflash_attach(struct llama_dflash * dflash);

int llama_dflash_draft(
    struct llama_dflash * dflash,
    int id_last,
    int n_past,
    int n_max,
    int * out_tokens);

void llama_dflash_rollback(struct llama_dflash * dflash, int n_rollback);

const struct llama_dflash_stats * llama_dflash_get_stats(
    const struct llama_dflash * dflash);

#ifdef __cplusplus
}
#endif

