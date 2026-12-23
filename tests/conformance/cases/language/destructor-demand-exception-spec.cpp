/* cf-test
purpose = "Inspect the exception specification without instantiating the destructor body."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
template <class T> struct X {
  ~X() { T::missing(); }
};
X<int> g() noexcept;
static_assert(noexcept(g()));
int main() { return 42; }
