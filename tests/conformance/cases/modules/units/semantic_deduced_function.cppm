export module semantic_deduced_function;
export int f(int n) noexcept { return n + 2; }
export template<auto V> struct Tag {};
export using Fn = Tag<&f>;
