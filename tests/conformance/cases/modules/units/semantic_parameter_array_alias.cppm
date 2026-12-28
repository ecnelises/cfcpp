export module semantic_parameter_array_alias;
export {
  template<class T, int N> using Grid = T[7][N];
  template<class T, int N> int give(Grid<T, N> p) { return p[1][1] + N; }
}
