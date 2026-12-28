export module semantic_export_scope_block;
export {
  template<class T> T twice(T n) { return n + n; }
  template int twice<int>(int);
}
