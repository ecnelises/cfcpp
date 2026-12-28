export module semantic_nested_args_bad_less;
export template<class... U> struct List {};
export template<int... I> struct Seq {};
export template<class... T> int f(List<T...>, Seq<(sizeof(T) < 3)...>) {
  return 36 + (sizeof(T) + ... + 0);
}
