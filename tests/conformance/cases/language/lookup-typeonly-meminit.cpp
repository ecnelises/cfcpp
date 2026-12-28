/* cf-test
purpose = "A constructor argument can share a name with a type used in a member initializer."
clauses = ["basic.lookup.qual", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct R {
  static constexpr int n = 42;
};
using Key = R;
struct Holder {
  int v;
  Holder(int Key) : v(Key::n + Key) {}
};
int main() { return Holder(0).v; }
