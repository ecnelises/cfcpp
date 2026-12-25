/* cf-test
purpose = "Explicitly instantiate one ordinary member after an extern declaration."
clauses = ["temp.explicit", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct A { int f() const { return 42; } };
extern template int A<int>::f() const;
template int A<int>::f() const;
int main() { return A<int>{}.f(); }
