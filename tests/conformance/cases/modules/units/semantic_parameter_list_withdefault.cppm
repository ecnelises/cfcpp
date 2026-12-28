export module semantic_parameter_list_withdefault;
export template<class... U> struct List {};
export template<class... T> int f(List<T...>, int x = 36) {
  return x + (sizeof(T) + ... + 0);
}
