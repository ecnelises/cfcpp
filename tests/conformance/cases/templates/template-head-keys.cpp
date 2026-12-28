/* cf-test
purpose = "Allow consistent union template redeclarations and a partial specialization completed after its declaration."
clauses = ["basic.link", "temp.over.link", "temp.param", "dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> union Cell;
template<class T> union Cell<T *>;
template<typename U> union Cell<U *> { U n; };
template<class T> union Cell { T value; };
int main() {
  Cell<int> a{40};
  Cell<int *> b{2};
  return a.value + b.n;
}
