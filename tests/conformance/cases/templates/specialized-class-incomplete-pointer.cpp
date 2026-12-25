/* cf-test
purpose = "A forward-declared specialization remains incomplete when named through a pointer."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct Box { T x; };
template<> struct Box<int>;
Box<int> *p;
int main() { return p == nullptr ? 42 : 0; }
