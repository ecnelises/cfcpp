/* cf-test
purpose = "Prefer a hidden exact overload in a nested namespace over an unrelated namespace function."
clauses = ["basic.lookup.argdep", "class.friend"]
mode = "run"
result = 42
*/
namespace n {
namespace sub {
struct Key;
}
} // namespace n
namespace n::sub {
int find(int) { return 1; }
} // namespace n::sub
struct n::sub::Key {
  int v = 42;
  friend int find(Key const &a) { return a.v; }
};
int main() {
  n::sub::Key k;
  return find(k);
}
