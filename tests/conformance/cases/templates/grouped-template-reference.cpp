/* cf-test
purpose = "Return the selected argument by const reference in constant evaluation and at run time."
clauses = ["dcl.meaning", "dcl.ref"]
mode = "run"
result = 42
*/
template<class T>
constexpr const T &(max)(T const &a, T const &b) noexcept(noexcept(a < b)) {
  return a < b ? b : a;
}
static_assert((max)(3, 2) == 3);
int main() { return (max)(22, 42); }
