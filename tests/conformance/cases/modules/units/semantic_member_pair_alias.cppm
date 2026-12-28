export module semantic_member_pair_alias;
export template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
export template<class T, class U> using Alias = Pair<T, U>;
export template<class... U> struct Left {
  template<class... V> int f(Alias<U, V>... p) {
    return (sizeof(p) + ... + 30);
  }
};
