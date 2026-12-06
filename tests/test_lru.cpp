#include <cassert>
#include <iostream>
#include <string>

#include "../include/lru_cache.hpp"

static int passed = 0;
#define CHECK(cond) do { assert(cond); } while (0)
#define RUN(fn) do { fn(); ++passed; std::cout << "ok  " #fn "\n"; } while (0)

void test_basic_put_get() {
    LruCache<std::string, int> c(2);
    c.put("a", 1);
    CHECK(c.get("a").value() == 1);
    CHECK(!c.get("b").has_value());
}

void test_evicts_least_recently_used() {
    LruCache<int, int> c(2);
    c.put(1, 1);
    c.put(2, 2);
    c.put(3, 3);
    CHECK(!c.contains(1));
    CHECK(c.contains(2) && c.contains(3));
    CHECK(c.evictions() == 1);
}

void test_get_refreshes_order() {
    LruCache<int, int> c(2);
    c.put(1, 1);
    c.put(2, 2);
    c.get(1);
    c.put(3, 3);
    CHECK(c.contains(1));
    CHECK(!c.contains(2));
}

void test_update_existing_key() {
    LruCache<int, int> c(2);
    c.put(1, 1);
    c.put(1, 10);
    CHECK(c.size() == 1);
    CHECK(c.get(1).value() == 10);
}

void test_erase_and_clear() {
    LruCache<int, int> c(3);
    c.put(1, 1);
    c.put(2, 2);
    CHECK(c.erase(1));
    CHECK(!c.erase(1));
    c.clear();
    CHECK(c.size() == 0);
}

void test_stats() {
    LruCache<int, int> c(2);
    c.put(1, 1);
    c.get(1);
    c.get(2);
    CHECK(c.hits() == 1 && c.misses() == 1);
}

void test_zero_capacity_throws() {
    bool threw = false;
    try { LruCache<int, int> c(0); } catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw);
}

void test_many_operations() {
    LruCache<int, int> c(100);
    for (int i = 0; i < 10000; ++i) c.put(i, i * 2);
    CHECK(c.size() == 100);
    CHECK(c.get(9999).value() == 19998);
    CHECK(!c.contains(0));
}

int main() {
    RUN(test_basic_put_get);
    RUN(test_evicts_least_recently_used);
    RUN(test_get_refreshes_order);
    RUN(test_update_existing_key);
    RUN(test_erase_and_clear);
    RUN(test_stats);
    RUN(test_zero_capacity_throws);
    RUN(test_many_operations);
    std::cout << passed << " tests passed\n";
    return 0;
}
