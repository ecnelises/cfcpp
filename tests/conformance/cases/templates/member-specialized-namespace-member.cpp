/* cf-test
purpose = "Declare the specialization inside the namespace containing the alias."
clauses = ["temp.expl.spec", "namespace.def"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct O {
  int f() { return 1; }
  static int g() { return 2; }
  struct R {
    int f() { return 3; }
    static int g() { return 4; }
  };
};
using X = O<int>;
template<> int X::R::f() { return 42; }
} // namespace N
int main() { return N::X::R{}.f(); }
