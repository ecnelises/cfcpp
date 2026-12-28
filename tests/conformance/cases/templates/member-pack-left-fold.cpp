/* cf-test
purpose = "Bind a left fold over the enclosing and member packs."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<class... U> struct A {
  template<class... V> int eval(V... v) {
    int a[] = {(30 + ... + (sizeof(U) + sizeof(V)))};
    return a[0];
  }
};
int main() { return A<int, short>{}.eval(short(), 2); }
