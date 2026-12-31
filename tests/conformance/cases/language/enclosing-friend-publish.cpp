/* cf-test
purpose = "A matching declaration after the qualified class definition exposes the hidden friend."
clauses = ["basic.lookup.argdep", "class.friend"]
mode = "run"
result = 42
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
namespace n {
int find(Outer::Key);
}
int main() {
  n::Outer::Key k;
  return n::find(k);
}
