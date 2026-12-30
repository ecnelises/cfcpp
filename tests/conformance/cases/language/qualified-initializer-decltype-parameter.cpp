/* cf-test
purpose = "Adjust a function parameter returning a decltype-qualified alias."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
struct X {
  using Type = int;
};
template<class T> struct Y : X {};
struct B {
  int n;
  B(int i) : n(i) {}
};
B test(decltype(Y<int>{})::Type());
B test(decltype(Y<int>{})::Type (*)()) { return B{42}; }
int main() { return test(nullptr).n; }
