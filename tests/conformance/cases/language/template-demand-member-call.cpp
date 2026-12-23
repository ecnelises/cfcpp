/* cf-test
purpose = "Member lookup instantiates a pending cv-qualified class through a reference."
clauses = ["temp.inst","class.member.lookup"]
mode = "run"
result = 42
*/
template <class T> struct A {
  T n;
  int get() const { return n; }
};
using B = A<int>;
int call(const B &v) { return v.get(); }
int main() {
  A<int> x{42};
  return call(x);
}
