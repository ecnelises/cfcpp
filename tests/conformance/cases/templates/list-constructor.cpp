/* cf-test
purpose = "Deduction of the element type of an initializer_list constructor template happens before considering a scalar constructor."
clauses = ["over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct Select {
    int n;
    template<class U> Select(std::initializer_list<U> xs) : n(*xs.begin()) {}
    Select(int) : n(1) {}
};
int main() { return Select{42}.n; }
