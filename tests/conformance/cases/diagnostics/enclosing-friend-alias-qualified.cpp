/* cf-test
purpose = "A type alias in the class head does not publish the friend for qualified lookup."
clauses = ["basic.lookup.argdep", "class.friend"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace n {
struct Outer {
  struct Key;
};
} // namespace n
using O = n::Outer;
struct O::Key {
  int v = 42;
  friend int find(Key a) { return a.v; }
};
int main() {
  n::Outer::Key k;
  return n::find(k); // cf-fail
}
