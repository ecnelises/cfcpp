/* cf-test
purpose = "The inline namespace does not make a hidden friend visible by qualification."
clauses = ["basic.lookup.argdep", "class.friend"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace n {
inline namespace sub {
struct Key;
}
} // namespace n
struct n::sub::Key {
  int v = 42;
  friend int find(Key a) { return a.v; }
};
int main() {
  n::sub::Key k;
  return n::sub::find(k); // cf-fail
}
