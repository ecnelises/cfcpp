export module semantic_member_pair_pointer;
export template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
export template<class... U> struct Left {
  template<class... V> int f(Pair<const U *, V>... p) {
    return (sizeof(p) + ... + 20);
  }
};
