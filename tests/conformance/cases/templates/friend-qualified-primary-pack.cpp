/* cf-test
purpose = "Match a renamed parameter pack and its expansion."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
namespace L {
template<class... Ts> int f(Ts... ts) { return (ts.n + ...); }
} // namespace L
namespace B {
class X {
  template<class... U> friend int L::f(U...);
  int n = 21;
};
} // namespace B
int main() { return L::f(B::X{}, B::X{}); }
