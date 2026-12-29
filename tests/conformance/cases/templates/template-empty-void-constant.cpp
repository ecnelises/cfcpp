/* cf-test
purpose = "Ignore a non-type argument of an unconditional alias."
clauses = ["temp.alias"]
mode = "run"
result = 42
*/
template<int> using V = void;
template<int I> int f(V<I>) { return 42; }
int main() { return f<1>(); }
