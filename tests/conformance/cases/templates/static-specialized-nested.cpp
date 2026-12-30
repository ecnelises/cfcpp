/* cf-test
purpose = "Specialize a member of an ordinary nested class through the outer alias."
clauses = ["temp.expl.spec", "temp.mem.class"]
mode = "run"
result = 42
*/
int g;
template<class T> struct O {
  struct R {
    static int n;
  };
};
using Y = O<int>;
template<> int Y::R::n = 42;
int main() { return Y::R::n; }
