/* cf-test
purpose = "Leave a previous explicit specialization in effect."
clauses = ["temp.expl.spec", "temp.explicit"]
mode = "run"
result = 42
*/
template<class T> T v = 42;
template<> int v<int> = 42;
template int v<int>;
int main() { return v<int>; }
