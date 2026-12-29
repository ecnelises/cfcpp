/* cf-test
purpose = "Find the injected class in a non-global namespace."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T> class X {
  template<class U> friend int f(X, U);
  static constexpr int n = 42;
};
template<class U> int f(X<int>, U) { return X<int>::n; }
} // namespace L
int main() { return f(L::X<int>{}, 1); }
