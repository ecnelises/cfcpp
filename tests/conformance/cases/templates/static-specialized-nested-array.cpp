/* cf-test
purpose = "Preserve nested array bounds in the specialization declarator."
clauses = ["temp.expl.spec", "dcl.array"]
mode = "run"
result = 42
*/
int g;
template<class T> struct O {
  struct R {
    static int n[2];
  };
};
using Y = O<int>;
using Z = Y::R;
template<> int Z::n[2] = {40, 2};
int main() { return Z::n[0] + Z::n[1]; }
