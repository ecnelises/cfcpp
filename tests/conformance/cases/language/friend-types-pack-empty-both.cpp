/* cf-test
purpose = "Remove two consecutive empty expansions."
clauses = ["class.friend", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <class T> struct A;
template <class... T> class X {
  friend T..., A<T>...;

public:
  int n = 42;
};
int main() { return X<>{}.n; }
