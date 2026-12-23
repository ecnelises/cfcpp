/* cf-test
purpose = "Deduce the arguments of a base template from an explicit object"
clauses = ["dcl.fct","temp.deduct.call","temp.variadic"]
mode = "run"
result = 42
years = [23,26]
*/
template <class...> struct B {};
struct S : B<int> {
  template <class... T> int f(this B<T...> &s) { return 42; }
};
int main() {
  S s;
  return s.f();
}
