export module semantic_parameter_prior_default;
export {
  template<class T> int give(T n, int b = 2);
  template<class R> int give(R x, int m) { return x + m; }
}
