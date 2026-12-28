export module semantic_deduced_object;
export struct Pair { int left; int right; };
export template<auto V> struct Tag {};
export using Object = Tag<Pair{40, 2}>;
