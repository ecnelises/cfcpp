/* cf-test
purpose = "Reject an inaccessible conversion selected for a pack index."
clauses = ["expr.prim.pack.index", "expr.const.const", "class.conv.fct"]
years = [26]
mode = "diagnose"
code = "E.template.pack.index"
*/
class Index {
public:
  Index() = default;

private:
  constexpr operator unsigned() const { return 1; }
};
template<class... T> constexpr auto elem(T... args) {
  return args...[Index{}]; // cf-fail
}
int main() { return elem(1, 42); }
