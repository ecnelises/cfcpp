export module semantic_parameter_list_second;
export template<class... U> struct List {};
export template<class... T> int f(List<T...>, int) {
  return 36 + (sizeof(T) + ... + 0);
}
