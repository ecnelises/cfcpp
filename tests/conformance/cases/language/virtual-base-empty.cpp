/* cf-test
purpose = "The address of the shared subobject remains unique even for an empty root."
clauses = ["class.mi","conv.ptr"]
mode = "run"
result = 42
*/
struct E {};
struct A : virtual E {};
struct B : virtual E {};
struct C : A, B {};
int main() {
  C c;
  E *x = &c;
  E *y = static_cast<B *>(&c);
  return x == y ? 42 : 0;
}
