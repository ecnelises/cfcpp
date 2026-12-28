export module semantic_lookup_constrained;
export {
  inline int pick(long) { return 1; }
  template<class T> int run(T x) { return pick(x); }
}
