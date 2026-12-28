export module semantic_parameter_list_constref;
export template<class... U> struct List {};
export template<class... T> int f(const List<T...> &) {
  return 36 + (sizeof(T) + ... + 0);
}
