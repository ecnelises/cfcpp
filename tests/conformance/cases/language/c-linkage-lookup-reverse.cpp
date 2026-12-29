/* cf-test
purpose = "Find the same C function when the definition is introduced first."
clauses = ["dcl.link", "namespace.udecl"]
mode = "run"
result = 42
*/
namespace left {
struct X {
  int n;
};
extern "C" int read_value(X);
} // namespace left
namespace right {
extern "C" int read_value(left::X x) { return x.n; }
} // namespace right
using left::read_value;
using right::read_value;
int main() { return read_value(left::X{42}); }
