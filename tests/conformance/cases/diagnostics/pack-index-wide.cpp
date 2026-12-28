/* cf-test
purpose = "Check the complete unsigned index before selecting a pack element."
clauses = ["expr.prim.pack.index", "expr.const.const", "class.conv.fct"]
years = [26]
mode = "diagnose"
code = "E.template.pack.index"
*/
struct Index {
  constexpr operator unsigned long long() const {
    return 0xffffffffffffffffULL;
  }
};
template<class... T> constexpr auto elem(T... args) {
  return args...[Index{}]; // cf-fail
}
int main() { return elem(1, 42); }
