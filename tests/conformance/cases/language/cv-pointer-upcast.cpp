/* cf-test
purpose = "A qualified pointer adjusts to the selected subobject while retaining both qualifiers."
clauses = ["conv.ptr", "conv.qual", "class.mi"]
mode = "run"
result = 42
*/
struct A { int a; };
struct B { int b; };
struct D : A, B {};
int main() {
  D d{{0}, {42}};
  volatile D* p = &d;
  const volatile B* q = p;
  return q->b;
}
