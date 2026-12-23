/* cf-test
purpose = "An over-aligned virtual base determines complete class alignment."
clauses = ["class.mi","dcl.align"]
mode = "run"
result = 42
*/
struct alignas(16) V {
  long long value = 42;
};
struct A : virtual V {
  char c;
};
struct B : virtual V {};
struct D : A, B {};
int main() {
  D d;
  A *a = &d;
  return alignof(D) >= 16 && a->value == 42 ? 42 : 1;
}
