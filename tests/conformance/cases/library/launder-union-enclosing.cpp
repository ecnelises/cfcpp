/* cf-test
purpose = "Recover the enclosing union through a pointer-interconvertible member."
clauses = ["ptr.launder", "class.union", "basic.compound"]
mode = "run"
result = 42
*/
#include <new>
union U { int a; long b; };
int main() {
  U u{42};
  return std::launder(reinterpret_cast<U*>(&u.a))->a;
}
