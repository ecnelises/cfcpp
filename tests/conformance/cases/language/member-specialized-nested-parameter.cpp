/* cf-test
purpose = "Resolve a parameter in the scope of a nested specialization."
clauses = ["class.qual", "temp.mem.class"]
mode = "run"
result = 42
*/
int g;
template<class T> struct O {
  struct R {
    int n;
    R(T i) : n(i) {}
  };
};
using Y = O<int>;
template<> Y::R::R(int i) : n(i + 1) {}
int main() { return Y::R{41}.n; }
