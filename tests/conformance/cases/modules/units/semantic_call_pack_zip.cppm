export module semantic_call_pack_zip;
export template<class... U> struct A {
  template<class T, class... V> int eval(T &x, V... v) {
    return x.template run<(sizeof(U) + sizeof(V))...>();
  }
};
