/* cf-test
purpose = "Parse a nested qualifier on a return type in a parameter declaration."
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
B test(Y<Y<int>>::Type());
B test(Y<Y<int>>::Type (*)()) { return B{42}; }
int main() { return test(nullptr).n; }
