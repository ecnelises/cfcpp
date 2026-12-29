/* cf-test
purpose = "Form a function alias from a fixed void alias template."
clauses = ["temp.alias", "dcl.fct"]
mode = "run"
result = 42
*/
template<class T> using V = void;
template<class U> using F = int(V<U>);
int get() { return 42; }
int main() {
  F<int> *p = get;
  return p();
}
