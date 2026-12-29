/* cf-test
purpose = "Use a private type in a befriended function."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
class X {
  template<class T> friend int f(T);
  using V = int;
};
template<class T> int f(T) {
  X::V a = 42;
  return a;
}
int main() { return f(2); }
