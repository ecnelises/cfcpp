/* cf-test
purpose = "Deduce a hidden friend function template declared in a qualified nested definition."
clauses = ["basic.lookup.argdep", "temp.friend"]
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
  template<class U> friend int find(Key a, U b) { return a.v + b; }
};
int main() {
  n::Outer::Key k;
  return find(k, 0);
}
