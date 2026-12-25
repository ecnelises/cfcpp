/* cf-test
purpose = "Distinct function template parameter patterns do not share an ODR key."
clauses = ["basic.def.odr", "temp.pre"]
mode = "run"
result = 42
units = ["units/odr-template-overloads.cc"]
*/
template<class T> int get(T *) { return 22; }
int peer();
int main() { int i = 0; return peer() + get(&i); }
