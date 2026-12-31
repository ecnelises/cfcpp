/* cf-test
purpose = "A type alias naming the enclosing class preserves the associated namespace."
clauses = ["basic.lookup.argdep", "class.friend"]
mode = "run"
result = 42
*/
namespace n {
struct Outer {
  struct Key;
};
} // namespace n
namespace n {
int find(int) { return 1; }
} // namespace n
using O = n::Outer;
struct O::Key {
  int v = 42;
  friend int find(Key const &a) { return a.v; }
};
int main() {
  n::Outer::Key k;
  return find(k);
}
