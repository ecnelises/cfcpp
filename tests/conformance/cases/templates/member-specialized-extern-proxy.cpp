/* cf-test
purpose = "Preserve a specialized nested member across extern template for its enclosing class."
clauses = ["temp.expl.spec", "temp.explicit"]
mode = "run"
result = 42
*/
template<class T, class U, class... V> struct O {
  struct R {
    bool f(U &);
  };
};
struct M {};
struct A {};
using X = O<A, M>;
template<> bool X::R::f(M &);
extern template struct O<A, M>;
template<> bool X::R::f(M &) { return true; }
int main() {
  M m;
  return X::R{}.f(m) ? 42 : 0;
}
