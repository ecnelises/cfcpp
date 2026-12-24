/* cf-test
purpose = "Discard multiple members of a range element."
clauses = ["basic.scope.scope", "dcl.struct.bind", "stmt.ranged"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  int a, b, c;
};
int main() {
  X a[] = {{0, 40, 0}, {0, 2, 0}};
  int n = 0;
  for (auto [_, x, _] : a)
    n += x;
  return n;
}
