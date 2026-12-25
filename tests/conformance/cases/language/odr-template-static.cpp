/* cf-test
purpose = "A namespace-scope static function template has a distinct identity per translation unit."
clauses = ["basic.def.odr", "temp.pre"]
mode = "run"
result = 42
units = ["units/odr-template-static.cc"]
*/
template<class T> static int get(T) { return 22; }
int peer();
int main() { return peer() + get(0); }
