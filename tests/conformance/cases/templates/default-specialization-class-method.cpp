/* cf-test
purpose = "Call a method on an inline default-initialized class."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct Empty {
  constexpr int get() const { return 42; }
};
template<class T> inline constexpr Empty<T> empty;
int main() { return empty<int>.get(); }
