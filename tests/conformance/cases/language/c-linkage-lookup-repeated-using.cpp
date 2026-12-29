/* cf-test
purpose = "Reach a declaration through a local and an enclosing using-declaration."
clauses = ["namespace.udecl"]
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
int main() {
  using left::read_value;
  return read_value(left::X{42});
}
