/* cf-test
purpose = "A global named like a parameter from the class declaration remains visible when the member definition renames the parameter."
clauses = ["temp.local", "temp.mem", "temp.res"]
mode = "run"
result = 42
*/
int N = 40;
template<int N> struct C { int get(); };
template<int Value> int C<Value>::get() { return N + Value; }
int main() { C<2> x; return x.get(); }
