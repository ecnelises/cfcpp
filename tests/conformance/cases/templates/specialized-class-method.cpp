/* cf-test
purpose = "Define a const member of a class specialization while its primary remains incomplete."
clauses = ["temp.expl.spec", "class.mfct"]
mode = "run"
result = 42
*/
template<class T> struct View;
template<> struct View<int> { int n; int read() const; };
int View<int>::read() const { return n; }
int main() { const View<int> v{42}; return v.read(); }
