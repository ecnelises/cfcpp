export module semantic_export_scope_out;
export namespace calc {
template<int N> int shift(int x) { return x + N; }
template int shift<2>(int);
} // namespace calc
