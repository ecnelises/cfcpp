/* cf-test
purpose = "A using-declaration naming the enclosing class preserves hidden friend template lookup."
clauses = ["basic.lookup.argdep", "temp.friend"]
mode = "run"
result = 42
*/
namespace n {
struct Outer {
  struct Key;
};
} // namespace n
using n::Outer;
struct Outer::Key {
  int v = 42;
  template<class U> friend int find(Key a, U b) { return a.v + b; }
};
int main() {
  n::Outer::Key k;
  return find(k, 0);
}
