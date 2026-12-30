/* cf-test
purpose = "Preserve thread storage on the specialization."
clauses = ["temp.explicit", "dcl.stc"]
mode = "run"
result = 42
*/
template<class T> thread_local T v = 42;
template thread_local int v<int>;
int main() { return v<int>; }
