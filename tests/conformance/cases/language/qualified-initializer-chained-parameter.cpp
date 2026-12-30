/* cf-test
purpose = "Keep a declaration after an intermediate alias."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
struct X {
  using Type = int;
};
template<class T> struct Y : X {
  using Same = X;
};
struct B {
  int n;
  B(int i) : n(i) {}
};
B test(Y<int>::Same::Type());
B test(Y<int>::Same::Type (*)()) { return B{42}; }
int main() { return test(nullptr).n; }
