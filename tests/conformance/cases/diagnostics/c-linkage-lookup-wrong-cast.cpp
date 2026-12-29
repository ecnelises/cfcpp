/* cf-test
purpose = "Reject a cast to an incompatible function pointer."
clauses = ["over.over"]
mode = "diagnose"
code = "E.cast.static"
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
int main() {
  auto p = static_cast<int (*)(int)>(&read_value); // cf-fail
  return p(42);
}
