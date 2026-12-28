export module semantic_parameter_matrix;
export {
  template<class T, int N> int give(T v[][N]) { return v[0][1] + N; }
}
