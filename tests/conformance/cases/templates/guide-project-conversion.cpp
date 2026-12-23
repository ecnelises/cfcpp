/* cf-test
purpose = "Fix omitted template arguments to their defaults before ranking conversions."
clauses = ["over.match.class.deduct", "temp.alias"]
mode = "run"
result = 42
*/
template <class T, class U = int> struct P {
  T a;
  U b;
  P(T x, U y) : a(x), b(y) {}
};
template <class T> using R = P<T>;
int main() {
  R x(40, short(2));
  return x.a + x.b;
}
