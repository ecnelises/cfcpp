/* cf-test
purpose = "Resolve a static member through an alias to a nested class."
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
using Z = Y::R;
template<> int Z::n = 42;
int main() { return Z::n; }
