/* cf-test
purpose = "A matching first bit-field can be inspected through the other union alternative."
clauses = ["class.bit","class.mem","class.union"]
mode = "run"
result = 42
*/
struct A {
  unsigned k : 3;
  unsigned x : 6;
};
struct B {
  unsigned head : 3;
  unsigned tail : 5;
};
union Both {
  A a;
  B b;
};
int main() {
  Both u{{2, 7}};
  return 40 + u.b.head;
}
