/* cf-test
purpose = "Preserve reference identity across an extern instantiation."
clauses = ["temp.explicit", "temp.inst", "basic.link"]
units = ["units/variable-instantiation-units-ref.cc"]
mode = "run"
result = 42
*/
extern int item;
template<class T> extern T &v;
extern template int &v<int>;
int main() { return &v<int> == &item ? v<int> : 1; }
