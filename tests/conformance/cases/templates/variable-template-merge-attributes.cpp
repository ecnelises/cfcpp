/* cf-test
purpose = "Ignore attributes on the declarator and specifiers when matching the type."
clauses = ["basic.def.odr", "dcl.attr.grammar"]
mode = "run"
result = 42
*/
template<class T> [[maybe_unused]] extern T v;
template<class U> U v [[maybe_unused]] = 42;
int main() { return v<int>; }
