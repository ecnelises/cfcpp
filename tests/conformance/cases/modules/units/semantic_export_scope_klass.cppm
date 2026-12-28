export module semantic_export_scope_klass;
export {
  template<class T> struct Pair {
    T a, b;
  };
  template struct Pair<int>;
}
