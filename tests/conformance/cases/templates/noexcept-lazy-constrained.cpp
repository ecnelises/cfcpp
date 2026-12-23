/* cf-test
purpose = "Constraint satisfaction alone does not require the exception specification of a losing overload."
clauses = ["temp.inst","except.spec"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct X {
  int pick(long) noexcept(T::missing)
    requires(sizeof(T) > 0);
  int pick(int n) { return n; }
};
int main() {
  X<int> x;
  return x.pick(42);
}
