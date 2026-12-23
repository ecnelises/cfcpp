/* cf-test
purpose = "Preserve the value category of a parenthesized member in the trailing return type"
clauses = ["dcl.fct","dcl.type.decltype"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  auto get(this auto &&s) -> decltype((s.x)) { return s.x; }
};
int main() {
  S s{40};
  s.get() += 2;
  return s.x;
}
