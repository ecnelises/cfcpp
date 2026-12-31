/* cf-test
purpose = "Find a static member of a fixed base."
clauses = ["class.mem", "class.member.lookup"]
mode = "run"
result = 42
*/
struct B {
  static int missing(int x) { return x; }
};
template<class T> struct S : B {
  int f(T x) {
    int n = x;
    return missing(n);
  }
};
int main() { return S<int>{}.f(42); }
