/* cf-test
purpose = "A returned member pointer calls through a class result without corrupting the order of implicit and explicit arguments."
clauses = ["expr.mptr.oper","expr.call","stmt.return"]
mode = "run"
result = 42
*/
struct Result { int value; };
struct Box { int n; Result add(int i) { return {n+i}; } };
using Method = Result (Box::*)(int);
Method get() { return &Box::add; }
int main() {
    Box box{40};
    return (box.*get())(2).value;
}
