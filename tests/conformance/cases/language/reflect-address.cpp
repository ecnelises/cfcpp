/* cf-test
purpose = "Take the address of a spliced data member"
clauses = ["expr.reflect", "expr.prim.splice"]
mode = "run"
result = 42
years = [26]
*/
struct S {
  int x;
};
constexpr auto r = ^^S::x;
constexpr auto p = &[:r:];
int main() {
  S s{42};
  return s.*p;
}
