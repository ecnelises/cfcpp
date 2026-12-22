/* cf-test
purpose = "A reference to an initializer_list can win by element conversion rank even if a non-list constructor has exact argument types."
clauses = ["over.match.list","over.ics.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct Select {
    int n;
    Select(std::initializer_list<double>) : n(1) {}
    Select(const std::initializer_list<int>& list, int add = 2)
        : n(*list.begin() + add) {}
    Select(int, int) : n(2) {}
};
int main() { return Select{40,0}.n; }
