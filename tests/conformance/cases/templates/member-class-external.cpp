/* cf-test
purpose = "Instantiate a nested member with an out-of-class definition and an enclosing alias."
clauses = ["temp.inst", "temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct Outer {
    using X = T;
    struct Inner { X answer(); };
};
template<class U> U Outer<U>::Inner::answer() { return 42; }
int main() { Outer<int>::Inner x; return x.answer(); }
