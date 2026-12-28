export module semantic_parameter_list_bad_paired;
export template<class... U> struct List {};
export template<class A, class B> struct Pair {};
export template<class... A> struct X {
  template<class... T> int f(List<T...>, List<Pair<A, T>...>) {
    return 36 + (sizeof(T) + ... + 0);
  }
};
