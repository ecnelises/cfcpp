export module semantic_parameter_unnamed;
export {
  template<class T> int give(T, int = 2);
  template<class R> int give(R x, int m) { return x + m; }
}
