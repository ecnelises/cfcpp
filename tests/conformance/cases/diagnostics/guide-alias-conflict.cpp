/* cf-test
purpose = "Aliased and directly named parameters must deduce consistent arguments"
clauses = ["over.match.class.deduct","temp.deduct.call"]
mode = "diagnose"
code = "E.template.deduction"
*/
template <class T> struct A {
  using Value = T;
  A(Value x, T y) {}
};
int main() {
  A a(2, 3.0); // cf-fail
}
