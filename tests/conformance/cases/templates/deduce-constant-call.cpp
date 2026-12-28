/* cf-test
purpose = "Infer a function template type parameter from the type of a deduced constant."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
template<long N> struct Box {};
template<class T, T V> int run(Box<V>) { return (int)V; }
int run(...) { return 1; }
int main() { return run(Box<42>{}); }
