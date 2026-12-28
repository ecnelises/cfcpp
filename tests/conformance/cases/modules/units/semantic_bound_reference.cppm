export module semantic_bound_reference;
export template<class T, T &R> struct Tag {};
export template<class T, T &V> using Alias = Tag<T, V>;
