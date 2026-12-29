/* cf-test
purpose = "Decay a single imported entity under placeholder deduction."
clauses = ["over.over"]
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
int main() {
  auto p = read_value;
  return p(left::X{42});
}
