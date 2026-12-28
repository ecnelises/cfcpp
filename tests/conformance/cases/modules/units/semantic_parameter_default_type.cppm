export module semantic_parameter_default_type;
export {
  template<class T> int give(T x, int k = sizeof(T));
  template<class U> int give(U x, int n) { return x + n; }
}
