/* cf-test
purpose = "Name friends from distinct namespaces."
clauses = ["class.friend", "basic.lookup.qual"]
mode = "run"
result = 42
years = [26]
*/
namespace L {
struct A;
}
namespace R {
struct A;
}
class X {
  friend L::A, ::R::A;
  int n = 21;
};
namespace L {
struct A {
  static int get(X x) { return x.n; }
};
} // namespace L
namespace R {
struct A {
  static int get(X x) { return x.n; }
};
} // namespace R
int main() { return L::A::get({}) + R::A::get({}); }
