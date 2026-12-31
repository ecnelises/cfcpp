/* cf-test
purpose = "A later declaration in the innermost namespace exposes the friend defined from the parent."
clauses = ["basic.lookup.argdep", "class.friend"]
mode = "run"
result = 42
*/
namespace n {
namespace sub {
struct Key;
}
} // namespace n
namespace n {
struct sub::Key {
  int v = 42;
  friend int find(Key a) { return a.v; }
};
} // namespace n
namespace n::sub {
int find(Key);
}
int main() {
  n::sub::Key k;
  return n::sub::find(k);
}
