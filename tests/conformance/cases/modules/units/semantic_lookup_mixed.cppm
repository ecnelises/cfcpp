export module semantic_lookup_mixed;
export {
  template<class T> int pick(T) { return 0; }
  inline int pick(int) { return 42; }
  template<class T> int run(T x) { return pick(x); }
}
