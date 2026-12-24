/* cf-test
purpose = "Prefer a type alias from the object hierarchy to a local alias."
clauses = ["expr.ref", "basic.lookup.qual", "class.member.lookup"]
mode = "run"
result = 42
*/
struct A {
  int f() { return 42; }
};
struct B {
  int f() { return 1; }
};
struct X : A, B {
  using Target = A;
};
int main() {
  using Target = B;
  X obj;
  return obj.Target::f();
}
