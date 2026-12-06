# lru-cache-cpp

A header-only LRU (least recently used) cache in modern C++17. No libraries needed. An LRU cache keeps a limited number of items and, when it is full, throws away the one that was used longest ago.

## What it does

- `put(key, value)` adds or updates an entry. If the cache is full, the least recently used entry is removed.
- `get(key)` returns `std::optional<V>` and marks the entry as recently used.
- `contains`, `erase`, `clear`, `size`, `capacity`
- Counters for `hits`, `misses` and `evictions`
- Works with any key and value types (it is a template)

## How it works

Two structures work together:

1. A doubly linked list (`std::list`) keeps entries in order, most recently used at the front.
2. A hash map (`std::unordered_map`) maps each key to its place in the list.

On `get`, the map finds the entry in O(1) and `splice` moves it to the front without copying. On `put` into a full cache, the entry at the back of the list is removed. Both operations take O(1) time.

## Key files

| File | Purpose |
| --- | --- |
| `include/lru_cache.hpp` | the cache |
| `tests/test_lru.cpp` | 8 tests using `assert` |
| `examples/demo.cpp` | small demo |
| `Makefile` | `make test`, `make demo` |

## How to run

```bash
make test     # builds and runs the 8 tests
make demo     # builds and runs the demo
```

Demo output:

```
home -> /index.html
about -> (evicted)
blog -> /blog.html
hits=3 misses=1 evictions=1
```

## What I learned

- A hash map plus a linked list gives O(1) for both lookup and reordering.
- `std::list::splice` moves a node without invalidating iterators, which is why the map can keep them.
- `std::optional` is a clean way to say "no value".

## AI assistance

This project was planned, written and tested with an AI assistant working on behalf of the repository owner. The code was compiled with warnings on and tested before upload (8 passing tests).
