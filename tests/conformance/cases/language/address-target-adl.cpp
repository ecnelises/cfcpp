/* cf-test
purpose = "Combine argument-dependent operator lookup and a qualified operand overload set."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
namespace lib {
struct A {
  int n;
};
int operator<<(A a, int (*f)(int)) { return f(a.n); }
} // namespace lib
namespace user {
int go(int i) { return i * 2; }
void go() {}
} // namespace user
int main() { return lib::A{21} << user::go; }
