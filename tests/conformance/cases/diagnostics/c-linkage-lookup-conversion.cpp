/* cf-test
purpose = "Reject invalid conversion to the shared parameter type."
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
int main() { return read_value(42); } // cf-fail
