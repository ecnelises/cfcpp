/* cf-test
purpose = "Suppress a duplicate dynamic initialization when the consumer sees the definition."
clauses = ["temp.explicit", "temp.inst", "basic.link"]
units = ["units/variable-instantiation-units-delayed.cc"]
mode = "run"
result = 42
*/
extern int n;
int seed();
template<class T> int v = seed();
extern template int v<int>;
int main() { return v<int> + n; }
