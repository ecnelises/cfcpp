/* cf-test
purpose = "Bind renamed inner and outer template parameters in a definition using private data."
clauses = ["temp.mem","class.access"]
mode = "run"
result = 42
*/
template <class T> class X {
  T n;

public:
  X(T v) : n(v) {}
  template <class U> T add(U a) const;
};
template <class A> template <class B> A X<A>::add(B arg) const {
  return n + arg;
}
int main() { return X<int>(21).add(21); }
