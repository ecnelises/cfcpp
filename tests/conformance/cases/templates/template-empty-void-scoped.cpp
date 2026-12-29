/* cf-test
purpose = "Find a qualified alias template in a function type."
clauses = ["temp.alias"]
mode = "run"
result = 42
*/
namespace N {
template<class T> using A = void;
}
template<class U> using F = int(N::A<U>);
int f() { return 42; }
int main() {
  F<int> *p = f;
  return p();
}
