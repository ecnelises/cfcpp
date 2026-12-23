/* cf-test
purpose = "Instantiate the copy constructor of a class template for a conditional prvalue."
clauses = ["expr.cond", "class.copy.ctor"]
mode = "run"
result = 42
*/
template <class T> struct X {
  T n;
  X(T n = 0) : n(n) {}
  X(const X &x) : n(x.n + 1) {}
};
X<int> pick(const X<int> *x) { return x ? *x : X<int>(); }
int main() {
  X<int> x(41);
  return pick(&x).n;
}
