/* cf-test
purpose = "A reference cast may preserve cv while changing value category and reversing a base adjustment."
clauses = ["expr.static.cast", "dcl.init.ref", "class.mi"]
mode = "run"
result = 42
*/
struct A { int x; };
struct B { int y; };
struct D : A, B {};
int main() {
  D d{{19}, {23}};
  const B& b = d;
  auto&& x = static_cast<const D&&>(b);
  auto&& y = static_cast<const B&&>(d);
  return x.x + y.y;
}
