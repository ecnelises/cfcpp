export module semantic_lookup_explicit_value;
export {
  template<int I, class T> int pick(T) { return 0; }
  template<int I, class T> int run(T x) { return pick<I>(x); }
}
