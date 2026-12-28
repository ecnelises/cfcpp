export module semantic_lookup_late_explicit;
export {
  template<class T> int pick(long) { return 42; }
  template<class T> int run(T x) { return pick<T>(x); }
  template<class T> int pick(int) { return 0; }
}
