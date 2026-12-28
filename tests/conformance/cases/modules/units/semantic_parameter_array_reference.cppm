export module semantic_parameter_array_reference;
export {
  template<class T, int N> int give(T (&p)[N]) { return N + p[1]; }
}
