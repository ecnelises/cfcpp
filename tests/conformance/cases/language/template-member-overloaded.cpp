/* cf-test
purpose = "Match overloaded definitions by parameter type after renaming template parameters."
clauses = ["temp.mem.func"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T val;
  int f(int);
  int f(double);
};
template <class U> int Box<U>::f(int x) { return val + x; }
template <class U> int Box<U>::f(double) { return val; }
int main() {
  Box<int> b{20};
  return b.f(2) + b.f(5.0);
}
