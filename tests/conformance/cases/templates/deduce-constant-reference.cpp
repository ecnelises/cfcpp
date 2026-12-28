/* cf-test
purpose = "Deduce a referred-to type and reference from an inner template-id."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
int a = 42;
template<int &N> struct X {};
template<class> struct S {
  static constexpr int v = 1;
};
template<class T, T &P> struct S<X<P>> {
  static int read() { return P; }
};
int main() { return S<X<a>>::read(); }
