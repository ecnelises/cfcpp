/* cf-test
purpose = "Adjustment retains an unnamed element's const qualification."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> int read(T const[]) { return 42; }
int main() { int n = 42; return read(&n); }
