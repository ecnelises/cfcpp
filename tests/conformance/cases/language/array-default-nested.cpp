/* cf-test
purpose = "Preserve row boundaries in a nested default member array."
clauses = ["dcl.init.aggr","class.mem"]
mode = "run"
result = 42
*/
struct X {
  int a[2][2]{{4, 0}, {40, 2}};
};
constexpr X s{};
static_assert(s.a[0][0] == 4);
int main() {
  X a{};
  return a.a[1][0] + a.a[1][1];
}
