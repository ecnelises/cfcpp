/* cf-test
purpose = "Use an integral constant initializer from the class when taking its address."
clauses = ["class.static.data","basic.def.odr"]
mode = "run"
result = 42
*/
struct X {
  static const int n = 42;
};
const int X::n;
int main() { return *&X::n; }
