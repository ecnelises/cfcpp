/* cf-test
purpose = "Explicit arguments for written parameters precede arguments for invented ones."
clauses = ["dcl.fct", "temp.arg.explicit"]
mode = "run"
result = 42
*/
template<class T> int sum(T x, auto y) { return x + y; }
int main() { return sum<int, long>(40, 2); }
