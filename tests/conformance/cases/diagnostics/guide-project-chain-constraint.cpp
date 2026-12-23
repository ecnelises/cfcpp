/* cf-test
purpose = "Check an intermediate constraint when forming an alias template candidate."
clauses = ["over.match.class.deduct", "temp.alias"]
mode = "diagnose"
code = "E.template.deduction"
*/
template <class T> struct A {
  T x;
};
template <class T>
  requires(sizeof(T) < 2)
using B = A<T>;
template <class U> using C = B<U>;
int main() {
  C x{42}; // cf-fail
  return x.x;
}
