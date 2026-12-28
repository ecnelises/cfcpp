export module semantic_export_scope_extern;
export {
  template<class T> int eval(T n) { return n * 2; }
  extern template int eval<int>(int);
  template int eval<int>(int);
}
