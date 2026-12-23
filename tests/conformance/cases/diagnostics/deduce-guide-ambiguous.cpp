/* cf-test
purpose = "Neither guide is more specialized when each specializes a different argument."
clauses = ["over.match.class.deduct","temp.deduct.partial"]
mode = "diagnose"
code = "E.template.deduction"
*/
template <class T> struct V {
  template <class A, class B> V(A, B) {}
};
template <class T, class U> V(T *, U) -> V<int>;
template <class T, class U> V(T, U *) -> V<char>;
int main() {
  int a;
  V v(&a, &a); // cf-fail
}
