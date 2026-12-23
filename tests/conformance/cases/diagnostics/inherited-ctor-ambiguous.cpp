/* cf-test
purpose = "Reject a constructor inherited from two distinct base subobjects."
clauses = ["class.inhctor.init", "class.mi"]
mode = "diagnose"
code = "E.ctor.ambiguous"
*/
struct A {
  A(int) {}
};
struct B : A {
  using A::A;
};
struct C : A {
  using A::A;
};
struct D : B, C {
  using B::B;
  using C::C;
};
int main() {
  D d(1); // cf-fail
}
