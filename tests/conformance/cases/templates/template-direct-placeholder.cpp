/* cf-test
purpose = "The value of an auto parameter initializes a template with a grouped name."
clauses = ["dcl.ambig.res", "temp.param"]
mode = "run"
result = 42
*/
template<auto N> constexpr int(x)(N);
int main() { return x<42>; }
