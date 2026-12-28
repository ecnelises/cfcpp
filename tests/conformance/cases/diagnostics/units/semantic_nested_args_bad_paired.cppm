export module semantic_nested_args_bad_paired;
export template<class... U> struct List {};
export template<class X, class Y> struct Pair {};
export template<class... T> int f(List<Pair<T, T>...>) {
  return 36 + (sizeof(T) + ... + 0);
}
