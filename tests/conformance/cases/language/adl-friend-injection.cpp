/* cf-test
purpose = "Two specializations inject distinct non-template hidden friend functions."
clauses = ["basic.lookup.argdep","temp.friend"]
mode = "run"
result = 42
*/
template<class T> struct Box {
    T value;
    friend int read(Box a) { return a.value; }
};
int main() { return read(Box<int>{25}) + read(Box<long>{17}); }
