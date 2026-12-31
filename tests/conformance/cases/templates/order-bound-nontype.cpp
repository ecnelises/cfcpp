/* cf-test
purpose = "Deduce an integral argument under an explicit template-template argument."
clauses = ["temp.arg.explicit", "temp.deduct.type", "temp.arg.template"]
mode = "run"
result = 42
*/
template <int N> struct Tag {};
template <template <int> class C, int N> int sum(C<N>) { return N; }
int main() { return sum<Tag>(Tag<42>{}); }
