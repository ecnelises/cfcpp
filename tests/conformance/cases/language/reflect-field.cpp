/* cf-test
purpose = "Member splices work through objects and pointers"
clauses = ["expr.reflect", "basic.splice", "expr.prim.splice"]
mode = "run"
result = 42
years = [26]
*/
struct S {
  int x;
};
constexpr auto r = ^^S::x;
int main() {
  S s{40};
  s.[:r:] += 2;
  return (&s)->[:r:];
}
