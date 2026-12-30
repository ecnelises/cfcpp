/* cf-test
purpose = "Read a member alias followed by parentheses as a function parameter type."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
struct X {};
template<class T> struct Y : X {
  using Item = T;
};
struct B {
  int n;
  B(int i) : n(i) {}
};
B test(Y<int>::Item());
B test(Y<int>::Item (*)()) { return B{42}; }
int main() { return test(nullptr).n; }
