/* cf-test
purpose = "A recovered pointer modifies the active union member."
clauses = ["ptr.launder", "class.union", "basic.compound"]
mode = "run"
result = 42
*/
#include <new>
union U { int a; int b; float f; };
int main() {
  U u{0};
  *std::launder(&u.b) = 42;
  return u.a;
}
