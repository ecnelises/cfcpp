/* cf-test
purpose = "Keep independent internal functions distinct inside C linkage blocks."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace left {
struct X {
  int n;
};
extern "C" {
static int read_value(X x) { return x.n; }
}
} // namespace left
namespace right {
extern "C" {
static int read_value(left::X x) { return x.n; }
}
} // namespace right
using left::read_value;
using right::read_value;
int main() { return read_value(left::X{42}); } // cf-fail
