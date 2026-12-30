/* cf-test
purpose = "Share one specialized address across separately defined functions."
clauses = ["temp.expl.spec", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/static-specialized-addr.cc"]
*/
template<class T> struct Cell {
  static int n;
  static int read() { return n; }
};
using C = Cell<int>;
template<> int C::n;
int *get();
int main() {
  if (get() != &C::n)
    return 0;
  ++*get();
  return C::read();
}
