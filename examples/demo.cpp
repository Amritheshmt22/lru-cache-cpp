#include <iostream>
#include <string>

#include "../include/lru_cache.hpp"

int main() {
    LruCache<std::string, std::string> cache(2);
    cache.put("home", "/index.html");
    cache.put("about", "/about.html");
    cache.get("home");                    // "home" is now the most recently used
    cache.put("blog", "/blog.html");      // evicts "about"
    for (const char* k : {"home", "about", "blog"}) {
        auto v = cache.get(k);
        std::cout << k << " -> " << (v ? *v : "(evicted)") << "\n";
    }
    std::cout << "hits=" << cache.hits() << " misses=" << cache.misses()
              << " evictions=" << cache.evictions() << "\n";
}
