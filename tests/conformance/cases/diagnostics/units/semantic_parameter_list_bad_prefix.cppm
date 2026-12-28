export module semantic_parameter_list_bad_prefix;
export template<class... U> struct List {};
export template<class... A> struct X {
  template<class... T> int f(List<A..., T...>) {
    return 36 + (sizeof(T) + ... + 0);
  }
};
