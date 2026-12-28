export module semantic_nested_args_bad_left;
export template<class... U> struct List {};
export template<class... T> int f(List<T..., int>) {
  return 36 + (sizeof(T) + ... + 0);
}
