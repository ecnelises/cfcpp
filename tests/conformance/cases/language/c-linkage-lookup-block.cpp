/* cf-test
purpose = "Import the function twice at block scope."
clauses = ["namespace.udecl"]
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
  return read_value(left::X{42});
}
