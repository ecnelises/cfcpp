/* cf-test
purpose = "Mutate the parameter copy without changing the caller"
clauses = ["dcl.fct","expr.call"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int f(this S s, int n) {
    s.x += n;
    return s.x;
  }
};
int main() {
  S s{40};
  return s.f(2) + s.x - 40;
}
