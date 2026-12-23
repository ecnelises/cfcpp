/* cf-test
purpose = "Deduce an operator template and use its resulting function pointer parameter."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
template <class T> struct Holder {
  T value;
};
int f(int n) { return n + 2; }
long f(long n) { return n; }
template <class T> T operator<<(Holder<T> v, T (*fn)(T)) { return fn(v.value); }
int main() { return Holder<int>{40} << f; }
