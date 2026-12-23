/* cf-test
purpose = "Copy-list deduction checks an explicit inherited guide."
clauses = ["over.match.class.deduct"]
mode = "diagnose"
code = "E.init.explicit"
years = [23, 26]
*/
template <class T> struct A {
  explicit A(T) {}
};
template <class U> struct B : A<U> {
  using A<U>::A;
};
int main() {
  B b = {42}; // cf-fail
}
