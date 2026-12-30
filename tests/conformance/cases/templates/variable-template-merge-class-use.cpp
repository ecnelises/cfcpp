/* cf-test
purpose = "Complete a member specialization used by an earlier function."
clauses = ["class.static.data", "temp.inst"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static T v;
};
int f() { return X::v<int>; }
template<class U> U X::v = 42;
int main() { return f(); }
