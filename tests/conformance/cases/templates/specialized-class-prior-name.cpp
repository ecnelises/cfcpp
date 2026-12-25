/* cf-test
purpose = "Naming an incomplete type through a pointer does not instantiate its primary."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct Box { int other; };
Box<long> *p;
template<> struct Box<long> { int n; };
int main() { Box<long> value{42}; p = &value; return p->n; }
