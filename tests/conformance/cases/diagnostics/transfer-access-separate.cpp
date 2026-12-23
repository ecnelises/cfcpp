/* cf-test
purpose = "A protected base copy cannot construct a separate member of the same type."
clauses = ["class.copy.ctor","class.protected"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct A {
  A() = default;

protected:
  A(const A &) = default;
};
struct B : A {
  A member;
};
int main() {
  B a;
  B b = a; // cf-fail
}
