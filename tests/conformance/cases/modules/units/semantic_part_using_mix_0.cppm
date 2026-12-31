export module semantic_part_using_mix:core;

export namespace N {
int f(int x) { return x + 2; }
template <class T> int f(T x) { return x + 3; }
} // namespace N
