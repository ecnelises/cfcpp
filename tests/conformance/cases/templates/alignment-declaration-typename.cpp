/* cf-test
purpose = "Recognize an aligned variable declared with a typename-specifier."
clauses = ["temp.res"]
mode = "run"
result = 42
*/
struct X {
  using Type = int;
  static constexpr int width = 8;
  int n;
};
template<class T> int f(T param) {
  alignas(T) typename T::Type u = 42;
  return u;
}
int main() { return f(X{}); }
