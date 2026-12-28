export module semantic_parameter_list_alias;
export template<class... U> struct List {};
export template<class... A> using Similar = List<A...>;
export template<class... T> int f(Similar<T...>) {
  return 36 + (sizeof(T) + ... + 0);
}
