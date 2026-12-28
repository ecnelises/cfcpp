/* cf-test
purpose = "Reject conversions that do not yield a unique best match for size_t."
clauses = ["expr.prim.pack.index", "expr.const.const", "class.conv.fct"]
years = [26]
mode = "diagnose"
code = "E.template.pack.index"
*/
struct Index {
  constexpr operator int() const { return 1; }
  constexpr operator unsigned() const { return 1; }
};
template<class... T> constexpr auto elem(T... args) {
  return args...[Index{}]; // cf-fail
}
int main() { return elem(1, 42); }
