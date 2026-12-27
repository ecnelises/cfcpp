/* cf-test
purpose = "A definition inherits a default function argument from the first declaration of an abbreviated template."
clauses = ["dcl.fct", "temp.over.link", "dcl.fct.default"]
mode = "run"
result = 42
*/
int sum(auto n, int m = 2);
int sum(auto x, int y) { return x + y; }
int main() { return sum(40); }
