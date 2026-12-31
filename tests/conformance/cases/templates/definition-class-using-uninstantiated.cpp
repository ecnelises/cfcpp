/* cf-test
purpose = "Allow a dependent using-declaration to introduce the call target."
clauses = ["class.mem", "namespace.udecl"]
mode = "run"
result = 42
*/
template<class T> struct A : T {
  using T::unknown;
  int f(T t) {
    int n = t;
    return unknown(n);
  }
};
int main() { return 42; }
