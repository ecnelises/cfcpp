/* cf-test
purpose = "Form an address from local using-declarations."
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
int main() {
  using left::read_value;
  using right::read_value;
  auto p = &read_value;
  return p(left::X{42});
}
