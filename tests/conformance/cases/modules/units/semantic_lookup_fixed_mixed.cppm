export module semantic_lookup_fixed_mixed;
export {
  struct X {};
  template<class T> struct Tag {};
  template<class Z, class T> int pick(T) { return 20; }
  template<class T> int fixed(X x) { return pick<Tag<Tag<int>>>(x); }
  template<class T> int late(X x) { return pick<Tag<Tag<T>>>(x); }
  template<class Z> int pick(X) { return 22; }
}
