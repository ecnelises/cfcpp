/* cf-test
purpose = "Substitute the enclosing parameter before identifying the friend."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
int f(int);
namespace B {
template<class T> class X {
  friend int L::f(T);
  T plus(T n) { return n + 1; }
};
} // namespace B
} // namespace L
int L::f(int n) {
  B::X<int> x;
  return x.plus(n);
}
int main() { return L::f(41); }
