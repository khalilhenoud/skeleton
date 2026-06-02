/**
 * @file skeleton_asset.h
 * @author khalilhenoud@gmail.com
 * @brief
 * @version 0.1
 * @date 2026-04-22
 *
 * @copyright Copyright (c) 2026
 *
 */
#ifndef SKELETON_ASSET_H
#define SKELETON_ASSET_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <skeleton/internal/module.h>
#include <library/asset/types.h>
#include <library/containers/cvector.h>
#include <library/string/cstring.h>
#include <math/matrix4f.h>


////////////////////////////////////////////////////////////////////////////////
//| skeleton_asset_t, '*' = skeleton_asset
//|=============================================================================
//| OPERATION                   | SUPPORTED
//|=============================================================================
//|    *_def                    | YES
//|    *_is_def                 | YES
//|    *_replicate              |
//|    *_fullswap               |
//|    *_serialize              | YES
//|    *_deserialize            | YES
//|    *_hash                   |
//|    *_is_equal               |
//|    *_type_size              | YES
//|    *_type_alignment         |
//|    *_type_id_count          |
//|    *_type_ids               |
//|    *_owns_alloc             | YES
//|    *_get_alloc              | YES
//|    *_cleanup                | YES
//|    *_get_dir                | YES
//|    *_get_loader             | YES
//|    *_get_deloader           | YES
//|    *_type_asset_count       | YES
//|    *_type_get_assets        | YES
//|    *_is_asset_type          | YES
////////////////////////////////////////////////////////////////////////////////

typedef struct allocator_t allocator_t;
typedef struct binary_stream_t binary_stream_t;

typedef
struct skeleton_node_t {
  cstring_t name;               // corresponds to a bone, unless it is a helper
  matrix4f transform;
  cvector_t children;           // uint32_t, index into skeleton_t
  uint32_t bone_index;          // uint32_t max means it is invalid
} skeleton_node_t;

typedef
struct skeleton_asset_t {
  cvector_t nodes;              // skeleton_node_t
} skeleton_asset_t;

SKELETON_API
void
skeleton_asset_def(void *ptr);

SKELETON_API
uint32_t
skeleton_asset_is_def(const void *ptr);

SKELETON_API
void
skeleton_asset_serialize(
  const void *src,
  binary_stream_t *stream);

SKELETON_API
void
skeleton_asset_deserialize(
  void *dst,
  const allocator_t *allocator,
  binary_stream_t* stream);

SKELETON_API
size_t
skeleton_asset_type_size(void);

SKELETON_API
uint32_t
skeleton_asset_owns_alloc(void);

SKELETON_API
const allocator_t *
skeleton_asset_get_alloc(const void *ptr);

SKELETON_API
void
skeleton_asset_cleanup(
  void *ptr,
  const allocator_t *allocator);

SKELETON_API
const char *
skeleton_asset_get_dir(void);

SKELETON_API
loader_t
skeleton_asset_get_loader(void);

SKELETON_API
deloader_t
skeleton_asset_get_deloader(void);

SKELETON_API
uint32_t
skeleton_asset_type_asset_count(const void *src);

SKELETON_API
void
skeleton_asset_type_get_assets(const void *src, const asset_ref_t *refs[]);

SKELETON_API
uint32_t
skeleton_asset_is_asset_type(void);

#ifdef __cplusplus
}
#endif

#endif