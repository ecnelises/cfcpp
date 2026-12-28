export module semantic_nested_args_bad_query;
export template<class... U> struct List {};
export template<int... I> struct Seq {};
export template<class... T> int f(List<Seq<sizeof...(T)>, T...>) {
  return 36 + (sizeof(T) + ... + 0);
}
