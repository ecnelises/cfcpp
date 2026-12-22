/* cf-test
purpose = "Friend function templates retain their class bindings and deduce their own arguments independently."
clauses = ["basic.lookup.argdep","temp.friend"]
mode = "run"
result = 42
*/
template<class T> struct Box {
    T value;
    template<class U> friend int plus(Box a, U b) { return a.value + b; }
};
int main() { return plus(Box<int>{20}, 1) + plus(Box<long>{18}, 3L); }
