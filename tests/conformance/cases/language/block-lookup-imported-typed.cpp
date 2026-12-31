/* cf-test
purpose = "Permit unelaborated use of an imported class alias."
clauses = ["namespace.udecl"]
mode = "run"
result = 42
*/
namespace ns {
struct T {};
using A = T;
} // namespace ns
int main() {
  using ns::A;
  A *p;
  return 42;
}
