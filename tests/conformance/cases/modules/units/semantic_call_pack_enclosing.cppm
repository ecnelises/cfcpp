export module semantic_call_pack_enclosing;
export template<class... U> struct M {
  template<class T> int call(T &x) { return x.template run<U...>(); }
};
