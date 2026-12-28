export module semantic_export_scope_data;
export {
  struct Data {
    static int n;
  };
  int Data::n = 42;
}
