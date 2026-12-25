/* cf-test
purpose = "Rebinding permuted constant template parameters keeps each positional value independent."
clauses = ["temp.local", "temp.mem"]
mode = "run"
result = 42
*/
template<int A, int B> struct C { int get(); };
template<int B, int A> int C<B, A>::get() { return 10 * B + A; }
int main() { C<4, 2> x; return x.get(); }
