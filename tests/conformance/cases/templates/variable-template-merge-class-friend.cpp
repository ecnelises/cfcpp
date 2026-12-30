/* cf-test
purpose = "Preserve a friend's access to a private static member template."
clauses = ["class.static.data", "class.friend"]
mode = "run"
result = 42
*/
class X {
  template<class T> static T v;
  friend int main();
};
template<class U> U X::v = 42;
int main() { return X::v<int>; }
