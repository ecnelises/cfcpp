/* cf-test
purpose = "An inferred outer bound retains the declared inner extent."
clauses = ["dcl.array", "dcl.init.aggr"]
mode = "run"
result = 42
*/
template<class T> extern T v[2][3];
template<class U> U v[][3] = {{1, 2, 3}, {4, 5, 42}};
int main() { return v<int>[1][2]; }
