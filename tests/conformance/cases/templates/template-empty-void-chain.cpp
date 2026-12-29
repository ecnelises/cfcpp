/* cf-test
purpose = "Follow an intermediate alias template to void."
clauses = ["temp.alias"]
mode = "run"
result = 42
*/
template<class T> using V = void;
template<class U> using W = V<U>;
template<class X> using F = int(W<X>);
int f() { return 42; }
int main() {
  F<int> *p = f;
  return p();
}
