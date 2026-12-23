/* cf-test
purpose = "Determine a dependent target from an earlier operand in an operator template."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
template <class T> struct Holder {
  T value;
};
template <class T> T step(T n) { return n + 2; }
template <class T> T operator<<(Holder<T> v, T (*f)(T)) { return f(v.value); }
int main() { return Holder<int>{40} << step; }
