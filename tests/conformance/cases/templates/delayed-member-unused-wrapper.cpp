/* cf-test
purpose = "Check the body of an ordinary wrapper even when it is unused."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class X> struct M {
  int f() { return X{}.n; }
};
int read(M<T> &m) { return m.f(); }
struct T {
  int n = 42;
};
int main() { return 42; }
