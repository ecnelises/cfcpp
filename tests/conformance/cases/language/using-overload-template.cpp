/* cf-test
purpose = "A using declaration adds a base member function template alongside a derived non-template"
clauses = ["namespace.udecl"]
mode = "run"
result = 42
*/
struct Base {
  template <class T> int convert(T x) { return int(x); }
};
struct Derived : Base {
  using Base::convert;
  int convert(int x) { return x + 2; }
};
int main() {
  Derived d;
  return d.convert(20L) + d.convert(20);
}
