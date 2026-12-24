/* cf-test
purpose = "Leave a hidden friend function with a parameter pack intact."
clauses = ["class.friend", "temp.variadic", "basic.lookup.argdep"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
template <class... T> struct X {
  friend int f(X, T...) { return 42; }
};
int main() { return f(X<int, long>{}, 1, 2L); }
