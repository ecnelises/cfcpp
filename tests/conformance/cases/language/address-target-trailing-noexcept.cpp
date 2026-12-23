/* cf-test
purpose = "Match the result after a non-throwing exception specification."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> auto get() noexcept -> T { return T(42); }
int main() {
  int (*p)() noexcept = get;
  return p();
}
