/* cf-test
purpose = "A class introduced by a friend declaration becomes visible at its namespace definition."
clauses = ["class.friend", "basic.scope"]
mode = "run"
result = 42
*/
class X { int answer = 42; friend struct Hidden; };
struct Hidden { int f(X x) { return x.answer; } };
int main() { return Hidden{}.f({}); }
