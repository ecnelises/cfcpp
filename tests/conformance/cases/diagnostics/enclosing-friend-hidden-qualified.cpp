/* cf-test
purpose = "Reject qualified lookup of an unexposed hidden friend in its namespace."
clauses = ["basic.lookup.argdep", "class.friend"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace n {
struct Key;
}
struct n::Key {
  int v = 42;
  friend int find(Key a) { return a.v; }
};
int main() {
  n::Key k;
  return n::find(k); // cf-fail
}
