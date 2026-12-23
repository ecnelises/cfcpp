/* cf-test
purpose = "A public using-declaration exposes an otherwise private base member."
clauses = ["class.mi","namespace.udecl"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
};
class A : virtual V {
public:
  using V::n;
};
int main() {
  A a;
  return a.n;
}
