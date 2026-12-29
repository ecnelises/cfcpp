/* cf-test
purpose = "Reject two imported braced defaults that both make the function viable."
clauses = ["over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace left {
struct X {
  int n;
};
extern "C" int read_value(X = {40});
} // namespace left
namespace right {
extern "C" int read_value(left::X x = {42}) { return x.n; }
} // namespace right
using left::read_value;
using right::read_value;
int main() { return read_value(); } // cf-fail
