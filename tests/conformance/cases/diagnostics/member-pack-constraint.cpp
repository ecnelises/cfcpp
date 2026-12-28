/* cf-test
purpose = "A false fold over class and member arguments excludes the candidate."
clauses = ["temp.variadic", "temp.mem", "temp.constr"]
mode = "diagnose"
code = "E.overload.none"
*/
template<int... Ns> int sum() { return (Ns + ... + 30); }
template<class... U> struct A {
  template<class... V>
  int eval(V... v)
    requires(((sizeof(U) + sizeof(V)) == 6) && ...)
  {
    int a[] = {sum<(sizeof(U) + sizeof(V))...>()};
    return a[0];
  }
};
int main() {
  return A<int, short>{}.eval(2, 3); // cf-fail
}
