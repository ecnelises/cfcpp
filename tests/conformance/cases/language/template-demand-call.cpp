/* cf-test
purpose = "Lookup of a call operator through a reference sees the completed class."
clauses = ["temp.inst","over.call.object"]
mode = "run"
result = 42
*/
template <class T> struct A {
  T n;
  int operator()() const { return n; }
};
int get(const A<int> &x) { return x(); }
int main() {
  A<int> a{42};
  return get(a);
}
