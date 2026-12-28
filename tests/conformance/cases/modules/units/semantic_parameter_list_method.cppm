export module semantic_parameter_list_method;
export template<class... U> struct List {};
export template<class... A> struct X {
  template<class... T> int f(List<T...>) { return 36 + (sizeof(T) + ... + 0); }
};
