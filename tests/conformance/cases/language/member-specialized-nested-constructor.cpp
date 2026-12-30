/* cf-test
purpose = "Specialize a constructor through an alias of the nested class."
clauses = ["class.qual", "temp.mem.class"]
mode = "run"
result = 42
*/
int g;
template<class T> struct O {
  struct R {
    int n;
    R() : n(1) {}
  };
};
using Y = O<int>;
using Z = Y::R;
template<> Z::R() : n(42) {}
int main() { return Z{}.n; }
