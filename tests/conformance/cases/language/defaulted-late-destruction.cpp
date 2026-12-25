/* cf-test
purpose = "A defaulted out-of-class destructor destroys members in reverse order once."
clauses = ["dcl.fct.def.default", "class.dtor"]
mode = "run"
result = 42
*/
int result;
struct Part { int n; ~Part() { result = result * 10 + n; } };
struct X { Part a{2}; Part b{4}; ~X(); };
X::~X() = default;
int main() { { X x; } return result; }
