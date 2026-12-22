/* cf-test
purpose = "A pointer one past the array is usable as an argument before stepping back to the last element"
clauses = ["temp.param","temp.arg.nontype","expr.add"]
mode = "run"
result = 42
*/
int values[2] = {1, 42};
template <auto p> int test() { return p[-1]; }
int main() { return test<values + 2>(); }
