/* cf-test
purpose = "Retain the attribute from the declaration of a member template."
clauses = ["temp.deduct.call", "dcl.attr.indet"]
mode = "run"
result = 42
years = [26]
*/
struct S {
  template <class T> int f([[indeterminate]] T);
};
template <class U> int S::f(U x) { return x; }
int main() {
  S s;
  return s.f(42);
}
