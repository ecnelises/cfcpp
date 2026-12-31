/* cf-test
purpose = "A namespace declaration preceding an aliased definition denotes the same function as the friend."
clauses = ["basic.lookup.argdep", "class.friend"]
mode = "run"
result = 42
*/
namespace n {
struct Key;
}
namespace n {
int find(Key);
}
namespace space = n;
struct space::Key {
  int v = 42;
  friend int find(Key a) { return a.v; }
};
int main() {
  n::Key k;
  return n::find(k);
}
