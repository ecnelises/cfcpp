/* cf-test
purpose = "Reject a longer member pack at the expansion inside the instantiated body."
clauses = ["temp.variadic", "temp.mem"]
mode = "diagnose"
code = "E.template.pack"
*/
template<int... Ns> int sum() { return (Ns + ... + 30); }
template<class... U> struct A {
  template<class... V> int eval(V... v) {
    int a[] = {sum<(sizeof(U) + sizeof(V))...>()}; // cf-fail
    return a[0];
  }
};
int main() { return A<int, short>{}.eval(1, 2, 3); }
