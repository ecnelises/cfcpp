/* cf-test
purpose = "Avoid instantiating the unused constructor of a class template."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
template<class T> struct A {
  const T &r;
  A() : r(T{}) {}
  A(T &v) : r(v) {}
};
int main() {
  int n = 42;
  A<int> a(n);
  return a.r;
}
