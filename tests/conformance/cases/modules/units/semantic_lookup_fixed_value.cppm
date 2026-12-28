export module semantic_lookup_fixed_value;
export {
  struct X {};
  template<int Z, class T> int pick(T) { return 20; }
  template<int I> int fixed(X x) { return pick<42>(x); }
  template<int I> int late(X x) { return pick<(I + 1)>(x); }
  template<int Z> int pick(X) { return 22; }
}
