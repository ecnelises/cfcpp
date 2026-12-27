/* cf-test
purpose = "An explicitly supplied type allows a default argument for its invented parameter."
clauses = ["dcl.fct", "temp.arg.explicit", "dcl.fct.default"]
mode = "run"
result = 42
*/
int sum(auto x, auto y = 2) { return x + y; }
int main() { return sum<int, long>(40); }
