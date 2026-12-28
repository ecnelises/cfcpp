export module semantic_lookup_conversion;
export {
  inline int pick(long) { return 0; }
  template<class T> int run(T x) { return pick(x); }
}
