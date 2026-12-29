/* cf-test
purpose = "Read a private field of the outer class from a nested method."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
template<class T> class X {
  T n;

public:
  struct S;
  X(T v) : n(v) {}
};
template<class T> struct X<T>::S {
  T get(X x) { return x.n; }
};
int main() { return X<int>::S{}.get(42); }
