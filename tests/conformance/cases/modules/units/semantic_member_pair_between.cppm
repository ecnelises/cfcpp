export module semantic_member_pair_between;
export template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
export template<class... U> struct Left {
  template<class... V> int f(U... u, int, Pair<U, V>... p) {
    return (sizeof(p) + ... + 30);
  }
};
