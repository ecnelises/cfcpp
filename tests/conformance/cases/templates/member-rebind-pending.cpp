/* cf-test
purpose = "An earlier class instantiation can bind its member to a later definition with a new parameter name."
clauses = ["temp.local", "temp.mem", "temp.inst"]
mode = "run"
result = 42
*/
int left = 40;
template<int left> struct Box { int read(); };
Box<2> a;
template<int arg> int Box<arg>::read() { return left + arg; }
int main() { return a.read(); }
