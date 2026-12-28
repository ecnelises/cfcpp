export module semantic_nested_args_names;
export template<class... U> struct List {};
export template<class... T> int f(List<T...> names) {
  return 35 + sizeof(names) + (sizeof(T) + ... + 0);
}
