/* cf-test
purpose = "The array bound precedes a direct initializer with two elements."
clauses = ["dcl.ambig.res", "dcl.init.aggr"]
mode = "run"
result = 42
*/
template<class T> constexpr T a[2](20, 22);
int main() { return a<int>[0] + a<int>[1]; }
