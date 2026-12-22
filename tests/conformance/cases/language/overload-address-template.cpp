/* cf-test
purpose = "A typed non-type argument selects the overload by its function pointer type"
clauses = ["over.over","temp.arg.nontype"]
mode = "run"
result = 42
*/
int f(char) { return 1; }
int f(int n) { return n; }
template <int (*F)(int)> struct Call {
  static int run(int n) { return F(n); }
};
int main() { return Call<&f>::run(42); }
