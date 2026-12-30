/* cf-test
purpose = "Rebind a constant template parameter by position."
clauses = ["temp.param", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<int N> extern int v;
template<int I> int v = I + 2;
int main() { return v<40>; }
