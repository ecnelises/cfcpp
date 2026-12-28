/* cf-test
purpose = "Ignore an overload set in a different nominated namespace."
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
namespace functions {
int X(int);
int X(double);
} // namespace functions
using namespace names;
using namespace functions;
int main() { return X::f(); }
