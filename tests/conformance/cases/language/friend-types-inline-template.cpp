/* cf-test
purpose = "Accept an inline hidden friend template."
clauses = ["class.friend", "temp.friend"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
class X {
  int n = 42;
  template <class T> inline friend int f(X x, T) { return x.n; }
};
int main() { return f(X{}, 1); }
