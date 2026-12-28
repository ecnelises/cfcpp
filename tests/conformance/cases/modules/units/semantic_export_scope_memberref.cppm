export module semantic_export_scope_memberref;
export namespace wire {
struct Data {
  static int n;
};
int Data::n = 42;
int get() { return Data::n; }
} // namespace wire
