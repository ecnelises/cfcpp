/* cf-test
purpose = "Instantiations with different template arguments do not share layout evidence."
clauses = ["basic.def.odr", "cpp.pragma"]
mode = "run"
result = 42
units = ["units/odr-layout-disjoint.cc"]
*/
template<class T> struct Box { char c; T t; };
static_assert(sizeof(Box<double>) == 16);
int value();
int main() { return value(); }
