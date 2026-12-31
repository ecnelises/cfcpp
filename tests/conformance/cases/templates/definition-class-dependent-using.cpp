/* cf-test
purpose = "Use a dependent base member explicitly introduced into the class."
clauses = ["class.mem", "namespace.udecl"]
mode = "run"
result = 42
*/
struct B {
  static int missing(int x) { return x; }
};
template<class T> struct S : T {
  using T::missing;
  int f(int x) {
    int n = x;
    return missing(n);
  }
};
int main() { return S<B>{}.f(42); }
