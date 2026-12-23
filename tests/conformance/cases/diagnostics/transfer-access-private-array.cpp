/* cf-test
purpose = "An inaccessible element constructor deletes implicit copying of an array member."
clauses = ["class.copy.ctor"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct A {
  A() = default;

private:
  A(const A &) = default;
};
struct B {
  A data[2];
};
int main() {
  B a;
  B b = a; // cf-fail
}
