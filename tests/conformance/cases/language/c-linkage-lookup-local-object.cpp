/* cf-test
purpose = "Let a local callable hide the imported functions."
clauses = ["basic.lookup.argdep"]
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
  auto read_value = [](left::X x) { return x.n + 3; };
  return read_value(left::X{39});
}
