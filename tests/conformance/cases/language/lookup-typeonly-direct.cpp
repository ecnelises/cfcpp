/* cf-test
purpose = "A non-type namespace member does not mask a type introduced by a using-directive."
clauses = ["basic.lookup.qual", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace names {
struct Tag {
  static int f() { return 42; }
};
using X = Tag;
} // namespace names
namespace outer {
using namespace names;
inline int X;
} // namespace outer
int main() { return outer::X::f(); }
