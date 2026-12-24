/* cf-test
purpose = "Leave defaulted friend operators inside a class template intact."
clauses = ["class.friend", "class.eq"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
template <class T> struct X {
  T n;
  friend constexpr bool operator==(const X &, const X &) = default;
};
int main() { return X<int>{42} == X<int>{42} ? 42 : 1; }
