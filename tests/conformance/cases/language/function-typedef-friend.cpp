/* cf-test
purpose = "Access private state through a friend declared by a typedef."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int F(int);
struct S {
  friend F f;

private:
  static constexpr int n = 2;
};
int f(int n) { return n + S::n; }
int main() { return f(40); }
