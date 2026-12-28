/* cf-test
purpose = "Consider only types when following a directive inside another namespace."
clauses = ["basic.lookup.qual", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace enclosing {
struct X {
  static constexpr int n = 42;
};
using A = X;
} // namespace enclosing
namespace local {
using namespace enclosing;
int A;
int get() { return A::n + A; }
} // namespace local
int main() { return local::get(); }
