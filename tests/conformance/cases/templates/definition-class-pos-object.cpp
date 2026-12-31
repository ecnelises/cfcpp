/* cf-test
purpose = "Construct a dependent class selected by a type member."
clauses = ["dcl.init"]
mode = "run"
result = 42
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
    I item(42);
    return item;
  }
};
int main() { return A<N::C>{}.f(); }
