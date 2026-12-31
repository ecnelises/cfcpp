/* cf-test
purpose = "An ordinary class can call the hidden friend after importing a namespace overload."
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
struct Wrap {
  static int run(Outer::Key const &k) {
    using n::hash_value;
    return hash_value(k);
  }
};
int main() { return Wrap::run({42}); }
