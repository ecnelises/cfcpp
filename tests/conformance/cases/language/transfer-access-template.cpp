/* cf-test
purpose = "Instantiate the protected copy constructor of a class template from a derived special member."
clauses = ["class.copy.ctor","temp.inst","class.protected"]
mode = "run"
result = 42
*/
template <class T> struct A {
  T n = 40;

protected:
  A() = default;
  A(const A &a) : n(a.n + 2) {}
};
struct B : A<int> {};
int main() {
  B b;
  B c = b;
  return c.n;
}
