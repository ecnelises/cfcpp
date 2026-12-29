/* cf-test
purpose = "Preserve a shared non-throwing exception specification in a call."
clauses = ["dcl.link"]
mode = "run"
result = 42
*/
namespace left {
struct X {
  int n;
};
extern "C" int read_value(X) noexcept;
} // namespace left
namespace right {
extern "C" int read_value(left::X x) noexcept { return x.n; }
} // namespace right
using left::read_value;
using right::read_value;
int main() {
  static_assert(noexcept(read_value(left::X{42})));
  return read_value(left::X{42});
}
