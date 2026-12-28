export module semantic_lookup_fixed_nested;
export {
  struct X {};
  template<class T> struct Tag {};
  template<int N> struct Number {};
  template<class Z, class T> int pick(T) { return 20; }
  template<int I> int fixed(X x) { return pick<Tag<Number<42>>>(x); }
  template<int I> int late(X x) { return pick<Tag<Number<I>>>(x); }
  template<class Z> int pick(X) { return 22; }
}
