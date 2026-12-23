/* cf-test
purpose = "Check dependent exception specifications across two class specializations."
clauses = ["temp.mem.func","except.spec"]
mode = "run"
result = 42
*/
template <class T> struct X {
  T f(T) noexcept(sizeof(T) > 1);
};
template <class U> U X<U>::f(U x) noexcept(sizeof(U) > 1) { return x; }
static_assert(noexcept(X<int>().f(42)));
static_assert(!noexcept(X<char>().f(42)));
int main() { return X<int>().f(42); }
