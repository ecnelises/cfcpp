/* cf-test
purpose = "An alias default can reuse an earlier dependent argument"
clauses = ["temp.alias","temp.deduct.type"]
mode = "run"
result = 42
*/
#include <utility>
template <class A, class B> struct Pair {
  A a;
  B b;
};
template <class T, class U = T> using P = Pair<T, U>;
template <class V> int f(P<V> p) { return p.a + p.b; }
int main() { return f(Pair<int, int>{40, 2}); }
