/* cf-test
purpose = "Resolve a nested call inside a friend defined through a namespace alias."
clauses = ["basic.lookup.argdep", "class.friend"]
mode = "run"
result = 42
*/
namespace n {
struct Key;
}
namespace n {
int value(int a) { return a; }
} // namespace n
namespace space = n;
struct space::Key {
  int v = 42;
  friend int find(Key a) { return value(a.v); }
};
int main() {
  n::Key k;
  return find(k);
}
