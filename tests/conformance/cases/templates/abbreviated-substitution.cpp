/* cf-test
purpose = "Substitution of an abbreviated trailing return type discards the candidate if the member is absent."
clauses = ["dcl.fct", "temp.deduct.call", "temp.deduct"]
mode = "run"
result = 42
*/
struct A { int n; };
auto read(auto a) -> decltype(a.n) { return a.n; }
int read(...) { return 2; }
int main() { return read(A{40}) + read(0); }
