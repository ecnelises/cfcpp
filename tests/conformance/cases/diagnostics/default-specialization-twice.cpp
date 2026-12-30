/* cf-test
purpose = "Diagnose repeated definitions even when neither has an initializer."
clauses = ["temp.decls"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {
  int n = 42;
};
template<class T> constexpr T x;
template<class T> constexpr T x; // cf-fail
int main() { return 42; }
