/* cf-test
purpose = "Reject namespace qualification even when a friend is defined several classes deep."
clauses = ["basic.lookup.argdep", "class.friend"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace n {
struct E {
  struct Outer {
    struct Key;
  };
};
} // namespace n
struct n::E::Outer::Key {
  int v = 42;
  friend int find(Key a) { return a.v; }
};
int main() {
  n::E::Outer::Key k;
  return n::find(k); // cf-fail
}
