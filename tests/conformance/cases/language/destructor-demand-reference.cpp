/* cf-test
purpose = "Bind parameters by reference without invoking their destructor."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
template <class T> struct X {
  ~X() { T::missing(); }
};
X<int> &get();
int read(X<int> &x) { return 42; }
int main() { return 42; }
