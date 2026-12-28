export module semantic_export_scope_ns;
export namespace tools {
template<class T> T twice(T n) { return n + n; }
template int twice(int);
} // namespace tools
