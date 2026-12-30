/* cf-test
purpose = "Retain a pointed-to const qualifier in overload resolution."
clauses = ["stmt.ranged", "conv.qual"]
mode = "run"
result = 42
*/
namespace N {
int a[2] = {20, 22};
struct E {};
int *begin(const E *) { return a; }
int *end(const E *) { return a + 2; }
} // namespace N
int read(const N::E *e) {
  int s = 0;
  for (int x : e)
    s += x;
  return s;
}
int main() { return read(nullptr); }
