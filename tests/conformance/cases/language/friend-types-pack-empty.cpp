/* cf-test
purpose = "Remove the entire declaration when the pack is empty."
clauses = ["class.friend", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <class... T> class X {
  friend T...;
  int n = 42;

public:
  int f() { return n; }
};
int main() { return X<>{}.f(); }
