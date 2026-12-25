/* cf-test
purpose = "Qualified upcasts and downcasts adjust to and from a nonzero base offset and preserve null."
clauses = ["expr.static.cast", "conv.ptr", "class.mi"]
mode = "run"
result = 42
*/
struct A { int x; };
struct B { int y; };
struct D : A, B {};
int main() {
  D value{{20}, {22}};
  volatile D* root = &value;
  auto part = static_cast<const volatile B*>(root);
  auto whole = static_cast<const volatile D*>(part);
  const B* missing = nullptr;
  if (static_cast<const D*>(missing) != nullptr) return 0;
  return whole->x + part->y;
}
