/* cf-test
purpose = "Select a qualified function call operator template."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
struct A {
  template<class T> int operator()(T t) const { return t.n; }
};
class X {
  template<class T> friend int A::operator()(T) const;
  int n = 42;
};
int main() { return A{}(X{}); }
