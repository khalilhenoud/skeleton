/**
 * @file skeleton_asset.c
 * @author khalilhenoud@gmail.com
 * @brief
 * @version 0.1
 * @date 2026-04-22
 *
 * @copyright Copyright (c) 2026
 *
 */
#include <assert.h>
#include <string.h>
#include <skeleton/skeleton_asset.h>
#include <library/allocator/allocator.h>
#include <library/asset/asset_ref.h>
#include <library/core/core.h>
#include <library/type_registry/type_registry.h>


void
skeleton_asset_def(void *ptr)
{
  assert(ptr);

  {
    skeleton_asset_t *skeleton = (skeleton_asset_t *)ptr;
    memset(skeleton, 0, sizeof(skeleton_asset_t));
  }
}

uint32_t
skeleton_asset_is_def(const void *ptr)
{
  assert(ptr);

  {
    const skeleton_asset_t *skeleton = (const skeleton_asset_t *)ptr;
    skeleton_asset_t def;
    skeleton_asset_def(&def);
    return !memcmp(skeleton, &def, sizeof(skeleton_asset_t));
  }
}

static
void
skeleton_node_serialize(
  const void *src,
  binary_stream_t *stream)
{
  assert(src && stream);

  {
    const skeleton_node_t *node = (const skeleton_node_t *)src;
    cstring_serialize(&node->name, stream);
    binary_stream_write(stream, &node->transform, sizeof(matrix4f));
    binary_stream_write(stream, &node->bone_index, sizeof(uint32_t));
    cvector_serialize(&node->children, stream);
  }
}

void
skeleton_asset_serialize(
  const void *src,
  binary_stream_t *stream)
{
  assert(src && stream);

  {
    const skeleton_asset_t *skeleton = (const skeleton_asset_t *)src;
    cvector_serialize_func(&skeleton->nodes, stream, skeleton_node_serialize);
  }
}

static
void
skeleton_node_deserialize(
  void *dst,
  const allocator_t *allocator,
  binary_stream_t *stream)
{
  assert(dst && allocator && stream);

  {
    size_t s_m4 = sizeof(matrix4f);
    size_t s_u32 = sizeof(uint32_t);
    skeleton_node_t *node = (skeleton_node_t *)dst;
    cstring_def(&node->name);
    cstring_deserialize(&node->name, allocator, stream);
    binary_stream_read(stream, (uint8_t *)&node->transform, s_m4, s_m4);
    binary_stream_read(stream, (uint8_t *)&node->bone_index, s_u32, s_u32);
    cvector_deserialize(&node->children, allocator, stream);
  }
}

void
skeleton_asset_deserialize(
  void *dst,
  const allocator_t *allocator,
  binary_stream_t *stream)
{
  assert(dst && allocator && stream);

  {
    skeleton_asset_t *skeleton = (skeleton_asset_t *)dst;
    cvector_deserialize_func(
      &skeleton->nodes,
      allocator,
      stream,
      skeleton_node_deserialize);
  }
}

size_t
skeleton_asset_type_size(void)
{
  return sizeof(skeleton_asset_t);
}

uint32_t
skeleton_asset_owns_alloc(void)
{
  return 0;
}

const allocator_t *
skeleton_asset_get_alloc(const void *ptr)
{
  return NULL;
}

static
void
skeleton_node_cleanup(
  void *ptr,
  const allocator_t *allocator)
{
  assert(ptr && allocator);

  {
    skeleton_node_t *node = (skeleton_node_t *)ptr;
    cstring_cleanup2(&node->name);
    cvector_cleanup2(&node->children);
    memset(node, 0, sizeof(skeleton_node_t));
  }
}

void
skeleton_asset_cleanup(
  void *ptr,
  const allocator_t *allocator)
{
  assert(ptr && !skeleton_asset_is_def(ptr));
  assert(allocator);

  {
    skeleton_asset_t *skeleton = (skeleton_asset_t *)ptr;
    cvector_cleanup_func(&skeleton->nodes, NULL, skeleton_node_cleanup);
    memset(skeleton, 0, sizeof(skeleton_asset_t));
  }
}

const char *
skeleton_asset_get_dir(void)
{
  static const char *directory = "skeletons";
  return directory;
}

static
void
skeleton_asset_loader(
  void **ptr_addr,
  const asset_ref_t *asset_ref,
  const allocator_t *allocator)
{
  assert(ptr_addr && asset_ref && allocator);
  asset_ref_sanity_check(asset_ref, get_type_id(skeleton_asset_t));

  {
    skeleton_asset_t **ptr = (skeleton_asset_t **)ptr_addr;
    skeleton_asset_t *asset_ptr = NULL;
    binary_stream_t *stream = binary_stream_from_file(
      asset_ref->path.str, allocator);
    *ptr = allocator->mem_alloc(sizeof(skeleton_asset_t));
    asset_ptr = *ptr;
    skeleton_asset_def(asset_ptr);
    skeleton_asset_deserialize(asset_ptr, allocator, stream);
    binary_stream_cleanup(stream);
    allocator->mem_free(stream);
  }
}

static
void
skeleton_asset_deloader(
  void **ptr_addr,
  const asset_ref_t *asset_ref,
  const allocator_t *allocator)
{
  assert(ptr_addr && asset_ref && allocator);
  asset_ref_sanity_check(asset_ref, get_type_id(skeleton_asset_t));

  {
    skeleton_asset_t **ptr = (skeleton_asset_t **)ptr_addr;
    skeleton_asset_t *asset_ptr = *ptr;
    skeleton_asset_cleanup(asset_ptr, allocator);
    allocator->mem_free(asset_ptr);
    *ptr = NULL;
  }
}

loader_t
skeleton_asset_get_loader(void)
{
  return skeleton_asset_loader;
}

deloader_t
skeleton_asset_get_deloader(void)
{
  return skeleton_asset_deloader;
}

uint32_t
skeleton_asset_type_asset_count(const void *src)
{
  assert(src);
  return 0;
}

void
skeleton_asset_type_get_assets(const void *src, const asset_ref_t *refs[])
{
  assert(src);
}

uint32_t
skeleton_asset_is_asset_type(void)
{
  return 1;
}

////////////////////////////////////////////////////////////////////////////////
INITIALIZER(register_skeleton_asset_t)
{
  vtable_t vtable;
  memset(&vtable, 0, sizeof(vtable_t));
  vtable.fn_def = skeleton_asset_def;
  vtable.fn_is_def = skeleton_asset_is_def;
  vtable.fn_serialize = skeleton_asset_serialize;
  vtable.fn_deserialize = skeleton_asset_deserialize;
  vtable.fn_type_size = skeleton_asset_type_size;
  vtable.fn_owns_alloc = skeleton_asset_owns_alloc;
  vtable.fn_get_alloc = skeleton_asset_get_alloc;
  vtable.fn_cleanup = skeleton_asset_cleanup;
  vtable.fn_get_dir = skeleton_asset_get_dir;
  vtable.fn_get_loader = skeleton_asset_get_loader;
  vtable.fn_get_deloader = skeleton_asset_get_deloader;
  vtable.fn_type_asset_count = skeleton_asset_type_asset_count;
  vtable.fn_type_get_assets = skeleton_asset_type_get_assets;
  vtable.fn_is_asset_type = skeleton_asset_is_asset_type;
  register_type(get_type_id(skeleton_asset_t), &vtable);
}