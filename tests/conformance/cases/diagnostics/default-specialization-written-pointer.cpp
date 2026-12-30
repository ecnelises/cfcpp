/* cf-test
purpose = "Diagnose an uninitialized pointer specialization."
clauses = ["temp.decls"]
mode = "diagnose"
code = "E.init.const"
*/
struct X {
  int n = 42;
};
template<class T> constexpr T *x; // cf-fail
auto p = &x<X>;
int main() { return 42; }
