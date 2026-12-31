/* cf-test
purpose = "Introduce a block overload alongside a function imported by a using-declaration."
clauses = ["namespace.udecl"]
mode = "run"
result = 42
*/
namespace ns {
int f() { return 42; }
} // namespace ns
int main() {
  using ns::f;
  int f(int);
  return 42;
}
