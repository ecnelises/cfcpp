/* cf-test
purpose = "Check fixed arguments to construction through a dependent alias."
clauses = ["dcl.init"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace N {
struct C {
  using type = C;
  int x;
  C(int y) : x(y) {}
  operator int() const { return x; }
};
} // namespace N
template<class T> struct A {
  using I = typename T::type;
  int f() {
    I item(missing(42)); // cf-fail
    return item;
  }
};
int main() { return 42; }
