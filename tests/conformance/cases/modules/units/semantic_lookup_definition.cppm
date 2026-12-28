export module semantic_lookup_definition;
export {
  template<class T> int run(T);
  inline int pick(long) { return 42; }
  template<class T> int run(T x) { return pick(x); }
  inline int pick(int) { return 0; }
}
