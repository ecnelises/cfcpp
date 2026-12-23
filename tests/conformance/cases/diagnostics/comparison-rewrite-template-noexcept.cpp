/* cf-test
purpose = "Rewriting ignores exception specifications and parameter names."
clauses = ["over.match.oper", "basic.scope.scope"]
mode = "diagnose"
code = "E.type.binary"
years = [23, 26]
*/
struct X {
  template <class T> bool operator==(T x) const noexcept { return true; }
  template <class U> bool operator!=(U y) const { return false; }
};
int main() {
  return 1 == X{}; // cf-fail
}
