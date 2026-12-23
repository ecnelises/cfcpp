/* cf-test
purpose = "Invoke a defaulted assignment through its ordinary pointer"
clauses = ["dcl.fct","over.over","class.copy.assign"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  S &operator=(this S &, const S &) = default;
};
int main() {
  auto p = &S::operator=;
  S a{1}, b{42};
  return p(a, b).x;
}
