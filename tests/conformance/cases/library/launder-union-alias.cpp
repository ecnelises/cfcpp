/* cf-test
purpose = "Select a live union member of the same type at the address of an inactive member."
clauses = ["ptr.launder", "class.union", "basic.compound"]
mode = "run"
result = 42
*/
#include <new>
union U { int a; int b; float f; };
int main() {
  U u{42};
  return *std::launder(&u.b);
}
