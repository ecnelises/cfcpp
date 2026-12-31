/* cf-test
purpose = "A block using-declaration still allows argument-dependent lookup for an out-of-line key in a specialization."
clauses = ["basic.lookup.argdep", "class.friend"]
mode = "run"
result = 42
*/
namespace n {
int hash_value(int) { return 1; }
struct Outer {
  struct Key;
};
template<class T> struct Map;
} // namespace n
using namespace n;
struct n::Outer::Key {
  int v;
  friend int hash_value(Key const &e) { return e.v; }
};
template<> struct n::Map<Outer::Key> {
  static int run(Outer::Key const &k) {
    using n::hash_value;
    return hash_value(k);
  }
};
int main() { return n::Map<n::Outer::Key>::run({42}); }
