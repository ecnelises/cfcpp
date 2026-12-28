export module semantic_nested_args_ref;
export template<class... U> struct List {};
export template<class... T> int f(List<const T &...>) {
  return 36 + (sizeof(T) + ... + 0);
}
