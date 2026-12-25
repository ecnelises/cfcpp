/* cf-test
purpose = "A named specialization can be completed by a partial specialization before the primary is defined."
clauses = ["temp.inst", "temp.spec.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.inst", "temp.class.spec"]
*/
template<class T> struct Box;
using Ptr = Box<int*>;
template<class T> struct Box<T*> { int value; };
Ptr ptr{42};
template<class U> struct Box { U other; };
int main() { return ptr.value; }
