/* cf-test
purpose = "Adjust a const reference to a virtual base from a secondary subobject."
clauses = ["class.mi","conv.ptr"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
};
struct A : virtual V {};
struct X {
  int k = 1;
};
struct D : X, A {
  int pad[8];
};
int main() {
  D d;
  const A &base = d;
  const V *ptr = &base;
  return ptr->n;
}
