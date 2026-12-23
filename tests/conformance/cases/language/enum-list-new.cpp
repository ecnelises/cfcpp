/* cf-test
purpose = "A braced new-initializer directly constructs the dynamically allocated enum."
clauses = ["dcl.init.list","expr.new"]
mode = "run"
result = 42
hosted = true
*/
enum class E : unsigned char {};
int main() {
  auto p = new E{42};
  int n = int(*p);
  delete p;
  return n;
}
