export module semantic_nested_args_bad_arr;
export template<class... U> struct List {};
export template<class... T> int f(List<T...> (&a)[2]) {
  return 34 + sizeof(a) + (sizeof(T) + ... + 0);
}
