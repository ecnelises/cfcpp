/* cf-test
purpose = "Compare independent argument packs through wrappers around the function type."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<class> struct P {};
template<class R,class... A> int f(P<R(A...)>, P<R(A...)>) { return 42; }
template<class R,class... X,class... Y> int f(P<R(X...)>, P<R(Y...)>) { return 1; }
int main() { return f(P<int(int)>{}, P<int(int)>{}); }
