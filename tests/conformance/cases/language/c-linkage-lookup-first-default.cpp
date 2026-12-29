/* cf-test
purpose = "Use the imported declaration with a braced default."
clauses = ["dcl.fct.default"]
mode = "run"
result = 42
*/
namespace left {
struct X {
  int n;
};
extern "C" int read_value(X = {42});
} // namespace left
namespace right {
extern "C" int read_value(left::X x) { return x.n; }
} // namespace right
using left::read_value;
using right::read_value;
int main() { return read_value(); }
