/* cf-test
purpose = "Consider member operators of a pending class during overload resolution."
clauses = ["temp.inst","over.match.oper"]
mode = "run"
result = 42
*/
template <class T> struct A {
  int n;
  int operator+(int b) const { return n + b; }
};
int add(const A<int> &a) { return a + 2; }
int main() {
  A<int> a{40};
  return add(a);
}
