/* cf-test
purpose = "A qualified definition in a parent namespace retains its own namespace for argument-dependent lookup."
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
namespace n {
struct sub::Key {
  int v = 42;
  friend int find(Key const &a) { return a.v; }
};
} // namespace n
int main() {
  n::sub::Key k;
  using n::sub::find;
  return find(k);
}
