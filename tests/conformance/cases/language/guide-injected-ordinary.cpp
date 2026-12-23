/* cf-test
purpose = "Deduce a class type from an injected class name parameter."
clauses = ["over.match.class.deduct","temp.local"]
mode = "run"
result = 42
*/
template <class T> struct X {
  T n;
  X(T v) : n(v) {}
  X(const X &other, int i) : n(other.n + i) {}
};
int main() {
  X<int> x(20);
  X y(x, 22);
  return y.n;
}
