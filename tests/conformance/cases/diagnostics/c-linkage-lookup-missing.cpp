/* cf-test
purpose = "Reject a call that omits a required argument."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.overload.none"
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
int main() { return read_value(); } // cf-fail
