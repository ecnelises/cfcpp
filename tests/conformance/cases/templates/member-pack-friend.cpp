/* cf-test
purpose = "Expand a class pack in a hidden friend template after argument deduction."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<class... U> struct A {
  template<class... V> friend int test(A, V...) {
    return ((sizeof(U) + sizeof(V)) + ... + 30);
  }
};
int main() { return test(A<int, short>{}, short(), 2); }
