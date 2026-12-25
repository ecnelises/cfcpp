/* cf-test
purpose = "Comparing class templates must not instantiate a dormant invalid member."
clauses = ["basic.def.odr", "temp.pre"]
mode = "run"
result = 42
units = ["units/odr-template-unused.cc"]
*/
template<class T> struct Box { int read() { return T::missing; } };
int peer();
int main() { return 41 + peer(); }
