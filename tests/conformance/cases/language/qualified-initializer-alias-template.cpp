/* cf-test
purpose = "Use the default argument of a static function reached through an alias template."
clauses = ["dcl.ambig.res", "temp.alias"]
mode = "run"
result = 42
*/
struct X {
  static int fn(int x = 42) { return x; }
};
template<class T> struct Y : X {};
template<class T> using Alias = Y<T>;
struct B {
  int n;
  B(int i) : n(i) {}
};
int main() {
  B y(Alias<bool>::fn());
  return y.n;
}
