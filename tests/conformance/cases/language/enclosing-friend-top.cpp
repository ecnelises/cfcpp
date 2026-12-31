/* cf-test
purpose = "An out-of-line namespace class contributes its hidden friend to the associated namespace."
clauses = ["basic.lookup.argdep", "class.friend"]
mode = "run"
result = 42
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
  return find(k);
}
