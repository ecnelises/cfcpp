/* cf-test
purpose = "Adjust the array type of a constant template parameter to pointer type in a redeclaration."
clauses = ["basic.link", "temp.over.link", "temp.param"]
mode = "run"
result = 42
*/
template<int values[]> struct A;
template<int *P> struct A { int read() { return *P; } };
int values[]{42};
int main() { return A<values>{}.read(); }
