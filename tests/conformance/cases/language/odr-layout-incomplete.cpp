/* cf-test
purpose = "A pointer declaration in another unit does not complete a class specialization."
clauses = ["basic.def.odr", "cpp.pragma"]
mode = "run"
result = 42
units = ["units/odr-layout-incomplete.cc"]
*/
template<class T> struct Box { char c; T t; };
Box<int> *object;
int value();
int main() { return object ? 1 : value(); }
