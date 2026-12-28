/* cf-test
purpose = "A nonempty member pack cannot be zipped with an empty class pack."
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
int main() { return A<>{}.eval(1); }
