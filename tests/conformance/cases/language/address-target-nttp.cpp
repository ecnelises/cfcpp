/* cf-test
purpose = "Use a typed template argument as a function target including its result."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> constexpr T answer() { return T(42); }
template <int (*F)()> struct Box {
  int n = F();
};
int main() {
  Box<answer> a;
  return a.n;
}
