export module semantic_export_scope_repeat;
export namespace wire {
struct Table {
  static int count;
};
} // namespace wire
export namespace wire {
int Table::count = 42;
}
