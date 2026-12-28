export module semantic_deduced_pointer;
export int item = 42;
export template<auto V> struct Tag {};
export using Ptr = Tag<&item>;
export using Nil = Tag<static_cast<int *>(nullptr)>;
