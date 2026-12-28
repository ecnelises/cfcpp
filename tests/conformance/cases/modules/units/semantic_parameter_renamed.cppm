export module semantic_parameter_renamed;
export {
  template<class T> int give(T n, T b = T(2));
  template<class R> int give(R x, R m) { return x + m; }
}
