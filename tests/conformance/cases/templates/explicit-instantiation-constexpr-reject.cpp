/* cf-test
purpose = "The keyword constexpr may not be repeated on the explicit instantiation"
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> constexpr T inc(T n) { return n + 1; }
template constexpr int inc(int); // cf-fail
