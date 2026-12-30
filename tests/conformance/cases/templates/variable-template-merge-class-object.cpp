/* cf-test
purpose = "A static variable template can be named through a class object."
clauses = ["class.static.data", "expr.ref"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static T v;
};
template<class U> U X::v = 42;
int main() {
  X x;
  return x.v<int>;
}
