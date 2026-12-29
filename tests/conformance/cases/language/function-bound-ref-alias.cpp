/* cf-test
purpose = "Use a function type alias as the reference target."
clauses = ["over.over"]
mode = "run"
result = 42
*/
template<class T> T f(T a) { return a; }
using Fn = int(int);
int main() {
  Fn &r = f;
  return r(42);
}
