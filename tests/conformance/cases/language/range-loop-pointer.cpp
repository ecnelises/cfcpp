/* cf-test
purpose = "A pointer can associate the namespace of a class."
clauses = ["stmt.ranged", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace N {
int a[2] = {20, 22};
struct E {};
int *begin(E *) { return a; }
int *end(E *) { return a + 2; }
} // namespace N
int read(N::E *e) {
  int s = 0;
  for (int x : e)
    s += x;
  return s;
}
int main() { return read(nullptr); }
