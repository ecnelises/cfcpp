/* cf-test
purpose = "Select the more constrained primary when two member templates match the declared function type."
clauses = ["temp.expl.spec", "temp.deduct.decl", "temp.func.order"]
mode = "run"
result = 42
*/
struct S {
  template<class T> int f(T) { return 1; }
  template<class T> requires (sizeof(T) == 4) int f(T) { return 2; }
};
template<> int S::f<int>(int n) { return n; }
int main() { return S{}.f(41) + S{}.f('a'); }
