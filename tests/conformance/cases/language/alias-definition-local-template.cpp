/* cf-test
purpose = "Use a substituted parameter in an ordinary block alias."
clauses = ["dcl.typedef", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> int f(T n) {
  using A = struct {
    T x;
  };
  A a{n};
  return a.x;
}
int main() { return f(42); }
