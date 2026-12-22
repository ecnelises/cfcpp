/* cf-test
purpose = "An element without an implicit conversion to the list element type forces a retry with ordinary constructor arguments."
clauses = ["over.match.list","over.ics.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct Select {
    int n;
    Select(std::initializer_list<int>) : n(1) {}
    Select(void*) : n(42) {}
};
int main() {
    Select choice{nullptr};
    return choice.n;
}
