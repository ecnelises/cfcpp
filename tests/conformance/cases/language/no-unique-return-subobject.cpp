/* cf-test
purpose = "A member call returning an empty class can initialize an empty subobject while preserving its neighbor."
clauses = ["dcl.attr.nouniqueaddr", "class.base.init", "stmt.return"]
mode = "run"
result = 42
*/
struct Base {};
struct Source {
  int calls = 0;
  Base make() { ++calls; return {}; }
};
struct Value {
  int *ptr;
  [[no_unique_address]] Base base;
  Value(int *p, Source &s) : ptr(p), base(s.make()) {}
};
int main() {
  int n = 41;
  Source source;
  Value v(&n, source);
  return v.ptr == &n ? *v.ptr + source.calls : 0;
}
