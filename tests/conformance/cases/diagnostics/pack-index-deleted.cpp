/* cf-test
purpose = "Reject a deleted conversion selected for a pack index."
clauses = ["expr.prim.pack.index", "expr.const.const", "class.conv.fct"]
years = [26]
mode = "diagnose"
code = "E.template.pack.index"
*/
struct Index {
  constexpr operator unsigned() const = delete;
};
template<class... T> constexpr auto elem(T... args) {
  return args...[Index{}]; // cf-fail
}
int main() { return elem(1, 42); }
