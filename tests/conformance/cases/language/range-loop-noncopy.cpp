/* cf-test
purpose = "Binding a temporary to the named range does not require a copy constructor."
clauses = ["stmt.ranged", "dcl.init.ref"]
mode = "run"
result = 42
*/
struct Row {
  int a[2];
  Row() : a{20, 22} {}
  Row(const Row &) = delete;
  int *begin() & { return a; }
  int *end() & { return a + 2; }
};
int main() {
  int s = 0;
  for (int x : Row())
    s += x;
  return s;
}
