/* cf-test
purpose = "Keep an implicit object on the right when comparing conversion sequences."
clauses = ["over.match.oper", "over.match.best"]
mode = "run"
result = 42
*/
struct B;
struct A {
  bool operator==(int) const { return false; }
};
struct B {
  operator int() const { return 0; }
  bool operator==(A) const { return true; }
};
int main() {
  const A a;
  const B b;
  return a == b && !(a != b) ? 42 : 1;
}
