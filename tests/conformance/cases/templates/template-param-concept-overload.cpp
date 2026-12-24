/* cf-test
purpose = "Distinguish class template and concept arguments in overloads."
clauses = ["temp.arg.template", "temp.over.link"]
mode = "run"
result = 42
years = [26]
*/
template <class> struct Box {};
template <class>
concept Yes = true;
template <template <class> class X> int f() { return 2; }
template <template <class> concept C> int f() { return 40; }
int main() { return f<Box>() + f<Yes>(); }
