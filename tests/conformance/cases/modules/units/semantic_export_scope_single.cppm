export module semantic_export_scope_single;
export template<class T> T twice(T n) { return n + n; }
export {
  template int twice(int);
}
