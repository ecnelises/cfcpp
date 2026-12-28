export module semantic_export_scope_link;
export extern "C++" {
  struct Base {
    static int n;
  };
  int Base::n = 42;
}
