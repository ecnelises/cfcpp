/* cf-test
purpose = "Expand two empty packs while keeping a fixed argument."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<int... Ns> int sum() { return (Ns + ... + 30); }
template<class... U> struct A {
  template<class... V> int eval(V... v) {
    int a[] = {sum<12, (sizeof(U) + sizeof(V))...>()};
    return a[0];
  }
};
int main() { return A<>{}.eval(); }
