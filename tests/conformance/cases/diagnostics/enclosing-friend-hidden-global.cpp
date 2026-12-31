/* cf-test
purpose = "A qualified nested class definition does not declare its hidden friend in the global lookup set."
clauses = ["basic.lookup.argdep", "class.friend"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace n {
struct Outer {
  struct Key;
};
} // namespace n
struct n::Outer::Key {
  int v = 42;
  friend int find(Key a) { return a.v; }
};
int main() {
  n::Outer::Key k;
  return ::find(k); // cf-fail
}
