/* cf-test
purpose = "Overloads produced at a single macro expansion location remain distinct even when template arguments match."
clauses = ["cpp.replace","temp.over","over.match.best"]
mode = "run"
result = 42
*/
#define DECLARE(name) \
    template<class T> int name(const T&) { return 12; } \
    template<class T> int name(T&&) { return 30; }
DECLARE(value)
int main() {
    const int i = 0;
    return value<int>(i) + value<int>(1);
}
