/* cf-test
purpose = "Use a default introduced only on the definition."
clauses = ["dcl.fct.default"]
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
extern "C" int read_value(left::X x = {42}) { return x.n; }
} // namespace right
using left::read_value;
using right::read_value;
int main() { return read_value(); }
