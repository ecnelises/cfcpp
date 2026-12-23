/* cf-test
purpose = "Begin another scalar member after a pseudo-destructor call"
clauses = ["class.union","basic.life"]
mode = "run"
result = 42
hosted = false
*/
union V {
  int i;
  double d;
};
int main() {
  V v{.d = 3.};
  using D = double;
  v.d.~D();
  v.i = 42;
  return v.i;
}
