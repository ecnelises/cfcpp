export module semantic_lookup_fixed_scalar;
export {
  struct X {};
  template<class Z, class T> int pick(T) { return 20; }
  template<class T> int fixed(X x) { return pick<int>(x); }
  template<class T> int late(X x) { return pick<T>(x); }
  template<class Z> int pick(X) { return 22; }
}
