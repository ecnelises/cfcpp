/* cf-test
purpose = "An interior pointer constant may be formed without reading nonconstant static storage"
clauses = ["temp.param","temp.arg.nontype","expr.const"]
mode = "run"
result = 42
*/
int x[3] = {1, 42, 3};
template <auto p> int get() { return *p; }
int main() { return get<x + 1>(); }
