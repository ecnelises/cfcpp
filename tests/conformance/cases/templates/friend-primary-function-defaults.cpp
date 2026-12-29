/* cf-test
purpose = "Allow defaults on a unique friend definition."
clauses = ["temp.param", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct X {
  template<class T = int> friend int f(X, T = 42) { return 42; }
};
int main() { return f(X{}); }
