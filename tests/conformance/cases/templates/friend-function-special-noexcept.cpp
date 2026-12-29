/* cf-test
purpose = "Accept a matching nonthrowing specialization."
clauses = ["temp.friend", "except.spec"]
mode = "run"
result = 42
*/
template<class T> int f(T) noexcept;
struct X {
  friend int f<int>(int) noexcept;
};
int main() { return 42; }
