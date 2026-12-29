/* cf-test
purpose = "Expand an identity alias under parameter renaming."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T> using Same = T;
template<class T> Same<T> f(T);
template<class U> U f(U x) { return x; }
int main() { return f(42); }
