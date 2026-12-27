/* cf-test
purpose = "A definition can give the invented parameter a name in an explicit template head."
clauses = ["dcl.fct", "temp.over.link", "temp.inst"]
mode = "run"
result = 42
*/
int value(auto);
template<class U> int value(U n) { return n; }
int main() { return value<int>(42); }
