/* cf-test
purpose = "Find an out-of-class operator with an injected class name parameter."
clauses = ["temp.mem.func","over.oper"]
mode = "run"
result = 42
*/
template <class T> struct X {
  T n;
  T operator+(const X &) const;
};
template <class U> U X<U>::operator+(const X &other) const {
  return n + other.n;
}
int main() {
  X<int> a{20}, b{22};
  return a + b;
}
