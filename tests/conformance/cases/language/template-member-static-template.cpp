/* cf-test
purpose = "Preserve the static specifier of an ordinary class member template."
clauses = ["temp.mem","class.static.mfct"]
mode = "run"
result = 42
*/
struct X {
  template <class T> static int read(T);
};
template <class U> int X::read(U y) { return y; }
int main() { return X::read(42); }
