export module semantic_bound_object;
export int item = 42;
export template<class T, T *P> struct Tag {};
export using Ref = Tag<int, &item>;
