/* cf-test
purpose = "Resolve a helper in the inline namespace of a class defined at global scope."
clauses = ["basic.lookup.argdep", "class.friend"]
mode = "run"
result = 42
*/
namespace n {
inline namespace sub {
struct Key;
}
} // namespace n
namespace n::sub {
int value(int a) { return a; }
} // namespace n::sub
struct n::sub::Key {
  int v = 42;
  friend int find(Key a) { return value(a.v); }
};
int main() {
  n::sub::Key k;
  return find(k);
}
