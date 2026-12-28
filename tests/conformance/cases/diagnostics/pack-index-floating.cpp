/* cf-test
purpose = "Reject a floating to integral conversion even when a class index returns an exact integer value."
clauses = ["expr.prim.pack.index", "expr.const.const", "class.conv.fct"]
years = [26]
mode = "diagnose"
code = "E.template.pack.index"
*/
struct Index {
  constexpr operator double() const { return 1; }
};
template<class... T> constexpr auto elem(T... args) {
  return args...[Index{}]; // cf-fail
}
int main() { return elem(1, 42); }
