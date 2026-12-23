/* cf-test
purpose = "Exclude constructors of a direct base without a using-declaration."
clauses = ["over.match.class.deduct"]
mode = "diagnose"
code = "E.template.deduction"
years = [23, 26]
*/
template <class T> struct A {
  A(T) {}
};
template <class U> struct B : A<U> {};
int main() {
  B b(42); // cf-fail
}
