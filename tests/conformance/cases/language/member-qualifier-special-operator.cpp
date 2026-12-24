/* cf-test
purpose = "Keep an explicit conversion function target with nested namespace components."
clauses = ["expr.ref", "class.conv.fct"]
mode = "run"
result = 42
*/
namespace N {
struct Value {
  int x;
};
} // namespace N
struct B {
  operator N::Value() const { return {42}; }
};
struct D : B {};
int main() {
  D d;
  return d.B::operator N::Value().x;
}
