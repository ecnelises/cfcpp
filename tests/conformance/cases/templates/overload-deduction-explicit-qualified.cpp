/* cf-test
purpose = "Resolve an explicitly supplied namespace alias in the calling scope."
clauses = ["temp.arg.explicit"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
char f(char n) { return 0; }
namespace N {
using I = int;
}
template<class R, class T> int g(R (*p)(T)) { return p(41); }
int main() { return g<N::I>(f); }
