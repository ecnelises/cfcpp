export module semantic_parameter_array_order;
export {
  template<class T> int give(T[]) { return 42; }
  template<class T> int give(T) { return 1; }
}
