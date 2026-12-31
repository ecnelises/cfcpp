export module semantic_part_using_dep_over:core;

export namespace N {
template <class T> int f(T x) { return x + 2; }
template <class T> int f(T *x) { return *x + 3; }
} // namespace N
