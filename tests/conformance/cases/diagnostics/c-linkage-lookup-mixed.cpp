/* cf-test
purpose = "Keep C and C++ functions with matching parameter types distinct."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace left {
struct X {
  int n;
};
extern "C" int read_value(X);
} // namespace left
namespace right {
int read_value(left::X x) { return x.n; }
} // namespace right
using left::read_value;
using right::read_value;
int main() { return read_value(left::X{42}); } // cf-fail
